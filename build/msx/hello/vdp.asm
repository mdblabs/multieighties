;--------------------------------------------------------
; File Created by SDCC : free open source ISO C Compiler
; Version 4.6.0 #16555 (Mac OS X ppc)
;--------------------------------------------------------
	.module vdp
	
	.optsdcc -mz80 sdcccall(1)
;--------------------------------------------------------
; Public variables in this module
;--------------------------------------------------------
	.globl _vdp_set_mode
	.globl _vdp_set_color
	.globl _vdp_set_g1_color
	.globl _vdp_putchar
	.globl _vdp_print
	.globl _vdp_set_pattern
	.globl _vdp_set_tiles
	.globl _vdp_plot
	.globl _vdp_mc_plot
	.globl _vdp_sprite_config
	.globl _vdp_sprite_pattern8
	.globl _vdp_sprite_pattern16
	.globl _vdp_sprite
	.globl _vdp_sprite_hide
	.globl _vdp_sprites_clear
	.globl _vdp_wait_vsync
;--------------------------------------------------------
; special function registers
;--------------------------------------------------------
_VDPDAT	=	0x0098
_VDPCMD	=	0x0099
;--------------------------------------------------------
; ram data
;--------------------------------------------------------
	.area _DATA
_s_name_base:
	.ds 2
_s_pat_base:
	.ds 2
_s_width:
	.ds 1
_s_r1:
	.ds 1
;--------------------------------------------------------
; ram data
;--------------------------------------------------------
	.area _INITIALIZED
_s_bg:
	.ds 1
;--------------------------------------------------------
; absolute ram data
;--------------------------------------------------------
	.area _DABS (ABS)
	.area _DABS (ABS)
;--------------------------------------------------------
; global & static initialisations
;--------------------------------------------------------
	.area _HOME
	.area _GSINIT
	.area _GSFINAL
	.area _GSINIT
;--------------------------------------------------------
; Home
;--------------------------------------------------------
	.area _HOME
	.area _HOME
;--------------------------------------------------------
; code
;--------------------------------------------------------
	.area _CODE
;engine/src/msx/vdp.c:37: static void vdp_reg(uint8_t reg, uint8_t val)
;	---------------------------------
; Function vdp_reg
; ---------------------------------
_vdp_reg:
	ld	c, a
	ld	a, l
	out	(_VDPCMD), a
;engine/src/msx/vdp.c:40: VDPCMD = reg | 0x80;
	ld	a, c
	or	a, #0x80
	out	(_VDPCMD), a
;engine/src/msx/vdp.c:41: }
	ret
;engine/src/msx/vdp.c:43: static void vdp_set_write_addr(uint16_t addr)
;	---------------------------------
; Function vdp_set_write_addr
; ---------------------------------
_vdp_set_write_addr:
	ld	a, l
;engine/src/msx/vdp.c:45: VDPCMD = (uint8_t)addr;
	out	(_VDPCMD), a
;engine/src/msx/vdp.c:46: VDPCMD = (uint8_t)(addr >> 8) | 0x40;
	ld	a, h
	or	a, #0x40
	out	(_VDPCMD), a
;engine/src/msx/vdp.c:47: }
	ret
;engine/src/msx/vdp.c:49: static void vdp_set_read_addr(uint16_t addr)
;	---------------------------------
; Function vdp_set_read_addr
; ---------------------------------
_vdp_set_read_addr:
	ld	a, l
;engine/src/msx/vdp.c:51: VDPCMD = (uint8_t)addr;
	out	(_VDPCMD), a
;engine/src/msx/vdp.c:52: VDPCMD = (uint8_t)(addr >> 8) & 0x3F;
	ld	a, h
	and	a, #0x3f
	out	(_VDPCMD), a
;engine/src/msx/vdp.c:53: }
	ret
;engine/src/msx/vdp.c:56: static void vdp_fill(uint16_t addr, uint8_t val, uint16_t len)
;	---------------------------------
; Function vdp_fill
; ---------------------------------
_vdp_fill:
;engine/src/msx/vdp.c:58: vdp_set_write_addr(addr);
	call	_vdp_set_write_addr
;engine/src/msx/vdp.c:59: while (len--)
	ld	iy, #3
	add	iy, sp
	ld	c, 0 (iy)
	ld	b, 1 (iy)
00101$:
	ld	a, c
	ld	e, b
	dec	bc
	or	a, e
	jr	z, 00104$
;engine/src/msx/vdp.c:60: VDPDAT = val;
	ld	iy, #2
	add	iy, sp
	ld	a, 0 (iy)
	out	(_VDPDAT), a
	jr	00101$
00104$:
;engine/src/msx/vdp.c:61: }
	pop	hl
	pop	af
	inc	sp
	jp	(hl)
;engine/src/msx/vdp.c:64: static void vdp_copy(uint16_t addr, const uint8_t *src, uint16_t len)
;	---------------------------------
; Function vdp_copy
; ---------------------------------
_vdp_copy:
	push	ix
	ld	ix,	#0
	add	ix, sp
;engine/src/msx/vdp.c:66: vdp_set_write_addr(addr);
	push	de
	call	_vdp_set_write_addr
	pop	bc
;engine/src/msx/vdp.c:67: while (len--)
	ld	e, 4 (ix)
	ld	d, 5 (ix)
00101$:
	ld	a, e
	ld	l, d
	dec	de
	or	a, l
	jr	z, 00104$
;engine/src/msx/vdp.c:68: VDPDAT = *src++;
	ld	a, (bc)
	out	(_VDPDAT), a
	inc	bc
	jr	00101$
00104$:
;engine/src/msx/vdp.c:69: }
	pop	ix
	pop	hl
	pop	af
	jp	(hl)
;engine/src/msx/vdp.c:81: static void vram_wr(uint8_t v)
;	---------------------------------
; Function vram_wr
; ---------------------------------
_vram_wr:
;engine/src/msx/vdp.c:90: __endasm;
	nop
	nop
	nop
	nop
	nop
	nop
;engine/src/msx/vdp.c:91: VDPDAT = v;
	out	(_VDPDAT), a
;engine/src/msx/vdp.c:92: }
	ret
;engine/src/msx/vdp.c:128: void vdp_set_mode(vdp_mode_t mode)
;	---------------------------------
; Function vdp_set_mode
; ---------------------------------
_vdp_set_mode::
	push	ix
	ld	ix,	#0
	add	ix, sp
	push	af
	ld	e, a
;engine/src/msx/vdp.c:131: const uint8_t *regs = REGS[mode];
	ld	bc, #_REGS+0
	ld	l, e
	ld	h, #0x00
	add	hl, hl
	add	hl, hl
	add	hl, hl
	add	hl, bc
	ex	(sp), hl
;engine/src/msx/vdp.c:135: __endasm;
	di
;engine/src/msx/vdp.c:138: for (r = 0; r < 8; r++)
	pop	bc
	push	bc
	inc	bc
	ld	d, #0x00
00110$:
;engine/src/msx/vdp.c:139: vdp_reg(r, (r == 1) ? (regs[1] & ~0x40) : regs[r]);
	ld	a, d
	dec	a
	jr	nz, 00120$
	ld	a, (bc)
	and	a, #0xbf
	ld	l, a
	jr	00121$
00120$:
	ld	a, -2 (ix)
	add	a, d
	ld	l, a
	ld	a, -1 (ix)
	adc	a, #0x00
	ld	h, a
	ld	l, (hl)
00121$:
	push	bc
	push	de
	ld	a, d
	call	_vdp_reg
	pop	de
	pop	bc
;engine/src/msx/vdp.c:138: for (r = 0; r < 8; r++)
	inc	d
	ld	a, d
	sub	a, #0x08
	jr	c, 00110$
;engine/src/msx/vdp.c:141: switch (mode) {
	ld	a, e
	or	a, a
	jr	z, 00102$
	ld	a, e
	dec	a
	jr	z, 00103$
	ld	a, e
	cp	a, #0x02
	jp	z, 00104$
	sub	a, #0x03
	jp	z, 00106$
	jp	00109$
;engine/src/msx/vdp.c:142: case VDP_TEXT1:
00102$:
;engine/src/msx/vdp.c:143: s_name_base = NAME_TEXT1;
	ld	hl, #0x0000
	ld	(_s_name_base), hl
;engine/src/msx/vdp.c:144: s_pat_base = PGT_TEXT1;
	ld	h, #0x08
	ld	(_s_pat_base), hl
;engine/src/msx/vdp.c:145: s_width = 40;
	ld	hl, #_s_width
	ld	(hl), #0x28
;engine/src/msx/vdp.c:146: vdp_copy(PGT_TEXT1, BIOS_CGTABL, 2048);   /* fuente */
	ld	de, (#0x0004)
	push	bc
	ld	hl, #0x0800
	push	hl
	call	_vdp_copy
;engine/src/msx/vdp.c:147: vdp_fill(NAME_TEXT1, 0x20, 40 * 24);      /* espacios */
	ld	hl, #0x03c0
	push	hl
	ld	a, #0x20
	push	af
	inc	sp
	ld	hl, #0x0000
	call	_vdp_fill
	pop	bc
;engine/src/msx/vdp.c:148: break;
	jp	00109$
;engine/src/msx/vdp.c:150: case VDP_GRAPHIC1:
00103$:
;engine/src/msx/vdp.c:151: s_name_base = NAME_G1;
	ld	hl, #0x1800
	ld	(_s_name_base), hl
;engine/src/msx/vdp.c:152: s_pat_base = PGT_G1;
	ld	h, l
	ld	(_s_pat_base), hl
;engine/src/msx/vdp.c:153: s_width = 32;
	ld	hl, #_s_width
	ld	(hl), #0x20
;engine/src/msx/vdp.c:154: vdp_copy(PGT_G1, BIOS_CGTABL, 2048);      /* fuente */
	ld	de, (#0x0004)
	push	bc
	ld	hl, #0x0800
	push	hl
	ld	h, l
	call	_vdp_copy
;engine/src/msx/vdp.c:155: vdp_fill(NAME_G1, 0x20, 32 * 24);         /* espacios */
	ld	hl, #0x0300
	push	hl
	ld	a, #0x20
	push	af
	inc	sp
	ld	h, #0x18
	call	_vdp_fill
;engine/src/msx/vdp.c:156: vdp_fill(COL_G1, 0xF4, 32);               /* blanco s/ azul */
	ld	hl, #0x0020
	push	hl
	ld	a, #0xf4
	push	af
	inc	sp
	ld	hl, #0x2000
	call	_vdp_fill
;engine/src/msx/vdp.c:157: vdp_fill(SPRATR, 0xD0, 1);                /* desactiva sprites */
	ld	hl, #0x0001
	push	hl
	ld	a, #0xd0
	push	af
	inc	sp
	ld	hl, #0x1b00
	call	_vdp_fill
	pop	bc
;engine/src/msx/vdp.c:158: break;
	jp	00109$
;engine/src/msx/vdp.c:160: case VDP_GRAPHIC2:
00104$:
;engine/src/msx/vdp.c:161: s_name_base = NAME_G2;
	ld	hl, #0x1800
	ld	(_s_name_base), hl
;engine/src/msx/vdp.c:162: s_pat_base = PGT_G2;
	ld	h, l
	ld	(_s_pat_base), hl
;engine/src/msx/vdp.c:163: s_width = 32;
	ld	hl, #_s_width
	ld	(hl), #0x20
;engine/src/msx/vdp.c:165: vdp_set_write_addr(NAME_G2);
	push	bc
	ld	hl, #0x1800
	call	_vdp_set_write_addr
	pop	bc
;engine/src/msx/vdp.c:168: for (i = 0; i < 768; i++)
	ld	de, #0x0000
00112$:
;engine/src/msx/vdp.c:169: VDPDAT = (uint8_t)i;
	ld	a, e
	out	(_VDPDAT), a
;engine/src/msx/vdp.c:168: for (i = 0; i < 768; i++)
	inc	de
	ld	a, d
	sub	a, #0x03
	jr	c, 00112$
;engine/src/msx/vdp.c:171: vdp_fill(PGT_G2, 0x00, 6144);             /* todos los píxeles a 0 */
	push	bc
	ld	hl, #0x1800
	push	hl
	xor	a, a
	push	af
	inc	sp
	ld	h, l
	call	_vdp_fill
;engine/src/msx/vdp.c:172: vdp_fill(COL_G2, 0xF4, 6144);             /* tinta blanca / fondo azul */
	ld	hl, #0x1800
	push	hl
	ld	a, #0xf4
	push	af
	inc	sp
	ld	h, #0x20
	call	_vdp_fill
;engine/src/msx/vdp.c:173: vdp_fill(SPRATR, 0xD0, 1);
	ld	hl, #0x0001
	push	hl
	ld	a, #0xd0
	push	af
	inc	sp
	ld	hl, #0x1b00
	call	_vdp_fill
	pop	bc
;engine/src/msx/vdp.c:174: break;
	jr	00109$
;engine/src/msx/vdp.c:176: case VDP_MULTICOLOR:
00106$:
;engine/src/msx/vdp.c:177: s_name_base = NAME_MC;
	ld	hl, #0x0800
	ld	(_s_name_base), hl
;engine/src/msx/vdp.c:178: s_pat_base = PGT_MC;
	ld	h, l
	ld	(_s_pat_base), hl
;engine/src/msx/vdp.c:179: s_width = 32;
	ld	hl, #_s_width
	ld	(hl), #0x20
;engine/src/msx/vdp.c:181: vdp_set_write_addr(NAME_MC);
	push	bc
	ld	hl, #0x0800
	call	_vdp_set_write_addr
	pop	bc
;engine/src/msx/vdp.c:184: for (cy = 0; cy < 24; cy++)
	ld	e, #0x00
;engine/src/msx/vdp.c:185: for (cx = 0; cx < 32; cx++)
00144$:
	ld	l, e
	srl	l
	srl	l
	add	hl, hl
	add	hl, hl
	add	hl, hl
	add	hl, hl
	add	hl, hl
	ld	d, #0x00
00114$:
;engine/src/msx/vdp.c:186: VDPDAT = (uint8_t)(((cy >> 2) << 5) + cx);
	ld	a, d
	add	a, l
	out	(_VDPDAT), a
;engine/src/msx/vdp.c:185: for (cx = 0; cx < 32; cx++)
	inc	d
	ld	a, d
	sub	a, #0x20
	jr	c, 00114$
;engine/src/msx/vdp.c:184: for (cy = 0; cy < 24; cy++)
	inc	e
	ld	a, e
	sub	a, #0x18
	jr	c, 00144$
;engine/src/msx/vdp.c:188: vdp_fill(PGT_MC, 0x00, 1536);             /* bloques a color 0 */
	push	bc
	ld	hl, #0x0600
	push	hl
	xor	a, a
	push	af
	inc	sp
	ld	h, l
	call	_vdp_fill
;engine/src/msx/vdp.c:189: vdp_fill(SPRATR, 0xD0, 1);
	ld	hl, #0x0001
	push	hl
	ld	a, #0xd0
	push	af
	inc	sp
	ld	hl, #0x1b00
	call	_vdp_fill
	pop	bc
;engine/src/msx/vdp.c:191: }
00109$:
;engine/src/msx/vdp.c:194: s_r1 = regs[1];
	ld	a, (bc)
	ld	(#_s_r1), a
;engine/src/msx/vdp.c:195: vdp_reg(1, s_r1);
	ld	a, (_s_r1)
	ld	l, a
	ld	a, #0x01
	call	_vdp_reg
;engine/src/msx/vdp.c:196: }
	ld	sp, ix
	pop	ix
	ret
_REGS:
	.db #0x00	; 0
	.db #0xd0	; 208
	.db #0x00	; 0
	.db #0x00	; 0
	.db #0x01	; 1
	.db #0x00	; 0
	.db #0x00	; 0
	.db #0xf4	; 244
	.db #0x00	; 0
	.db #0xc0	; 192
	.db #0x06	; 6
	.db #0x80	; 128
	.db #0x00	; 0
	.db #0x36	; 54	'6'
	.db #0x07	; 7
	.db #0xf4	; 244
	.db #0x02	; 2
	.db #0xc0	; 192
	.db #0x06	; 6
	.db #0xff	; 255
	.db #0x03	; 3
	.db #0x36	; 54	'6'
	.db #0x07	; 7
	.db #0x04	; 4
	.db #0x00	; 0
	.db #0xc8	; 200
	.db #0x02	; 2
	.db #0x00	; 0
	.db #0x00	; 0
	.db #0x36	; 54	'6'
	.db #0x07	; 7
	.db #0x04	; 4
;engine/src/msx/vdp.c:198: void vdp_set_color(uint8_t fg, uint8_t bg)
;	---------------------------------
; Function vdp_set_color
; ---------------------------------
_vdp_set_color::
	ld	b, l
;engine/src/msx/vdp.c:200: s_bg = bg;
	ld	hl, #_s_bg
	ld	(hl), b
;engine/src/msx/vdp.c:201: vdp_reg(7, (fg << 4) | (bg & 0x0F));
	add	a, a
	add	a, a
	add	a, a
	add	a, a
	ld	c, a
	ld	a, b
	and	a, #0x0f
	or	a, c
	ld	l, a
	ld	a, #0x07
;engine/src/msx/vdp.c:202: }
	jp	_vdp_reg
;engine/src/msx/vdp.c:204: void vdp_set_g1_color(uint8_t group, uint8_t fg, uint8_t bg)
;	---------------------------------
; Function vdp_set_g1_color
; ---------------------------------
_vdp_set_g1_color::
;engine/src/msx/vdp.c:206: vdp_set_write_addr(COL_G1 + group);
	ld	e, a
	ld	d, #0x20
	ex	de, hl
	push	de
	call	_vdp_set_write_addr
	pop	hl
;engine/src/msx/vdp.c:207: VDPDAT = (fg << 4) | (bg & 0x0F);
	add	hl, hl
	add	hl, hl
	add	hl, hl
	add	hl, hl
	ld	iy, #2
	add	iy, sp
	ld	a, 0 (iy)
	and	a, #0x0f
	or	a, l
	out	(_VDPDAT), a
;engine/src/msx/vdp.c:208: }
	pop	hl
	inc	sp
	jp	(hl)
;engine/src/msx/vdp.c:214: void vdp_putchar(uint8_t col, uint8_t row, uint8_t ch)
;	---------------------------------
; Function vdp_putchar
; ---------------------------------
_vdp_putchar::
	push	ix
	ld	ix,	#0
	add	ix, sp
	ld	c, a
	ld	e, l
;engine/src/msx/vdp.c:216: vdp_set_write_addr(s_name_base + (uint16_t)row * s_width + col);
	ld	a, (_s_width)
	ld	h, a
	ld	l, #0x00
	ld	d, l
	ld	b, #0x08
00103$:
	add	hl, hl
	jr	nc, 00104$
	add	hl, de
00104$:
	djnz	00103$
	ex	de, hl
	ld	hl, (_s_name_base)
	add	hl, de
	ld	b, #0x00
	add	hl, bc
	call	_vdp_set_write_addr
;engine/src/msx/vdp.c:217: VDPDAT = ch;
	ld	a, 4 (ix)
	out	(_VDPDAT), a
;engine/src/msx/vdp.c:218: }
	pop	ix
	pop	hl
	inc	sp
	jp	(hl)
;engine/src/msx/vdp.c:220: void vdp_print(uint8_t col, uint8_t row, const char *s)
;	---------------------------------
; Function vdp_print
; ---------------------------------
_vdp_print::
	push	ix
	ld	ix,	#0
	add	ix, sp
	ld	c, a
	ld	e, l
;engine/src/msx/vdp.c:222: vdp_set_write_addr(s_name_base + (uint16_t)row * s_width + col);
	ld	a, (_s_width)
	ld	h, a
	ld	l, #0x00
	ld	d, l
	ld	b, #0x08
00123$:
	add	hl, hl
	jr	nc, 00124$
	add	hl, de
00124$:
	djnz	00123$
	ex	de, hl
	ld	hl, (_s_name_base)
	add	hl, de
	ld	b, #0x00
	add	hl, bc
	call	_vdp_set_write_addr
;engine/src/msx/vdp.c:223: while (*s)
	ld	l, 4 (ix)
	ld	h, 5 (ix)
00101$:
	ld	a, (hl)
	or	a, a
	jr	z, 00104$
;engine/src/msx/vdp.c:224: VDPDAT = (uint8_t)*s++;
	inc	hl
	out	(_VDPDAT), a
	jr	00101$
00104$:
;engine/src/msx/vdp.c:225: }
	pop	ix
	pop	hl
	pop	af
	jp	(hl)
;engine/src/msx/vdp.c:227: void vdp_set_pattern(uint8_t tile, const uint8_t *data8)
;	---------------------------------
; Function vdp_set_pattern
; ---------------------------------
_vdp_set_pattern::
;engine/src/msx/vdp.c:229: vdp_copy(s_pat_base + (uint16_t)tile * 8, data8, 8);
	ld	h, #0x00
	ld	l, a
	add	hl, hl
	add	hl, hl
	add	hl, hl
	ld	bc, (_s_pat_base)
	add	hl, bc
	ld	bc, #0x0008
	push	bc
	call	_vdp_copy
;engine/src/msx/vdp.c:230: }
	ret
;engine/src/msx/vdp.c:232: void vdp_set_tiles(uint8_t col, uint8_t row, const uint8_t *tiles, uint8_t n)
;	---------------------------------
; Function vdp_set_tiles
; ---------------------------------
_vdp_set_tiles::
	push	ix
	ld	ix,	#0
	add	ix, sp
	ld	c, a
	ld	e, l
;engine/src/msx/vdp.c:234: vdp_set_write_addr(s_name_base + (uint16_t)row * s_width + col);
	ld	a, (_s_width)
	ld	h, a
	ld	l, #0x00
	ld	d, l
	ld	b, #0x08
00123$:
	add	hl, hl
	jr	nc, 00124$
	add	hl, de
00124$:
	djnz	00123$
	ex	de, hl
	ld	hl, (_s_name_base)
	add	hl, de
	ld	b, #0x00
	add	hl, bc
	call	_vdp_set_write_addr
;engine/src/msx/vdp.c:235: while (n--)
	ld	c, 4 (ix)
	ld	b, 5 (ix)
	ld	e, 6 (ix)
00101$:
	ld	a, e
	dec	e
	or	a, a
	jr	z, 00104$
;engine/src/msx/vdp.c:236: VDPDAT = *tiles++;
	ld	a, (bc)
	out	(_VDPDAT), a
	inc	bc
	jr	00101$
00104$:
;engine/src/msx/vdp.c:237: }
	pop	ix
	pop	hl
	pop	af
	inc	sp
	jp	(hl)
;engine/src/msx/vdp.c:239: void vdp_plot(uint16_t x, uint8_t y, uint8_t color)
;	---------------------------------
; Function vdp_plot
; ---------------------------------
_vdp_plot::
	push	ix
	ld	ix,	#0
	add	ix, sp
	dec	sp
	ex	de, hl
;engine/src/msx/vdp.c:244: if (x >= 256 || y >= 192)
	ld	c, e
	ld	b, d
	ld	a, b
	sub	a, #0x01
	jr	nc, 00104$
	ld	a, 4 (ix)
	sub	a, #0xc0
;engine/src/msx/vdp.c:245: return;
	jr	nc, 00104$
;engine/src/msx/vdp.c:248: addr = ((uint16_t)(y & 0xF8) << 5) + (x & 0xF8) + (y & 7);
	ld	a, 4 (ix)
	ld	-1 (ix), a
	and	a, #0xf8
	ld	l, a
	ld	h, #0x00
	add	hl, hl
	add	hl, hl
	add	hl, hl
	add	hl, hl
	add	hl, hl
	ld	a, c
	and	a, #0xf8
	ld	c, a
	ld	b, #0x00
	add	hl, bc
	ld	a, -1 (ix)
	and	a, #0x07
	ld	c, a
	ld	b, #0x00
	add	hl, bc
;engine/src/msx/vdp.c:249: mask = (uint8_t)(0x80 >> (x & 7));
	ld	a, e
	and	a, #0x07
	ld	b, a
	ld	c, #0x80
	xor	a, a
	inc	b
	jr	00115$
00114$:
	sra	a
	rr	c
00115$:
	djnz	00114$
;engine/src/msx/vdp.c:252: vdp_set_read_addr(addr);
	push	hl
	push	bc
	call	_vdp_set_read_addr
	pop	bc
	pop	hl
;engine/src/msx/vdp.c:253: b = VDPDAT;
	in	a, (_VDPDAT)
;engine/src/msx/vdp.c:254: b |= mask;
	or	a, c
	ld	c, a
;engine/src/msx/vdp.c:255: vdp_set_write_addr(addr);
	push	hl
	push	bc
	call	_vdp_set_write_addr
	pop	bc
	pop	hl
;engine/src/msx/vdp.c:256: VDPDAT = b;
	ld	a, c
	out	(_VDPDAT), a
;engine/src/msx/vdp.c:259: vdp_set_write_addr(COL_G2 + addr);
	ld	bc, #0x2000
	add	hl, bc
	call	_vdp_set_write_addr
;engine/src/msx/vdp.c:260: VDPDAT = (color << 4) | (s_bg & 0x0F);
	ld	a, 5 (ix)
	add	a, a
	add	a, a
	add	a, a
	add	a, a
	ld	c, a
	ld	a, (_s_bg)
	and	a, #0x0f
	or	a, c
	out	(_VDPDAT), a
00104$:
;engine/src/msx/vdp.c:261: }
	inc	sp
	pop	ix
	pop	hl
	pop	af
	jp	(hl)
;engine/src/msx/vdp.c:263: void vdp_mc_plot(uint8_t bx, uint8_t by, uint8_t color)
;	---------------------------------
; Function vdp_mc_plot
; ---------------------------------
_vdp_mc_plot::
	push	ix
	ld	ix,	#0
	add	ix, sp
	push	af
	dec	sp
	ld	-1 (ix), a
	ld	c, l
;engine/src/msx/vdp.c:268: if (bx >= 64 || by >= 48)
	ld	a, -1 (ix)
	sub	a, #0x40
	jr	nc, 00107$
	ld	a, c
	sub	a, #0x30
;engine/src/msx/vdp.c:269: return;
	jr	nc, 00107$
;engine/src/msx/vdp.c:271: cy = by >> 1;
	ld	l, c
	srl	l
;engine/src/msx/vdp.c:273: addr = ((uint16_t)(cy >> 2) << 8) + ((uint16_t)(bx >> 1) << 3)
	ld	e, l
	srl	e
	srl	e
	ld	-2 (ix), e
	ld	-3 (ix), #0x00
	ld	e, -1 (ix)
	srl	e
	ld	d, #0x00
	ex	de, hl
	add	hl, hl
	add	hl, hl
	add	hl, hl
	ex	de, hl
	ld	d, -2 (ix)
;engine/src/msx/vdp.c:274: + ((cy & 3) << 1) + (by & 1);
	ld	a, l
	and	a, #0x03
	ld	l, a
	ld	h, #0x00
	add	hl, hl
	add	hl, de
	ld	a, c
	and	a, #0x01
	ld	c, a
	ld	b, #0x00
	add	hl, bc
;engine/src/msx/vdp.c:276: vdp_set_read_addr(addr);
	push	hl
	call	_vdp_set_read_addr
	pop	de
;engine/src/msx/vdp.c:277: b = VDPDAT;
	in	a, (_VDPDAT)
	ld	c, a
;engine/src/msx/vdp.c:278: if (bx & 1)
	bit	0, -1 (ix)
	jr	z, 00105$
;engine/src/msx/vdp.c:279: b = (b & 0xF0) | (color & 0x0F);   /* bloque derecho: nibble bajo */
	ld	a, c
	and	a, #0xf0
	ld	c, a
	ld	a, 4 (ix)
	and	a, #0x0f
	or	a, c
	ld	c, a
	jr	00106$
00105$:
;engine/src/msx/vdp.c:281: b = (b & 0x0F) | (color << 4);     /* bloque izquierdo: nibble alto */
	ld	a, c
	and	a, #0x0f
	ld	c, a
	ld	a, 4 (ix)
	add	a, a
	add	a, a
	add	a, a
	add	a, a
	or	a, c
	ld	c, a
00106$:
;engine/src/msx/vdp.c:282: vdp_set_write_addr(addr);
	push	bc
	ex	de, hl
	call	_vdp_set_write_addr
	pop	bc
;engine/src/msx/vdp.c:283: VDPDAT = b;
	ld	a, c
	out	(_VDPDAT), a
00107$:
;engine/src/msx/vdp.c:284: }
	ld	sp, ix
	pop	ix
	pop	hl
	inc	sp
	jp	(hl)
;engine/src/msx/vdp.c:290: void vdp_sprite_config(vdp_sprite_size_t size, uint8_t magnify)
;	---------------------------------
; Function vdp_sprite_config
; ---------------------------------
_vdp_sprite_config::
	ld	b, a
;engine/src/msx/vdp.c:292: s_r1 = (s_r1 & ~0x03)
	ld	a, (_s_r1+0)
	and	a, #0xfc
	ld	c, a
;engine/src/msx/vdp.c:293: | (size == VDP_SPRITE_16 ? 0x02 : 0x00)
	dec	b
	ld	a, #0x02
	jr	z, 00104$
	xor	a, a
00104$:
	or	a, c
;engine/src/msx/vdp.c:294: | (magnify ? 0x01 : 0x00);
	inc	l
	dec	l
	ld	c, #0x01
	jr	nz, 00106$
	ld	c, #0x00
00106$:
	or	a, c
	ld	(#_s_r1), a
;engine/src/msx/vdp.c:295: vdp_reg(1, s_r1);
	ld	a, (_s_r1)
	ld	l, a
	ld	a, #0x01
;engine/src/msx/vdp.c:296: }
	jp	_vdp_reg
;engine/src/msx/vdp.c:298: void vdp_sprite_pattern8(uint8_t num, const uint8_t *data)
;	---------------------------------
; Function vdp_sprite_pattern8
; ---------------------------------
_vdp_sprite_pattern8::
;engine/src/msx/vdp.c:300: vdp_copy(SPRPAT + (uint16_t)num * 8, data, 8);
	ld	h, #0x00
	ld	l, a
	add	hl, hl
	add	hl, hl
	add	hl, hl
	ld	a, h
	add	a, #0x38
	ld	bc, #0x0008
	push	bc
	ld	h, a
	call	_vdp_copy
;engine/src/msx/vdp.c:301: }
	ret
;engine/src/msx/vdp.c:303: void vdp_sprite_pattern16(uint8_t num, const uint8_t *data)
;	---------------------------------
; Function vdp_sprite_pattern16
; ---------------------------------
_vdp_sprite_pattern16::
;engine/src/msx/vdp.c:308: vdp_set_write_addr(SPRPAT + (uint16_t)num * 8);
	ld	h, #0x00
	ld	l, a
	add	hl, hl
	add	hl, hl
	add	hl, hl
	ld	a, h
	add	a, #0x38
	push	de
	ld	h, a
	call	_vdp_set_write_addr
	pop	de
;engine/src/msx/vdp.c:309: for (r = 0;  r < 8;  r++) VDPDAT = data[(r << 1)];        /* izq  filas 0-7  */
	ld	c, #0x00
00105$:
	ld	l, c
	ld	h, #0x00
	add	hl, hl
	add	hl, de
	ld	a, (hl)
	out	(_VDPDAT), a
	inc	c
	ld	a, c
	sub	a, #0x08
	jr	c, 00105$
;engine/src/msx/vdp.c:310: for (r = 8;  r < 16; r++) VDPDAT = data[(r << 1)];        /* izq  filas 8-15 */
	ld	c, #0x08
00107$:
	ld	l, c
	ld	h, #0x00
	add	hl, hl
	add	hl, de
	ld	a, (hl)
	out	(_VDPDAT), a
	inc	c
	ld	a, c
	sub	a, #0x10
	jr	c, 00107$
;engine/src/msx/vdp.c:311: for (r = 0;  r < 8;  r++) VDPDAT = data[(r << 1) + 1];    /* der  filas 0-7  */
	ld	c, #0x00
00109$:
	ld	l, c
	ld	h, #0x00
	add	hl, hl
	inc	hl
	add	hl, de
	ld	a, (hl)
	out	(_VDPDAT), a
	inc	c
	ld	a, c
	sub	a, #0x08
	jr	c, 00109$
;engine/src/msx/vdp.c:312: for (r = 8;  r < 16; r++) VDPDAT = data[(r << 1) + 1];    /* der  filas 8-15 */
	ld	c, #0x08
00111$:
	ld	l, c
	ld	h, #0x00
	add	hl, hl
	inc	hl
	add	hl, de
	ld	a, (hl)
	out	(_VDPDAT), a
	inc	c
	ld	a, c
	sub	a, #0x10
	jr	c, 00111$
;engine/src/msx/vdp.c:313: }
	ret
;engine/src/msx/vdp.c:315: void vdp_sprite(uint8_t id, uint8_t x, uint8_t y, uint8_t pattern, uint8_t color)
;	---------------------------------
; Function vdp_sprite
; ---------------------------------
_vdp_sprite::
	ld	c, l
;engine/src/msx/vdp.c:317: vdp_set_write_addr(SPRATR + (uint16_t)id * 4);
	ld	l, a
	ld	h, #0x00
	add	hl, hl
	add	hl, hl
	ld	a, h
	add	a, #0x1b
	push	bc
	ld	h, a
	call	_vdp_set_write_addr
;engine/src/msx/vdp.c:318: vram_wr(y);
	ld	hl, #4
	add	hl, sp
	ld	a, (hl)
	call	_vram_wr
	pop	bc
;engine/src/msx/vdp.c:319: vram_wr(x);
	ld	a, c
	call	_vram_wr
;engine/src/msx/vdp.c:320: vram_wr(pattern);
	ld	hl, #3
	add	hl, sp
	ld	a, (hl)
	call	_vram_wr
;engine/src/msx/vdp.c:321: vram_wr(color & 0x0F);
	ld	hl, #4
	add	hl, sp
	ld	a, (hl)
	and	a, #0x0f
	call	_vram_wr
;engine/src/msx/vdp.c:322: }
	pop	hl
	pop	af
	inc	sp
	jp	(hl)
;engine/src/msx/vdp.c:324: void vdp_sprite_hide(uint8_t id)
;	---------------------------------
; Function vdp_sprite_hide
; ---------------------------------
_vdp_sprite_hide::
;engine/src/msx/vdp.c:326: vdp_set_write_addr(SPRATR + (uint16_t)id * 4);
	ld	h, #0x00
	ld	l, a
	add	hl, hl
	add	hl, hl
	ld	a, h
	add	a, #0x1b
	ld	h, a
	call	_vdp_set_write_addr
;engine/src/msx/vdp.c:327: vram_wr(SPRITE_HIDDEN_Y);
	ld	a, #0xd5
;engine/src/msx/vdp.c:328: }
	jp	_vram_wr
;engine/src/msx/vdp.c:330: void vdp_sprites_clear(void)
;	---------------------------------
; Function vdp_sprites_clear
; ---------------------------------
_vdp_sprites_clear::
;engine/src/msx/vdp.c:333: for (id = 0; id < 32; id++) {
	ld	c, #0x00
00102$:
;engine/src/msx/vdp.c:334: vdp_set_write_addr(SPRATR + (uint16_t)id * 4);
	ld	l, c
	ld	h, #0x00
	add	hl, hl
	add	hl, hl
	ld	a, #0x1b
	push	bc
	ld	h, a
	call	_vdp_set_write_addr
;engine/src/msx/vdp.c:335: vram_wr(SPRITE_HIDDEN_Y);
	ld	a, #0xd5
	call	_vram_wr
	pop	bc
;engine/src/msx/vdp.c:333: for (id = 0; id < 32; id++) {
	inc	c
	ld	a, c
	sub	a, #0x20
	jr	c, 00102$
;engine/src/msx/vdp.c:337: }
	ret
;engine/src/msx/vdp.c:339: void vdp_wait_vsync(void)
;	---------------------------------
; Function vdp_wait_vsync
; ---------------------------------
_vdp_wait_vsync::
;engine/src/msx/vdp.c:343: while (!(VDPCMD & 0x80))
00101$:
	in	a, (_VDPCMD)
	rlca
	jr	nc, 00101$
;engine/src/msx/vdp.c:345: }
	ret
	.area _CODE
	.area _INITIALIZER
__xinit__s_bg:
	.db #0x04	; 4
	.area _CABS (ABS)
