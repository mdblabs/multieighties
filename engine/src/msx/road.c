/*
 * road.c — motor de carretera pseudo-3D para MSX1 (ver road.h).
 *
 * Modelo: la carretera son 'rows' filas de tiles, de la más cercana (abajo,
 * fila de pantalla 23) al horizonte (arriba). Para cada fila se calcula:
 *   - semiancho por PERSPECTIVA (interpolado entre near_hw y far_hw),
 *   - centro horizontal desplazado por la CURVA (acumulando curvatura, de modo
 *     que el desvío crece cuadráticamente con la distancia, como una curva real),
 *   - color de banda según la profundidad del mundo (pos + z), que al avanzar
 *     'pos' se desplaza hacia el jugador (sensación de velocidad).
 * Las COLINAS mueven el horizonte arriba/abajo (cabeceo) según la pendiente del
 * segmento cercano, variando cuántas filas de carretera se ven.
 */
#include "msx/vdp.h"
#include "msx/road.h"

/* --- Constantes de ajuste --------------------------------------------------*/
#define MAXROWS    22
#define CENTER     16          /* columna central (de 32)          */
#define CURVE_SH   11          /* escala del desvío de curva (>>)  */
#define HILL_SH    2           /* escala del cabeceo a tiles (>>)  */
#define HILL_EASE  3           /* suavizado del cabeceo (>>)       */
#define MAX_BOB    5           /* cabeceo máximo del horizonte (tiles) */

/* Tiles (cada uno en su grupo de color de GRAPHIC1). */
#define RT_SKY      0
#define RT_GRASS1   8
#define RT_GRASS2   16
#define RT_ROAD     24
#define RT_RUMBLE1  32
#define RT_RUMBLE2  40
#define RT_LINE     48

static const uint8_t PAT_BLANK[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
static const uint8_t PAT_SOLID[8] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };

static road_config_t cfg;
static const road_seg_t *track;
static uint16_t total;             /* longitud total de la pista      */
static uint8_t  segAt[256];        /* z (mod total) -> índice segmento */

static uint8_t hw[MAXROWS];        /* semiancho por fila              */
static uint8_t zstep[MAXROWS];     /* incremento de z por fila        */
static uint8_t skyrow[32];
static int16_t hill_view;          /* cabeceo suavizado (estado)      */

void road_init(const road_config_t *c)
{
	uint8_t i;
	cfg = *c;

	vdp_set_mode(VDP_GRAPHIC1);
	vdp_set_color(15, cfg.c_sky);

	vdp_set_pattern(RT_SKY,     PAT_BLANK);
	vdp_set_pattern(RT_GRASS1,  PAT_SOLID);
	vdp_set_pattern(RT_GRASS2,  PAT_SOLID);
	vdp_set_pattern(RT_ROAD,    PAT_SOLID);
	vdp_set_pattern(RT_RUMBLE1, PAT_SOLID);
	vdp_set_pattern(RT_RUMBLE2, PAT_SOLID);
	vdp_set_pattern(RT_LINE,    PAT_SOLID);

	/* Cada tile en un grupo (código>>3): 0,1,2,3,4,5,6. */
	vdp_set_g1_color(0, cfg.c_sky,     cfg.c_sky);
	vdp_set_g1_color(1, cfg.c_grass1,  cfg.c_grass1);
	vdp_set_g1_color(2, cfg.c_grass2,  cfg.c_grass2);
	vdp_set_g1_color(3, cfg.c_road,    cfg.c_road);
	vdp_set_g1_color(4, cfg.c_rumble1, cfg.c_rumble1);
	vdp_set_g1_color(5, cfg.c_rumble2, cfg.c_rumble2);
	vdp_set_g1_color(6, cfg.c_line,    cfg.c_line);

	for (i = 0; i < 32; i++)
		skyrow[i] = RT_SKY;

	hill_view = 0;
}

void road_track(const road_seg_t *segs, uint8_t n)
{
	uint8_t s;
	uint16_t z = 0;
	track = segs;
	total = 0;
	for (s = 0; s < n; s++)
		total += segs[s].length;
	if (total > 256)
		total = 256;
	/* Tabla z -> segmento. */
	for (s = 0; s < n && z < total; s++) {
		uint8_t k = segs[s].length;
		while (k-- && z < total)
			segAt[z++] = s;
	}
}

static void compute_tables(uint8_t rows)
{
	uint8_t r;
	uint8_t span = (rows > 1) ? (rows - 1) : 1;
	for (r = 0; r < rows; r++) {
		hw[r] = cfg.far_hw +
		        (uint8_t)((uint16_t)(cfg.near_hw - cfg.far_hw) * (span - r) / span);
		zstep[r] = 1 + (r >> 1);          /* z crece con la distancia */
	}
}

void road_render(uint16_t pos, int8_t steer)
{
	int16_t dx = 0, xoff = 0;
	uint16_t zacc = 0;
	uint8_t r, col, rows, horizon;
	int16_t bob;
	int8_t nearhill;
	uint8_t rowbuf[32];

	/* --- Colina: cabeceo del horizonte según la pendiente cercana --- */
	nearhill = track[segAt[pos % total]].hill;
	{
		int16_t tgt = (int16_t)nearhill * cfg.hill_gain;
		hill_view += (tgt - hill_view) >> HILL_EASE;
	}
	bob = hill_view >> HILL_SH;               /* a tiles */
	if (bob >  MAX_BOB) bob =  MAX_BOB;
	if (bob < -MAX_BOB) bob = -MAX_BOB;

	horizon = (uint8_t)((int16_t)cfg.horizon - bob);
	rows = 24 - horizon;
	if (rows > MAXROWS) rows = MAXROWS;
	if (rows < 2) rows = 2;
	horizon = 24 - rows;

	compute_tables(rows);

	/* --- Cielo (filas 0..horizon-1) --- */
	for (r = 0; r < horizon; r++)
		vdp_set_tiles(0, r, skyrow, 32);

	/* --- Carretera: de la fila cercana (r=0, pantalla 23) al horizonte --- */
	for (r = 0; r < rows; r++) {
		uint16_t worldz = pos + zacc;
		uint8_t  band = (uint8_t)((worldz >> cfg.stripe) & 1);
		int8_t   curve = track[segAt[worldz % total]].curve;
		int16_t  cx;
		uint8_t  half = hw[r];
		uint8_t  lane2 = (uint8_t)((half << 1) / 3);
		uint8_t  grass  = band ? RT_GRASS1  : RT_GRASS2;
		uint8_t  rumble = band ? RT_RUMBLE2 : RT_RUMBLE1;

		dx += curve;
		xoff += dx;
		cx = CENTER + (int16_t)(((int32_t)xoff * cfg.curve_gain) >> CURVE_SH) - steer;

		for (col = 0; col < 32; col++) {
			int16_t d = (int16_t)col - cx;
			uint8_t ad = (d < 0) ? (uint8_t)(-d) : (uint8_t)d;
			uint8_t t;
			if (ad > half) {
				t = grass;
			} else if (ad == half) {
				t = rumble;
			} else {
				t = RT_ROAD;
				if (band) {                       /* líneas discontinuas */
					if (cfg.lanes >= 1 && d == 0)
						t = RT_LINE;
					else if (cfg.lanes >= 2 && ad == lane2)
						t = RT_LINE;
				}
			}
			rowbuf[col] = t;
		}
		vdp_set_tiles(0, (uint8_t)(23 - r), rowbuf, 32);

		zacc += zstep[r];
	}
}
