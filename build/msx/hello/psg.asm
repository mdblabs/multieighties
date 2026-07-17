;--------------------------------------------------------
; File Created by SDCC : free open source ISO C Compiler
; Version 4.6.0 #16555 (Mac OS X ppc)
;--------------------------------------------------------
	.module psg
	
	.optsdcc -mz80 sdcccall(1)
;--------------------------------------------------------
; Public variables in this module
;--------------------------------------------------------
	.globl _psg_write
	.globl _psg_read
	.globl _psg_silence
	.globl _psg_tone
	.globl _psg_note
	.globl _psg_volume
	.globl _psg_tone_enable
	.globl _psg_noise_enable
	.globl _psg_noise
	.globl _psg_envelope
;--------------------------------------------------------
; special function registers
;--------------------------------------------------------
_PSG_ADDR	=	0x00a0
_PSG_WR	=	0x00a1
_PSG_RD	=	0x00a2
;--------------------------------------------------------
; ram data
;--------------------------------------------------------
	.area _DATA
;--------------------------------------------------------
; ram data
;--------------------------------------------------------
	.area _INITIALIZED
_s_mixer:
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
;engine/src/msx/psg.c:42: void psg_write(uint8_t reg, uint8_t val)
;	---------------------------------
; Function psg_write
; ---------------------------------
_psg_write::
	out	(_PSG_ADDR), a
	ld	a, l
	out	(_PSG_WR), a
;engine/src/msx/psg.c:45: PSG_WR = val;
;engine/src/msx/psg.c:46: }
	ret
_NOTE_PERIOD:
	.dw #0x0d5d
	.dw #0x0c9d
	.dw #0x0be7
	.dw #0x0b3c
	.dw #0x0a9b
	.dw #0x0a02
	.dw #0x0973
	.dw #0x08eb
	.dw #0x086b
	.dw #0x07f2
	.dw #0x0780
	.dw #0x0714
;engine/src/msx/psg.c:48: uint8_t psg_read(uint8_t reg)
;	---------------------------------
; Function psg_read
; ---------------------------------
_psg_read::
	out	(_PSG_ADDR), a
;engine/src/msx/psg.c:51: return PSG_RD;
	in	a, (_PSG_RD)
;engine/src/msx/psg.c:52: }
	ret
;engine/src/msx/psg.c:54: void psg_silence(void)
;	---------------------------------
; Function psg_silence
; ---------------------------------
_psg_silence::
;engine/src/msx/psg.c:56: psg_write(8, 0);            /* volumen A = 0 */
	ld	l, #0x00
	ld	a, #0x08
	call	_psg_write
;engine/src/msx/psg.c:57: psg_write(9, 0);            /* volumen B = 0 */
	ld	l, #0x00
	ld	a, #0x09
	call	_psg_write
;engine/src/msx/psg.c:58: psg_write(10, 0);           /* volumen C = 0 */
	ld	l, #0x00
	ld	a, #0x0a
	call	_psg_write
;engine/src/msx/psg.c:59: s_mixer = MIXER_IO | 0x3F;  /* todo off      */
	ld	hl, #_s_mixer
	ld	(hl), #0xbf
;engine/src/msx/psg.c:60: psg_write(7, s_mixer);
	ld	l, #0xbf
	ld	a, #0x07
;engine/src/msx/psg.c:61: }
	jp	_psg_write
;engine/src/msx/psg.c:63: void psg_tone(uint8_t channel, uint16_t period)
;	---------------------------------
; Function psg_tone
; ---------------------------------
_psg_tone::
;engine/src/msx/psg.c:65: uint8_t reg = channel << 1;               /* A=0, B=2, C=4 */
	add	a, a
	ld	c, a
;engine/src/msx/psg.c:66: psg_write(reg, (uint8_t)period);
	ld	l, e
	push	bc
	push	de
	ld	a, c
	call	_psg_write
	pop	de
	pop	bc
;engine/src/msx/psg.c:67: psg_write(reg + 1, (uint8_t)(period >> 8) & 0x0F);
	ld	a, d
	and	a, #0x0f
	ld	l, a
	ld	a, c
	inc	a
;engine/src/msx/psg.c:68: }
	jp	_psg_write
;engine/src/msx/psg.c:70: void psg_note(uint8_t channel, uint8_t semitone)
;	---------------------------------
; Function psg_note
; ---------------------------------
_psg_note::
	ld	c, a
;engine/src/msx/psg.c:72: uint16_t period = NOTE_PERIOD[semitone % 12] >> (semitone / 12);
	ld	b, l
	push	bc
	ld	l, #0x0c
	ld	a, b
	call	__moduchar
	pop	bc
	ld	d, #0x00
	ex	de, hl
	add	hl, hl
	ld	de, #_NOTE_PERIOD
	add	hl, de
	ld	e, (hl)
	inc	hl
	ld	d, (hl)
	push	bc
	push	de
	ld	l, #0x0c
	ld	a, b
	call	__divuchar
	ld	a, e
	pop	de
	pop	bc
	inc	a
	jr	00104$
00103$:
	srl	d
	rr	e
00104$:
	dec	a
	jr	nz, 00103$
;engine/src/msx/psg.c:73: psg_tone(channel, period);
	ld	a, c
;engine/src/msx/psg.c:74: }
	jp	_psg_tone
;engine/src/msx/psg.c:76: void psg_volume(uint8_t channel, uint8_t vol)
;	---------------------------------
; Function psg_volume
; ---------------------------------
_psg_volume::
	ld	c, a
	ld	a, l
;engine/src/msx/psg.c:78: psg_write(8 + channel, vol & 0x1F);
	and	a, #0x1f
	ld	l, a
	ld	a, c
	add	a, #0x08
;engine/src/msx/psg.c:79: }
	jp	_psg_write
;engine/src/msx/psg.c:81: void psg_tone_enable(uint8_t channel, uint8_t on)
;	---------------------------------
; Function psg_tone_enable
; ---------------------------------
_psg_tone_enable::
	ld	b, a
	ld	a, l
;engine/src/msx/psg.c:83: uint8_t bit = 1 << channel;               /* bits 0-2 */
	ld	c, #0x01
	inc	b
	jr	00115$
00114$:
	sla	c
00115$:
	djnz	00114$
;engine/src/msx/psg.c:84: if (on)
	or	a, a
	jr	z, 00102$
;engine/src/msx/psg.c:85: s_mixer &= ~bit;
	ld	a, c
	cpl
	ld	c, a
	ld	a, (_s_mixer+0)
	and	a, c
	ld	(_s_mixer+0), a
	jr	00103$
00102$:
;engine/src/msx/psg.c:87: s_mixer |= bit;
	ld	a, (_s_mixer+0)
	or	a, c
	ld	(_s_mixer+0), a
00103$:
;engine/src/msx/psg.c:88: psg_write(7, s_mixer);
	ld	a, (_s_mixer)
	ld	l, a
	ld	a, #0x07
;engine/src/msx/psg.c:89: }
	jp	_psg_write
;engine/src/msx/psg.c:91: void psg_noise_enable(uint8_t channel, uint8_t on)
;	---------------------------------
; Function psg_noise_enable
; ---------------------------------
_psg_noise_enable::
;engine/src/msx/psg.c:93: uint8_t bit = 1 << (channel + 3);         /* bits 3-5 */
	add	a, #0x03
	ld	b, a
	ld	c, #0x01
	inc	b
	jr	00115$
00114$:
	sla	c
00115$:
	djnz	00114$
;engine/src/msx/psg.c:94: if (on)
	ld	a, l
	or	a, a
	jr	z, 00102$
;engine/src/msx/psg.c:95: s_mixer &= ~bit;
	ld	a, c
	cpl
	ld	c, a
	ld	a, (_s_mixer+0)
	and	a, c
	ld	(_s_mixer+0), a
	jr	00103$
00102$:
;engine/src/msx/psg.c:97: s_mixer |= bit;
	ld	a, (_s_mixer+0)
	or	a, c
	ld	(_s_mixer+0), a
00103$:
;engine/src/msx/psg.c:98: psg_write(7, s_mixer);
	ld	a, (_s_mixer)
	ld	l, a
	ld	a, #0x07
;engine/src/msx/psg.c:99: }
	jp	_psg_write
;engine/src/msx/psg.c:101: void psg_noise(uint8_t period)
;	---------------------------------
; Function psg_noise
; ---------------------------------
_psg_noise::
;engine/src/msx/psg.c:103: psg_write(6, period & 0x1F);
	and	a, #0x1f
	ld	l, a
	ld	a, #0x06
;engine/src/msx/psg.c:104: }
	jp	_psg_write
;engine/src/msx/psg.c:106: void psg_envelope(uint16_t period, uint8_t shape)
;	---------------------------------
; Function psg_envelope
; ---------------------------------
_psg_envelope::
	ex	de, hl
;engine/src/msx/psg.c:108: psg_write(11, (uint8_t)period);
	ld	l, e
	push	de
	ld	a, #0x0b
	call	_psg_write
	pop	de
;engine/src/msx/psg.c:109: psg_write(12, (uint8_t)(period >> 8));
	ld	l, d
	ld	a, #0x0c
	call	_psg_write
;engine/src/msx/psg.c:110: psg_write(13, shape & 0x0F);
	ld	hl, #2
	add	hl, sp
	ld	a, (hl)
	and	a, #0x0f
	ld	l, a
	ld	a, #0x0d
	call	_psg_write
;engine/src/msx/psg.c:111: }
	pop	hl
	inc	sp
	jp	(hl)
	.area _CODE
	.area _INITIALIZER
__xinit__s_mixer:
	.db #0xbf	; 191
	.area _CABS (ABS)
