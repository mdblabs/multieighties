;--------------------------------------------------------
; File Created by SDCC : free open source ISO C Compiler
; Version 4.6.0 #16555 (Mac OS X ppc)
;--------------------------------------------------------
	.module road
	
	.optsdcc -mz80 sdcccall(1)
;--------------------------------------------------------
; Public variables in this module
;--------------------------------------------------------
	.globl _vdp_set_tiles
	.globl _vdp_set_pattern
	.globl _vdp_set_g1_color
	.globl _vdp_set_color
	.globl _vdp_set_mode
	.globl _road_init
	.globl _road_track
	.globl _road_render
;--------------------------------------------------------
; special function registers
;--------------------------------------------------------
;--------------------------------------------------------
; ram data
;--------------------------------------------------------
	.area _DATA
_cfg:
	.ds 14
_track:
	.ds 2
_total:
	.ds 2
_segAt:
	.ds 256
_hw:
	.ds 22
_zstep:
	.ds 22
_skyrow:
	.ds 32
_hill_view:
	.ds 2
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
;engine/src/msx/road.c:47: void road_init(const road_config_t *c)
;	---------------------------------
; Function road_init
; ---------------------------------
_road_init::
	ex	de, hl
;engine/src/msx/road.c:50: cfg = *c;
	ld	hl, #0x000e
	push	hl
	ld	hl, #_cfg
	call	___memcpy
;engine/src/msx/road.c:52: vdp_set_mode(VDP_GRAPHIC1);
	ld	a, #0x01
	call	_vdp_set_mode
;engine/src/msx/road.c:53: vdp_set_color(15, cfg.c_sky);
	ld	hl, #(_cfg + 7)
	ld	l, (hl)
	ld	a, #0x0f
	call	_vdp_set_color
;engine/src/msx/road.c:55: vdp_set_pattern(RT_SKY,     PAT_BLANK);
	ld	de, #_PAT_BLANK
	xor	a, a
	call	_vdp_set_pattern
;engine/src/msx/road.c:56: vdp_set_pattern(RT_GRASS1,  PAT_SOLID);
	ld	de, #_PAT_SOLID+0
	push	de
	ld	a, #0x08
	call	_vdp_set_pattern
	pop	de
;engine/src/msx/road.c:57: vdp_set_pattern(RT_GRASS2,  PAT_SOLID);
	push	de
	ld	a, #0x10
	call	_vdp_set_pattern
	pop	de
;engine/src/msx/road.c:58: vdp_set_pattern(RT_ROAD,    PAT_SOLID);
	push	de
	ld	a, #0x18
	call	_vdp_set_pattern
	pop	de
;engine/src/msx/road.c:59: vdp_set_pattern(RT_RUMBLE1, PAT_SOLID);
	push	de
	ld	a, #0x20
	call	_vdp_set_pattern
	pop	de
;engine/src/msx/road.c:60: vdp_set_pattern(RT_RUMBLE2, PAT_SOLID);
	push	de
	ld	a, #0x28
	call	_vdp_set_pattern
	pop	de
;engine/src/msx/road.c:61: vdp_set_pattern(RT_LINE,    PAT_SOLID);
	ld	a, #0x30
	call	_vdp_set_pattern
;engine/src/msx/road.c:64: vdp_set_g1_color(0, cfg.c_sky,     cfg.c_sky);
	ld	a, (#(_cfg + 7) + 0)
	push	af
	inc	sp
	ld	l, a
	xor	a, a
	call	_vdp_set_g1_color
;engine/src/msx/road.c:65: vdp_set_g1_color(1, cfg.c_grass1,  cfg.c_grass1);
	ld	a, (#_cfg + 8)
	push	af
	inc	sp
	ld	l, a
	ld	a, #0x01
	call	_vdp_set_g1_color
;engine/src/msx/road.c:66: vdp_set_g1_color(2, cfg.c_grass2,  cfg.c_grass2);
	ld	a, (#_cfg + 9)
	push	af
	inc	sp
	ld	l, a
	ld	a, #0x02
	call	_vdp_set_g1_color
;engine/src/msx/road.c:67: vdp_set_g1_color(3, cfg.c_road,    cfg.c_road);
	ld	a, (#_cfg + 10)
	push	af
	inc	sp
	ld	l, a
	ld	a, #0x03
	call	_vdp_set_g1_color
;engine/src/msx/road.c:68: vdp_set_g1_color(4, cfg.c_rumble1, cfg.c_rumble1);
	ld	a, (#_cfg + 11)
	push	af
	inc	sp
	ld	l, a
	ld	a, #0x04
	call	_vdp_set_g1_color
;engine/src/msx/road.c:69: vdp_set_g1_color(5, cfg.c_rumble2, cfg.c_rumble2);
	ld	a, (#_cfg + 12)
	push	af
	inc	sp
	ld	l, a
	ld	a, #0x05
	call	_vdp_set_g1_color
;engine/src/msx/road.c:70: vdp_set_g1_color(6, cfg.c_line,    cfg.c_line);
	ld	a, (#_cfg + 13)
	push	af
	inc	sp
	ld	l, a
	ld	a, #0x06
	call	_vdp_set_g1_color
;engine/src/msx/road.c:72: for (i = 0; i < 32; i++)
	ld	bc, #_skyrow+0
	ld	e, #0x00
00102$:
;engine/src/msx/road.c:73: skyrow[i] = RT_SKY;
	ld	l, e
	ld	h, #0x00
	add	hl, bc
	ld	(hl), #0x00
;engine/src/msx/road.c:72: for (i = 0; i < 32; i++)
	inc	e
	ld	a, e
	sub	a, #0x20
	jr	c, 00102$
;engine/src/msx/road.c:75: hill_view = 0;
	ld	hl, #0x0000
	ld	(_hill_view), hl
;engine/src/msx/road.c:76: }
	ret
_PAT_BLANK:
	.db #0x00	; 0
	.db #0x00	; 0
	.db #0x00	; 0
	.db #0x00	; 0
	.db #0x00	; 0
	.db #0x00	; 0
	.db #0x00	; 0
	.db #0x00	; 0
_PAT_SOLID:
	.db #0xff	; 255
	.db #0xff	; 255
	.db #0xff	; 255
	.db #0xff	; 255
	.db #0xff	; 255
	.db #0xff	; 255
	.db #0xff	; 255
	.db #0xff	; 255
;engine/src/msx/road.c:78: void road_track(const road_seg_t *segs, uint8_t n)
;	---------------------------------
; Function road_track
; ---------------------------------
_road_track::
	push	ix
	ld	ix,	#0
	add	ix, sp
	push	af
	push	af
	ld	c, l
	ld	b, h
;engine/src/msx/road.c:81: uint16_t z = 0;
	xor	a, a
	ld	-2 (ix), a
	ld	-1 (ix), a
;engine/src/msx/road.c:82: track = segs;
	ld	(_track), bc
;engine/src/msx/road.c:83: total = 0;
	ld	hl, #0x0000
	ld	(_total), hl
;engine/src/msx/road.c:84: for (s = 0; s < n; s++)
	ld	-3 (ix), #0x00
00110$:
;engine/src/msx/road.c:85: total += segs[s].length;
	ld	de, (_total)
;engine/src/msx/road.c:84: for (s = 0; s < n; s++)
	ld	a, -3 (ix)
	sub	a, 4 (ix)
	jr	nc, 00101$
;engine/src/msx/road.c:85: total += segs[s].length;
	push	de
	ld	e, -3 (ix)
	ld	d, #0x00
	ld	l, e
	ld	h, d
	add	hl, hl
	add	hl, de
	pop	de
	add	hl, bc
	ld	l, (hl)
	ld	h, #0x00
	add	hl, de
	ld	(_total), hl
;engine/src/msx/road.c:84: for (s = 0; s < n; s++)
	inc	-3 (ix)
	jr	00110$
00101$:
;engine/src/msx/road.c:86: if (total > 256)
	xor	a, a
	cp	a, e
	ld	a, #0x01
	sbc	a, d
	jr	nc, 00135$
;engine/src/msx/road.c:87: total = 256;
	ld	hl, #0x0100
	ld	(_total), hl
;engine/src/msx/road.c:89: for (s = 0; s < n && z < total; s++) {
00135$:
	ld	de, #_segAt+0
	ld	-4 (ix), #0x00
00114$:
	ld	a, -4 (ix)
	sub	a, 4 (ix)
	jr	nc, 00116$
	ld	hl, #_total
	ld	a, -2 (ix)
	sub	a, (hl)
	ld	a, -1 (ix)
	inc	hl
	sbc	a, (hl)
	jr	nc, 00116$
;engine/src/msx/road.c:90: uint8_t k = segs[s].length;
	push	de
	ld	e, -4 (ix)
	ld	d, #0x00
	ld	l, e
	ld	h, d
	add	hl, hl
	add	hl, de
	pop	de
	add	hl, bc
	ld	a, (hl)
	ld	-3 (ix), a
;engine/src/msx/road.c:91: while (k-- && z < total)
00105$:
	ld	a, -3 (ix)
	dec	-3 (ix)
	or	a, a
	jr	z, 00137$
	ld	hl, #_total
	ld	a, -2 (ix)
	sub	a, (hl)
	ld	a, -1 (ix)
	inc	hl
	sbc	a, (hl)
	jr	nc, 00137$
;engine/src/msx/road.c:92: segAt[z++] = s;
	ld	l, -2 (ix)
	ld	h, -1 (ix)
	add	hl, de
	inc	-2 (ix)
	jr	nz, 00193$
	inc	-1 (ix)
00193$:
	ld	a, -4 (ix)
	ld	(hl), a
	jr	00105$
00137$:
;engine/src/msx/road.c:89: for (s = 0; s < n && z < total; s++) {
	inc	-4 (ix)
	jr	00114$
00116$:
;engine/src/msx/road.c:94: }
	ld	sp, ix
	pop	ix
	pop	hl
	inc	sp
	jp	(hl)
;engine/src/msx/road.c:96: static void compute_tables(uint8_t rows)
;	---------------------------------
; Function compute_tables
; ---------------------------------
_compute_tables:
	push	ix
	ld	ix,	#0
	add	ix, sp
	ld	hl, #-14
	add	hl, sp
	ld	sp, hl
	ld	-2 (ix), a
;engine/src/msx/road.c:99: uint8_t span = (rows > 1) ? (rows - 1) : 1;
	ld	a, #0x01
	sub	a, -2 (ix)
	jr	nc, 00107$
	ld	e, -2 (ix)
	dec	e
	jr	00108$
00107$:
	ld	de, #0x0001
00108$:
	ld	-14 (ix), e
;engine/src/msx/road.c:100: for (r = 0; r < rows; r++) {
	ld	-1 (ix), #0x00
00103$:
	ld	a, -1 (ix)
	sub	a, -2 (ix)
	jp	nc, 00105$
;engine/src/msx/road.c:101: hw[r] = cfg.far_hw +
	ld	a, #<(_hw)
	add	a, -1 (ix)
	ld	-13 (ix), a
	ld	a, #>(_hw)
	adc	a, #0x00
	ld	-12 (ix), a
	ld	a, (#_cfg + 2)
	ld	-11 (ix), a
;engine/src/msx/road.c:102: (uint8_t)((uint16_t)(cfg.near_hw - cfg.far_hw) * (span - r) / span);
	ld	a, (#_cfg + 1)
	ld	-8 (ix), a
	ld	-7 (ix), #0x00
	ld	a, -11 (ix)
	ld	-6 (ix), a
	ld	-5 (ix), #0x00
	ld	a, -8 (ix)
	sub	a, -6 (ix)
	ld	-4 (ix), a
	sbc	a, a
	ld	-3 (ix), a
	ld	a, -4 (ix)
	ld	-10 (ix), a
	ld	a, -3 (ix)
	ld	-9 (ix), a
	ld	a, -14 (ix)
	ld	-8 (ix), a
	ld	-7 (ix), #0x00
	ld	a, -1 (ix)
	ld	-6 (ix), a
	ld	-5 (ix), #0x00
	ld	a, -8 (ix)
	sub	a, -6 (ix)
	ld	-4 (ix), a
	sbc	a, a
	ld	-3 (ix), a
	ld	a, -10 (ix)
	ld	-6 (ix), a
	ld	a, -9 (ix)
	ld	-5 (ix), a
	ld	e, -4 (ix)
	ld	d, -3 (ix)
	ld	l, -6 (ix)
	ld	h, -5 (ix)
	call	__mulint
	ld	-6 (ix), e
	ld	-5 (ix), d
	ld	a, -14 (ix)
	ld	-4 (ix), a
	ld	-3 (ix), #0x00
	ld	e, -4 (ix)
	ld	d, #0x00
	ld	l, -6 (ix)
	ld	h, -5 (ix)
	call	__divuint
	ld	-4 (ix), e
	ld	-3 (ix), d
	ld	a, -4 (ix)
	ld	-3 (ix), a
	ld	a, -11 (ix)
	add	a, -3 (ix)
	ld	-3 (ix), a
	ld	l, -13 (ix)
	ld	h, -12 (ix)
	ld	a, -3 (ix)
	ld	(hl), a
;engine/src/msx/road.c:103: zstep[r] = 1 + (r >> 1);          /* z crece con la distancia */
	ld	a, #<(_zstep)
	add	a, -1 (ix)
	ld	-5 (ix), a
	ld	a, #>(_zstep)
	adc	a, #0x00
	ld	-4 (ix), a
	ld	a, -1 (ix)
	srl	a
	ld	-3 (ix), a
	inc	-3 (ix)
	ld	l, -5 (ix)
	ld	h, -4 (ix)
	ld	a, -3 (ix)
	ld	(hl), a
;engine/src/msx/road.c:100: for (r = 0; r < rows; r++) {
	inc	-1 (ix)
	jp	00103$
00105$:
;engine/src/msx/road.c:105: }
	ld	sp, ix
	pop	ix
	ret
;engine/src/msx/road.c:107: void road_render(uint16_t pos, int8_t steer)
;	---------------------------------
; Function road_render
; ---------------------------------
_road_render::
	push	ix
	ld	ix,	#0
	add	ix, sp
	ld	iy, #-51
	add	iy, sp
	ld	sp, iy
	ld	-6 (ix), l
	ld	-5 (ix), h
;engine/src/msx/road.c:109: int16_t dx = 0, xoff = 0;
	xor	a, a
	ld	-19 (ix), a
	ld	-18 (ix), a
	xor	a, a
	ld	-4 (ix), a
	ld	-3 (ix), a
;engine/src/msx/road.c:110: uint16_t zacc = 0;
	xor	a, a
	ld	-17 (ix), a
	ld	-16 (ix), a
;engine/src/msx/road.c:117: nearhill = track[segAt[pos % total]].hill;
	ld	de, (_total)
	ld	l, -6 (ix)
	ld	h, -5 (ix)
	call	__moduint
	ld	hl, #_segAt
	add	hl, de
	ld	c, (hl)
	ld	b, #0x00
	ld	l, c
	ld	h, b
	add	hl, hl
	add	hl, bc
	ex	de, hl
	ld	hl, (_track)
	add	hl, de
	inc	hl
	inc	hl
	ld	a, (hl)
;engine/src/msx/road.c:119: int16_t tgt = (int16_t)nearhill * cfg.hill_gain;
	ld	c, a
	rlca
	sbc	a, a
	ld	b, a
	ld	hl, #_cfg + 4
	ld	e, (hl)
	ld	d, #0x00
	ld	l, c
	ld	h, b
;engine/src/msx/road.c:120: hill_view += (tgt - hill_view) >> HILL_EASE;
	call	__mulint
	ld	hl, #_hill_view
	ld	a, e
	sub	a, (hl)
	inc	hl
	ld	c, a
	ld	a, d
	sbc	a, (hl)
	ld	b, a
	sra	b
	rr	c
	sra	b
	rr	c
	sra	b
	rr	c
	ld	hl, #_hill_view
	ld	a, (hl)
	add	a, c
	ld	(hl), a
	inc	hl
	ld	a, (hl)
	adc	a, b
	ld	(hl), a
;engine/src/msx/road.c:122: bob = hill_view >> HILL_SH;               /* a tiles */
	ld	bc, (_hill_view)
	sra	b
	rr	c
	sra	b
	rr	c
;engine/src/msx/road.c:123: if (bob >  MAX_BOB) bob =  MAX_BOB;
	ld	e, c
	ld	d, b
	ld	a, #0x05
	cp	a, e
	ld	a, #0x00
	sbc	a, d
	jp	po, 00306$
	xor	a, #0x80
00306$:
	jp	p, 00102$
	ld	bc, #0x0005
00102$:
;engine/src/msx/road.c:124: if (bob < -MAX_BOB) bob = -MAX_BOB;
	ld	a, c
	sub	a, #0xfb
	ld	a, b
	rla
	ccf
	rra
	sbc	a, #0x7f
	jr	nc, 00104$
	ld	bc, #0xfffb
00104$:
;engine/src/msx/road.c:126: horizon = (uint8_t)((int16_t)cfg.horizon - bob);
	ld	a, (#_cfg + 0)
	sub	a, c
;engine/src/msx/road.c:127: rows = 24 - horizon;
	ld	c, a
	ld	a, #0x18
	sub	a, c
	ld	-15 (ix), a
;engine/src/msx/road.c:128: if (rows > MAXROWS) rows = MAXROWS;
	ld	a, #0x16
	sub	a, -15 (ix)
	jr	nc, 00106$
	ld	-15 (ix), #0x16
00106$:
;engine/src/msx/road.c:129: if (rows < 2) rows = 2;
	ld	a, -15 (ix)
	sub	a, #0x02
	jr	nc, 00108$
	ld	-15 (ix), #0x02
00108$:
;engine/src/msx/road.c:130: horizon = 24 - rows;
	ld	c, -15 (ix)
	ld	a, #0x18
	sub	a, c
	ld	c, a
;engine/src/msx/road.c:132: compute_tables(rows);
	push	bc
	ld	a, -15 (ix)
	call	_compute_tables
	pop	bc
;engine/src/msx/road.c:135: for (r = 0; r < horizon; r++)
	ld	de, #_skyrow+0
	ld	l, #0x00
00128$:
	ld	a, l
	sub	a, c
	jr	nc, 00109$
;engine/src/msx/road.c:136: vdp_set_tiles(0, r, skyrow, 32);
	push	hl
	push	bc
	push	de
	ld	a, #0x20
	push	af
	inc	sp
	ld	de, #_skyrow
	push	de
	xor	a, a
	call	_vdp_set_tiles
	pop	de
	pop	bc
	pop	hl
;engine/src/msx/road.c:135: for (r = 0; r < horizon; r++)
	inc	l
	jr	00128$
00109$:
;engine/src/msx/road.c:139: for (r = 0; r < rows; r++) {
	ld	-2 (ix), #0x00
00133$:
	ld	a, -2 (ix)
	sub	a, -15 (ix)
	jp	nc, 00135$
;engine/src/msx/road.c:140: uint16_t worldz = pos + zacc;
	ld	a, -6 (ix)
	add	a, -17 (ix)
	ld	c, a
	ld	a, -5 (ix)
	adc	a, -16 (ix)
	ld	b, a
;engine/src/msx/road.c:141: uint8_t  band = (uint8_t)((worldz >> cfg.stripe) & 1);
	ld	a, (#_cfg + 5)
	ld	e, c
	ld	d, b
	inc	a
	jr	00308$
00307$:
	srl	d
	rr	e
00308$:
	dec	a
	jr	nz, 00307$
	ld	a, e
	and	a, #0x01
	ld	-14 (ix), a
;engine/src/msx/road.c:142: int8_t   curve = track[segAt[worldz % total]].curve;
	ld	de, (_total)
	ld	l, c
	ld	h, b
	call	__moduint
	ld	-10 (ix), e
	ld	-9 (ix), d
	ld	de, #_segAt
	ld	l, -10 (ix)
	ld	h, -9 (ix)
	add	hl, de
	ld	-8 (ix), l
	ld	-7 (ix), h
	ld	a, (hl)
	ld	-1 (ix), a
	ld	c, a
	ld	b, #0x00
	ld	l, c
	ld	h, b
	add	hl, hl
	add	hl, bc
	ld	-10 (ix), l
	ld	-9 (ix), h
	ld	a, (_track+0)
	add	a, -10 (ix)
	ld	-8 (ix), a
	ld	a, (_track+1)
	adc	a, -9 (ix)
	ld	-7 (ix), a
	ld	l, -8 (ix)
	ld	h, -7 (ix)
	inc	hl
	ld	a, (hl)
	ld	-1 (ix), a
;engine/src/msx/road.c:144: uint8_t  half = hw[r];
	ld	a, #<(_hw)
	add	a, -2 (ix)
	ld	-8 (ix), a
	ld	a, #>(_hw)
	adc	a, #0x00
	ld	-7 (ix), a
	ld	l, -8 (ix)
	ld	h, -7 (ix)
	ld	a, (hl)
;engine/src/msx/road.c:145: uint8_t  lane2 = (uint8_t)((half << 1) / 3);
	ld	-13 (ix), a
	ld	-8 (ix), a
	ld	-7 (ix), #0x00
	sla	-8 (ix)
	rl	-7 (ix)
	ld	de, #0x0003
	ld	l, -8 (ix)
	ld	h, -7 (ix)
	call	__divsint
	ld	-8 (ix), e
	ld	-7 (ix), d
	ld	a, -8 (ix)
	ld	-12 (ix), a
;engine/src/msx/road.c:146: uint8_t  grass  = band ? RT_GRASS1  : RT_GRASS2;
	ld	a, -14 (ix)
	or	a, a
	ld	a, #0x08
	jr	nz, 00138$
	ld	a, #0x10
00138$:
	ld	-11 (ix), a
;engine/src/msx/road.c:147: uint8_t  rumble = band ? RT_RUMBLE2 : RT_RUMBLE1;
	ld	a, -14 (ix)
	or	a, a
	ld	a, #0x28
	jr	nz, 00140$
	ld	a, #0x20
00140$:
	ld	-10 (ix), a
;engine/src/msx/road.c:149: dx += curve;
	ld	a, -1 (ix)
	ld	c, a
	rlca
	sbc	a, a
	ld	b, a
	ld	l, -19 (ix)
	ld	h, -18 (ix)
	add	hl, bc
;engine/src/msx/road.c:150: xoff += dx;
	ld	-19 (ix), l
	ld	-18 (ix), h
	ex	de, hl
	ld	l, -4 (ix)
	ld	h, -3 (ix)
	add	hl, de
;engine/src/msx/road.c:151: cx = CENTER + (int16_t)(((int32_t)xoff * cfg.curve_gain) >> CURVE_SH) - steer;
	ld	-4 (ix), l
	ld	-3 (ix), h
	ld	e, l
	ld	a, h
	ld	d, a
	rlca
	sbc	a, a
	ld	c, a
	ld	b, a
	ld	hl, #_cfg + 3
	ld	l, (hl)
	ld	h, #0x00
	ld	iy, #0x0000
	push	iy
	push	hl
	ld	l, c
	ld	h, b
	call	__mullong
	pop	af
	pop	af
	ld	b, #0x0b
00310$:
	sra	h
	rr	l
	rr	d
	rr	e
	djnz	00310$
	ld	hl, #0x0010
	add	hl, de
	ld	a, 4 (ix)
	ld	c, a
	rlca
	sbc	a, a
	ld	b, a
	cp	a, a
	sbc	hl, bc
	ld	c, l
	ld	b, h
;engine/src/msx/road.c:153: for (col = 0; col < 32; col++) {
	ld	-1 (ix), #0x00
00130$:
;engine/src/msx/road.c:154: int16_t d = (int16_t)col - cx;
	ld	a, -1 (ix)
	sub	a, c
	ld	-9 (ix), a
	sbc	a, a
	sub	a, b
;engine/src/msx/road.c:155: uint8_t ad = (d < 0) ? (uint8_t)(-d) : (uint8_t)d;
	ld	-8 (ix), a
	ld	d, a
	bit	7, d
	jr	z, 00141$
	ld	a, -9 (ix)
	neg
	jr	00142$
00141$:
	ld	a, -9 (ix)
00142$:
	ld	-7 (ix), a
;engine/src/msx/road.c:157: if (ad > half) {
	ld	a, -13 (ix)
	sub	a, -7 (ix)
	jr	nc, 00123$
;engine/src/msx/road.c:158: t = grass;
	ld	e, -11 (ix)
	jr	00124$
00123$:
;engine/src/msx/road.c:159: } else if (ad == half) {
	ld	a, -13 (ix)
	sub	a, -7 (ix)
	jr	nz, 00120$
;engine/src/msx/road.c:160: t = rumble;
	ld	e, -10 (ix)
	jr	00124$
00120$:
;engine/src/msx/road.c:162: t = RT_ROAD;
	ld	e, #0x18
;engine/src/msx/road.c:163: if (band) {                       /* líneas discontinuas */
	ld	a, -14 (ix)
	or	a, a
	jr	z, 00124$
;engine/src/msx/road.c:164: if (cfg.lanes >= 1 && d == 0)
	ld	hl, #_cfg + 6
	ld	d, (hl)
	ld	a, d
	sub	a, #0x01
	jr	c, 00114$
	ld	a, -8 (ix)
	or	a, -9 (ix)
	jr	nz, 00114$
;engine/src/msx/road.c:165: t = RT_LINE;
	ld	e, #0x30
	jr	00124$
00114$:
;engine/src/msx/road.c:166: else if (cfg.lanes >= 2 && ad == lane2)
	ld	a, d
	sub	a, #0x02
	jr	c, 00124$
	ld	a, -12 (ix)
	sub	a, -7 (ix)
	jr	nz, 00124$
;engine/src/msx/road.c:167: t = RT_LINE;
	ld	e, #0x30
00124$:
;engine/src/msx/road.c:170: rowbuf[col] = t;
	push	de
	ld	e, -1 (ix)
	ld	d, #0x00
	ld	hl, #2
	add	hl, sp
	add	hl, de
	pop	de
	ld	(hl), e
;engine/src/msx/road.c:153: for (col = 0; col < 32; col++) {
	inc	-1 (ix)
	ld	a, -1 (ix)
	sub	a, #0x20
	jr	c, 00130$
;engine/src/msx/road.c:172: vdp_set_tiles(0, (uint8_t)(23 - r), rowbuf, 32);
	ld	hl, #0
	add	hl, sp
	ld	c, -2 (ix)
	ld	a, #0x17
	sub	a, c
	ld	d, #0x20
	push	de
	inc	sp
	push	hl
	ld	l, a
	xor	a, a
	call	_vdp_set_tiles
;engine/src/msx/road.c:174: zacc += zstep[r];
	ld	a, #<(_zstep)
	add	a, -2 (ix)
	ld	l, a
	ld	a, #>(_zstep)
	adc	a, #0x00
	ld	h, a
	ld	c, (hl)
	ld	b, #0x00
	ld	l, -17 (ix)
	ld	h, -16 (ix)
	add	hl, bc
	ld	-17 (ix), l
	ld	-16 (ix), h
;engine/src/msx/road.c:139: for (r = 0; r < rows; r++) {
	inc	-2 (ix)
	jp	00133$
00135$:
;engine/src/msx/road.c:176: }
	ld	sp, ix
	pop	ix
	pop	hl
	inc	sp
	jp	(hl)
	.area _CODE
	.area _INITIALIZER
	.area _CABS (ABS)
