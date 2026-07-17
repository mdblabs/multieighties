;--------------------------------------------------------
; File Created by SDCC : free open source ISO C Compiler
; Version 4.6.0 #16555 (Mac OS X ppc)
;--------------------------------------------------------
	.module engine_msx
	
	.optsdcc -mz80 sdcccall(1)
;--------------------------------------------------------
; Public variables in this module
;--------------------------------------------------------
	.globl _eng_init
	.globl _eng_cls
	.globl _eng_puts
;--------------------------------------------------------
; special function registers
;--------------------------------------------------------
;--------------------------------------------------------
; ram data
;--------------------------------------------------------
	.area _DATA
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
;engine/src/msx/engine_msx.c:19: void eng_init(void)
;	---------------------------------
; Function eng_init
; ---------------------------------
_eng_init::
;engine/src/msx/engine_msx.c:23: __endasm;
	call 0x006C
;engine/src/msx/engine_msx.c:24: }
	ret
;engine/src/msx/engine_msx.c:26: void eng_cls(void)
;	---------------------------------
; Function eng_cls
; ---------------------------------
_eng_cls::
;engine/src/msx/engine_msx.c:31: __endasm;
	call 0x006C
;engine/src/msx/engine_msx.c:32: }
	ret
;engine/src/msx/engine_msx.c:40: void eng_puts(const char *s) ENG_FASTCALL
;	---------------------------------
; Function eng_puts
; ---------------------------------
_eng_puts::
;engine/src/msx/engine_msx.c:53: __endasm;
00001$:
	ld a, (hl) ; a = *s
	or a ; ¿fin de cadena (0)?
	ret z ; si, volvemos
	push hl
	call 0x00A2 ; imprime el caracter en A
	pop hl
	inc hl ; ++s
	jr 00001$
;engine/src/msx/engine_msx.c:54: }
	ret
	.area _CODE
	.area _INITIALIZER
	.area _CABS (ABS)
