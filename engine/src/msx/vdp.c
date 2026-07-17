/*
 * vdp.c — implementación del VDP TMS9918 (MSX1) por acceso directo a puertos.
 *
 * Puertos de E/S del VDP en MSX:
 *   0x98  puerto de datos de VRAM (lectura/escritura, autoincrementa dirección)
 *   0x99  puerto de dirección/registros y registro de estado
 *
 * Fijar dirección de escritura en VRAM:  OUT byte bajo; OUT byte alto | 0x40
 * Fijar dirección de lectura  en VRAM:  OUT byte bajo; OUT byte alto (bit6=0)
 * Escribir un registro:                 OUT valor;     OUT nº registro | 0x80
 *
 * Trabajamos con las interrupciones deshabilitadas (di) y sin habilitar la
 * interrupción del VDP (bit IE de R1 a 0), de modo que la secuencia de dos
 * OUT al puerto 0x99 nunca puede ser corrompida por la rutina de interrupción
 * de la BIOS (que también toca el VDP).
 */
#include "msx/vdp.h"

/* Puertos del VDP como registros de E/S de SDCC (out (n),a / in a,(n)). */
__sfr __at 0x98 VDPDAT;   /* datos VRAM   */
__sfr __at 0x99 VDPCMD;   /* dirección/registros */

/* Estado del módulo para las primitivas de celda. */
static uint16_t s_name_base;   /* base de la tabla de nombres del modo actual */
static uint16_t s_pat_base;    /* base de la tabla de patrones del modo actual */
static uint8_t  s_width;       /* columnas por fila (40 o 32)                  */
static uint8_t  s_bg = 4;      /* fondo por defecto para GRAPHIC2 (azul osc.)  */
static uint8_t  s_r1;          /* copia de R1 (el VDP es de solo escritura)    */

/* Puntero al juego de caracteres de la ROM principal (CGTABL en 0x0004). */
#define BIOS_CGTABL (*(const uint8_t *const *)0x0004)

/* -------------------------------------------------------------------------- */
/* Primitivas de bajo nivel                                                   */
/* -------------------------------------------------------------------------- */

static void vdp_reg(uint8_t reg, uint8_t val)
{
	VDPCMD = val;
	VDPCMD = reg | 0x80;
}

static void vdp_set_write_addr(uint16_t addr)
{
	VDPCMD = (uint8_t)addr;
	VDPCMD = (uint8_t)(addr >> 8) | 0x40;
}

static void vdp_set_read_addr(uint16_t addr)
{
	VDPCMD = (uint8_t)addr;
	VDPCMD = (uint8_t)(addr >> 8) & 0x3F;
}

/* Rellena 'len' bytes de VRAM desde 'addr' con el valor 'val'. */
static void vdp_fill(uint16_t addr, uint8_t val, uint16_t len)
{
	vdp_set_write_addr(addr);
	while (len--)
		VDPDAT = val;
}

/* Copia 'len' bytes desde memoria a VRAM. */
static void vdp_copy(uint16_t addr, const uint8_t *src, uint16_t len)
{
	vdp_set_write_addr(addr);
	while (len--)
		VDPDAT = *src++;
}

/*
 * Escribe un byte en VRAM con margen temporal para el TMS9918.
 *
 * El VDP del MSX1 exige ~29 T-estados entre accesos consecutivos al puerto de
 * datos; si se escribe más rápido, descarta bytes. En bucles (fill/copy) el
 * propio coste del bucle ya da ese margen, pero varias escrituras seguidas sin
 * bucle (p.ej. los 4 bytes de un atributo de sprite) van demasiado rápidas. El
 * retardo previo garantiza la separación, también respecto al fijado de
 * dirección anterior.
 */
static void vram_wr(uint8_t v)
{
	__asm
		nop
		nop
		nop
		nop
		nop
		nop
	__endasm;
	VDPDAT = v;
}

/* -------------------------------------------------------------------------- */
/* Disposición de VRAM y registros por modo                                   */
/* -------------------------------------------------------------------------- */
/*
 * Valores R0..R7. El bit6 de R1 (display on) se pone al final, tras inicializar
 * la VRAM, para no mostrar basura durante el arranque del modo.
 *
 *  R2 = base tabla de nombres / 0x400      R5 = base atributos sprite / 0x80
 *  R3 = base tabla de color   / 0x40       R6 = base patrones sprite  / 0x800
 *  R4 = base tabla de patrones/ 0x800      R7 = color tinta<<4 | fondo/borde
 */
static const uint8_t REGS[4][8] = {
	/*            R0    R1    R2    R3    R4    R5    R6    R7  */
	/* TEXT1  */ {0x00, 0xD0, 0x00, 0x00, 0x01, 0x00, 0x00, 0xF4},
	/* GRAPH1 */ {0x00, 0xC0, 0x06, 0x80, 0x00, 0x36, 0x07, 0xF4},
	/* GRAPH2 */ {0x02, 0xC0, 0x06, 0xFF, 0x03, 0x36, 0x07, 0x04},
	/* MULTIC */ {0x00, 0xC8, 0x02, 0x00, 0x00, 0x36, 0x07, 0x04},
};

/* Bases de las tablas de nombres (deben cuadrar con R2 de cada modo). */
#define NAME_TEXT1  0x0000
#define PGT_TEXT1   0x0800
#define NAME_G1     0x1800
#define PGT_G1      0x0000
#define COL_G1      0x2000
#define NAME_G2     0x1800
#define PGT_G2      0x0000
#define COL_G2      0x2000
#define NAME_MC     0x0800
#define PGT_MC      0x0000
#define SPRATR      0x1B00   /* atributos de sprite (común 1/2/3)    */
#define SPRPAT      0x3800   /* patrones de sprite  (común 1/2/3)    */
#define SPRITE_HIDDEN_Y 213  /* Y fuera de pantalla, sin ser el 0xD0 */

void vdp_set_mode(vdp_mode_t mode)
{
	uint8_t r;
	const uint8_t *regs = REGS[mode];

	__asm
		di
	__endasm;

	/* Programa R0..R7 con el display apagado (R1 sin bit6). */
	for (r = 0; r < 8; r++)
		vdp_reg(r, (r == 1) ? (regs[1] & ~0x40) : regs[r]);

	switch (mode) {
	case VDP_TEXT1:
		s_name_base = NAME_TEXT1;
		s_pat_base = PGT_TEXT1;
		s_width = 40;
		vdp_copy(PGT_TEXT1, BIOS_CGTABL, 2048);   /* fuente */
		vdp_fill(NAME_TEXT1, 0x20, 40 * 24);      /* espacios */
		break;

	case VDP_GRAPHIC1:
		s_name_base = NAME_G1;
		s_pat_base = PGT_G1;
		s_width = 32;
		vdp_copy(PGT_G1, BIOS_CGTABL, 2048);      /* fuente */
		vdp_fill(NAME_G1, 0x20, 32 * 24);         /* espacios */
		vdp_fill(COL_G1, 0xF4, 32);               /* blanco s/ azul */
		vdp_fill(SPRATR, 0xD0, 1);                /* desactiva sprites */
		break;

	case VDP_GRAPHIC2:
		s_name_base = NAME_G2;
		s_pat_base = PGT_G2;
		s_width = 32;
		/* Tabla de nombres 0,1,..,255 x3 -> bitmap lineal de 256x192. */
		vdp_set_write_addr(NAME_G2);
		{
			uint16_t i;
			for (i = 0; i < 768; i++)
				VDPDAT = (uint8_t)i;
		}
		vdp_fill(PGT_G2, 0x00, 6144);             /* todos los píxeles a 0 */
		vdp_fill(COL_G2, 0xF4, 6144);             /* tinta blanca / fondo azul */
		vdp_fill(SPRATR, 0xD0, 1);
		break;

	case VDP_MULTICOLOR:
		s_name_base = NAME_MC;
		s_pat_base = PGT_MC;
		s_width = 32;
		/* Tabla de nombres para usar el modo como framebuffer 64x48. */
		vdp_set_write_addr(NAME_MC);
		{
			uint8_t cx, cy;
			for (cy = 0; cy < 24; cy++)
				for (cx = 0; cx < 32; cx++)
					VDPDAT = (uint8_t)(((cy >> 2) << 5) + cx);
		}
		vdp_fill(PGT_MC, 0x00, 1536);             /* bloques a color 0 */
		vdp_fill(SPRATR, 0xD0, 1);
		break;
	}

	/* Enciende el display (R1 con bit6) y recuerda su valor. */
	s_r1 = regs[1];
	vdp_reg(1, s_r1);
}

void vdp_set_color(uint8_t fg, uint8_t bg)
{
	s_bg = bg;
	vdp_reg(7, (fg << 4) | (bg & 0x0F));
}

void vdp_set_g1_color(uint8_t group, uint8_t fg, uint8_t bg)
{
	vdp_set_write_addr(COL_G1 + group);
	VDPDAT = (fg << 4) | (bg & 0x0F);
}

void vdp_set_g1_colors(const uint8_t *colors32)
{
	vdp_copy(COL_G1, colors32, 32);
}

/* -------------------------------------------------------------------------- */
/* Primitivas por modo                                                        */
/* -------------------------------------------------------------------------- */

void vdp_putchar(uint8_t col, uint8_t row, uint8_t ch)
{
	vdp_set_write_addr(s_name_base + (uint16_t)row * s_width + col);
	VDPDAT = ch;
}

void vdp_print(uint8_t col, uint8_t row, const char *s)
{
	vdp_set_write_addr(s_name_base + (uint16_t)row * s_width + col);
	while (*s)
		VDPDAT = (uint8_t)*s++;
}

void vdp_set_pattern(uint8_t tile, const uint8_t *data8)
{
	vdp_copy(s_pat_base + (uint16_t)tile * 8, data8, 8);
}

void vdp_set_patterns(uint8_t first, const uint8_t *data, uint16_t count)
{
	vdp_copy(s_pat_base + (uint16_t)first * 8, data, count * 8);
}

void vdp_set_tiles(uint8_t col, uint8_t row, const uint8_t *tiles, uint8_t n)
{
	vdp_set_write_addr(s_name_base + (uint16_t)row * s_width + col);
	while (n--)
		VDPDAT = *tiles++;
}

void vdp_plot(uint16_t x, uint8_t y, uint8_t color)
{
	uint16_t addr;
	uint8_t mask, b;

	if (x >= 256 || y >= 192)
		return;

	/* Dirección en la tabla de patrones = (y>>3)*256 + (x>>3)*8 + (y&7). */
	addr = ((uint16_t)(y & 0xF8) << 5) + (x & 0xF8) + (y & 7);
	mask = (uint8_t)(0x80 >> (x & 7));

	/* Enciende el bit del píxel (lectura-modificación-escritura). */
	vdp_set_read_addr(addr);
	b = VDPDAT;
	b |= mask;
	vdp_set_write_addr(addr);
	VDPDAT = b;

	/* Fija la tinta de este grupo de 8 px (misma dirección en tabla color). */
	vdp_set_write_addr(COL_G2 + addr);
	VDPDAT = (color << 4) | (s_bg & 0x0F);
}

void vdp_mc_plot(uint8_t bx, uint8_t by, uint8_t color)
{
	uint16_t addr;
	uint8_t cy, b;

	if (bx >= 64 || by >= 48)
		return;

	cy = by >> 1;
	/* addr = (cy/4)*256 + (bx/2)*8 + (cy&3)*2 + (by&1) */
	addr = ((uint16_t)(cy >> 2) << 8) + ((uint16_t)(bx >> 1) << 3)
	     + ((cy & 3) << 1) + (by & 1);

	vdp_set_read_addr(addr);
	b = VDPDAT;
	if (bx & 1)
		b = (b & 0xF0) | (color & 0x0F);   /* bloque derecho: nibble bajo */
	else
		b = (b & 0x0F) | (color << 4);     /* bloque izquierdo: nibble alto */
	vdp_set_write_addr(addr);
	VDPDAT = b;
}

/* -------------------------------------------------------------------------- */
/* Sprites                                                                    */
/* -------------------------------------------------------------------------- */

void vdp_sprite_config(vdp_sprite_size_t size, uint8_t magnify)
{
	s_r1 = (s_r1 & ~0x03)
	     | (size == VDP_SPRITE_16 ? 0x02 : 0x00)
	     | (magnify ? 0x01 : 0x00);
	vdp_reg(1, s_r1);
}

void vdp_sprite_pattern8(uint8_t num, const uint8_t *data)
{
	vdp_copy(SPRPAT + (uint16_t)num * 8, data, 8);
}

void vdp_sprite_pattern16(uint8_t num, const uint8_t *data)
{
	uint8_t r;
	/* Reordena de filas naturales a los 4 cuadrantes del VDP:
	   izq-arriba, izq-abajo, der-arriba, der-abajo. */
	vdp_set_write_addr(SPRPAT + (uint16_t)num * 8);
	for (r = 0;  r < 8;  r++) VDPDAT = data[(r << 1)];        /* izq  filas 0-7  */
	for (r = 8;  r < 16; r++) VDPDAT = data[(r << 1)];        /* izq  filas 8-15 */
	for (r = 0;  r < 8;  r++) VDPDAT = data[(r << 1) + 1];    /* der  filas 0-7  */
	for (r = 8;  r < 16; r++) VDPDAT = data[(r << 1) + 1];    /* der  filas 8-15 */
}

void vdp_sprite(uint8_t id, uint8_t x, uint8_t y, uint8_t pattern, uint8_t color)
{
	vdp_set_write_addr(SPRATR + (uint16_t)id * 4);
	vram_wr(y);
	vram_wr(x);
	vram_wr(pattern);
	vram_wr(color & 0x0F);
}

void vdp_sprite_hide(uint8_t id)
{
	vdp_set_write_addr(SPRATR + (uint16_t)id * 4);
	vram_wr(SPRITE_HIDDEN_Y);
}

void vdp_sprites_clear(void)
{
	uint8_t id;
	for (id = 0; id < 32; id++) {
		vdp_set_write_addr(SPRATR + (uint16_t)id * 4);
		vram_wr(SPRITE_HIDDEN_Y);
	}
}

void vdp_wait_vsync(void)
{
	/* El bit7 del registro de estado es el flag de vblank; se pone a 1 al
	   entrar en el retrazo y se borra al leer el puerto 0x99. */
	while (!(VDPCMD & 0x80))
		;
}
