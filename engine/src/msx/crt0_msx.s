;; crt0_msx.s — arranque para cartucho ROM de MSX (Z80 / SDCC)
;;
;; Un cartucho MSX se mapea en la pagina 1 (0x4000-0x7FFF). La BIOS
;; escanea los slots al arrancar; si encuentra la firma "AB" al inicio
;; del cartucho, llama a la rutina INIT indicada en la cabecera.
;;
;; Layout de la cabecera del cartucho (16 bytes en 0x4000):
;;   +0  .db "AB"      firma de cartucho ROM
;;   +2  .dw INIT      direccion a la que salta la BIOS
;;   +4  .dw STATEMENT (0 = no usado)
;;   +6  .dw DEVICE    (0 = no usado)
;;   +8  .dw TEXT      (0 = no usado, puntero a programa BASIC)
;;   +10 6 bytes reservados (0)
;;
;; Solo la cabecera (16 bytes) es de direccion fija. La rutina 'init' vive en
;; el area _CODE (reubicable), asi puede crecer sin colisionar con el codigo C;
;; la BIOS la localiza por el puntero INIT de la cabecera. _CODE empieza en
;; 0x4010 (justo tras la cabecera) y crt0 se enlaza primero, de modo que 'init'
;; queda al principio.

	.module crt0
	.globl	_game_main
	.globl	s__DATA		; inicio de los globales sin inicializar (enlazador)
	.globl	l__DATA		; longitud de dicho segmento (enlazador)

;; --- Cabecera del cartucho, direccion absoluta 0x4000 (16 bytes) ---
	.area	_HEADER (ABS)
	.org	0x4000

	.db	0x41, 0x42		; "AB"
	.dw	init			; INIT
	.dw	0x0000			; STATEMENT
	.dw	0x0000			; DEVICE
	.dw	0x0000			; TEXT
	.dw	0x0000			; reservado
	.dw	0x0000			; reservado
	.dw	0x0000			; reservado

;; --- Arranque, en _CODE (reubicable) ---
	.area	_CODE
init:
	;; La BIOS ya ha configurado RAM y su area de trabajo antes de
	;; llamarnos. Fijamos nuestra propia pila justo debajo del area
	;; de sistema de la BIOS.
	ld	sp, #0xF380

	;; Pone a cero los globales sin inicializar. En SDCC-z80 estos van al
	;; area _DATA (no a _BSS) y no se inicializan solos, asi que los borramos
	;; aqui para cumplir la semantica de C. Contempla longitud 0 y 1 para no
	;; desbordar con LDIR.
	ld	bc, #l__DATA
	ld	a, b
	or	a, c
	jr	z, 2$			; nada que borrar
	ld	hl, #s__DATA
	ld	(hl), #0x00
	dec	bc
	ld	a, b
	or	a, c
	jr	z, 2$			; solo habia 1 byte
	ld	de, #s__DATA + 1
	ldir
2$:

	;; Inicializacion de variables globales generada por SDCC.
	call	gsinit

	;; Al juego.
	call	_game_main

	;; Si game_main retorna, colgamos la maquina en un bucle seguro.
1$:
	halt
	jr	1$

;; --- Areas de codigo/datos en el orden que espera el enlazador SDCC ---
	.area	_INITIALIZER
	.area	_HOME
	.area	_GSINIT
	.area	_GSFINAL

	.area	_DATA
	.area	_INITIALIZED
	.area	_BSEG
	.area	_BSS
	.area	_HEAP

;; gsinit: copia/inicializa los globales. El cuerpo real lo generan las
;; unidades C en las areas _GSINIT/_GSFINAL; aqui solo damos el marco.
	.area	_GSINIT
gsinit:
	.area	_GSFINAL
	ret
