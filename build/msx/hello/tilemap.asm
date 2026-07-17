;--------------------------------------------------------
; File Created by SDCC : free open source ISO C Compiler
; Version 4.6.0 #16555 (Mac OS X ppc)
;--------------------------------------------------------
	.module tilemap
	
	.optsdcc -mz80 sdcccall(1)
;--------------------------------------------------------
; Public variables in this module
;--------------------------------------------------------
	.globl _vdp_set_tiles
	.globl _map_set
	.globl _map_draw
;--------------------------------------------------------
; special function registers
;--------------------------------------------------------
;--------------------------------------------------------
; ram data
;--------------------------------------------------------
	.area _DATA
_s_tiles:
	.ds 2
_s_cols:
	.ds 2
_s_rows:
	.ds 1
;--------------------------------------------------------
; ram data
;--------------------------------------------------------
	.area _INITIALIZED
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
;engine/src/msx/tilemap.c:18: void map_set(const uint8_t *tiles, uint16_t cols, uint8_t rows)
;	---------------------------------
; Function map_set
; ---------------------------------
_map_set::
	ld	(_s_tiles), hl
	ld	(_s_cols), de
;engine/src/msx/tilemap.c:22: s_rows = rows;
	ld	iy, #2
	add	iy, sp
	ld	a, 0 (iy)
	ld	(#_s_rows), a
;engine/src/msx/tilemap.c:23: }
	pop	hl
	inc	sp
	jp	(hl)
;engine/src/msx/tilemap.c:25: void map_draw(uint16_t camx, uint8_t camy)
;	---------------------------------
; Function map_draw
; ---------------------------------
_map_draw::
	push	ix
	ld	ix,	#0
	add	ix, sp
	ld	iy, #-43
	add	iy, sp
	ld	sp, iy
	ld	-3 (ix), l
	ld	-2 (ix), h
;engine/src/msx/tilemap.c:30: for (sy = 0; sy < VIEW_H; sy++) {
	ld	-1 (ix), #0x00
00109$:
;engine/src/msx/tilemap.c:32: uint16_t my = camy + sy;
	ld	a, 4 (ix)
	ld	-9 (ix), a
	ld	-8 (ix), #0x00
	ld	a, -1 (ix)
	ld	-7 (ix), a
	ld	-6 (ix), #0x00
	ld	e, -9 (ix)
	ld	d, #0x00
	ld	l, -7 (ix)
	ld	h, #0x00
	add	hl, de
	ld	-5 (ix), l
	ld	-4 (ix), h
	ld	a, -5 (ix)
	ld	-43 (ix), a
	ld	a, -4 (ix)
	ld	-42 (ix), a
;engine/src/msx/tilemap.c:33: if (my >= s_rows)
	ld	a, (_s_rows)
	ld	c, a
	ld	b, #0x00
	ld	a, -43 (ix)
	sub	a, c
	ld	a, -42 (ix)
	sbc	a, b
	jr	c, 00102$
;engine/src/msx/tilemap.c:34: my -= s_rows;                 /* wrap vertical */
	ld	a, (_s_rows+0)
	ld	-4 (ix), a
	ld	a, -43 (ix)
	ld	-9 (ix), a
	ld	a, -42 (ix)
	ld	-8 (ix), a
	ld	a, -4 (ix)
	ld	-7 (ix), a
	ld	-6 (ix), #0x00
	ld	a, -9 (ix)
	sub	a, -7 (ix)
	ld	-5 (ix), a
	ld	a, -8 (ix)
	sbc	a, -6 (ix)
	ld	-4 (ix), a
	ld	a, -5 (ix)
	ld	-43 (ix), a
	ld	a, -4 (ix)
	ld	-42 (ix), a
00102$:
;engine/src/msx/tilemap.c:35: maprow = s_tiles + my * s_cols;
	ld	de, (_s_cols)
	pop	hl
	push	hl
	call	__mulint
	ld	a, e
	ld	hl, #_s_tiles
	add	a, (hl)
	ld	-5 (ix), a
	inc	hl
	ld	a, d
	adc	a, (hl)
	ld	-4 (ix), a
;engine/src/msx/tilemap.c:37: for (sx = 0; sx < VIEW_W; sx++) {
	ld	c, #0x00
00107$:
;engine/src/msx/tilemap.c:38: uint16_t mx = camx + sx;
	ld	e, c
	ld	d, #0x00
	ld	l, -3 (ix)
	ld	h, -2 (ix)
	add	hl, de
	ex	de, hl
;engine/src/msx/tilemap.c:39: if (mx >= s_cols)
	ld	hl, #_s_cols
	ld	a, e
	sub	a, (hl)
	inc	hl
	ld	a, d
	sbc	a, (hl)
	jr	c, 00104$
;engine/src/msx/tilemap.c:40: mx -= s_cols;         /* wrap horizontal */
	ld	hl, #_s_cols
	ld	a, e
	sub	a, (hl)
	inc	hl
	ld	e, a
	ld	a, d
	sbc	a, (hl)
	ld	d, a
00104$:
;engine/src/msx/tilemap.c:41: rowbuf[sx] = maprow[mx];
	push	de
	ld	e, c
	ld	d, #0x00
	ld	hl, #4
	add	hl, sp
	add	hl, de
	pop	de
	ld	a, e
	add	a, -5 (ix)
	ld	e, a
	ld	a, d
	adc	a, -4 (ix)
	ld	d, a
	ld	a, (de)
	ld	(hl), a
;engine/src/msx/tilemap.c:37: for (sx = 0; sx < VIEW_W; sx++) {
	inc	c
	ld	a, c
	sub	a, #0x20
	jr	c, 00107$
;engine/src/msx/tilemap.c:43: vdp_set_tiles(0, sy, rowbuf, VIEW_W);
	ld	a, #0x20
	push	af
	inc	sp
	ld	hl, #3
	add	hl, sp
	push	hl
	ld	l, -1 (ix)
	xor	a, a
	call	_vdp_set_tiles
;engine/src/msx/tilemap.c:30: for (sy = 0; sy < VIEW_H; sy++) {
	inc	-1 (ix)
	ld	a, -1 (ix)
	sub	a, #0x18
	jp	c, 00109$
;engine/src/msx/tilemap.c:45: }
	ld	sp, ix
	pop	ix
	pop	hl
	inc	sp
	jp	(hl)
	.area _CODE
	.area _INITIALIZER
	.area _CABS (ABS)
