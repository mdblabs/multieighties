;--------------------------------------------------------
; File Created by SDCC : free open source ISO C Compiler
; Version 4.6.0 #16555 (Mac OS X ppc)
;--------------------------------------------------------
	.module main
	
	.optsdcc -mz80 sdcccall(1)
;--------------------------------------------------------
; Public variables in this module
;--------------------------------------------------------
	.globl _eng_puts
	.globl _eng_init
	.globl _game_main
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
;games/hello/main.c:9: void game_main(void)
;	---------------------------------
; Function game_main
; ---------------------------------
_game_main::
;games/hello/main.c:11: eng_init();
	call	_eng_init
;games/hello/main.c:12: eng_puts("HELLO WORLD MULTIEIGHTIES!");
	ld	hl, #___str_0
;games/hello/main.c:13: }
	jp	_eng_puts
___str_0:
	.ascii "HELLO WORLD MULTIEIGHTIES!"
	.db 0x00
	.area _CODE
	.area _INITIALIZER
	.area _CABS (ABS)
