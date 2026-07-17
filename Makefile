# ============================================================================
# MULTIEIGHTIES — motor de videojuegos retro multi-target (MSX / NES)
# ============================================================================
#
#   make                     compila 'hello' para MSX (por defecto)
#   make GAME=hello           idem
#   make PLATFORM=msx         idem
#   make run                  compila y lo lanza en el emulador
#   make clean                borra build/
#
# La idea del proyecto: escribir el juego una sola vez (games/<GAME>/main.c
# usando engine/include/engine.h) y generar imagenes para distintas maquinas
# cambiando solo PLATFORM. De momento la plataforma implementada es 'msx'.
# ----------------------------------------------------------------------------

GAME      ?= hello
PLATFORM  ?= msx

ENGINE    := engine
GAMEDIR   := games/$(GAME)
BUILD     := build/$(PLATFORM)/$(GAME)

# --- Herramientas SDCC -------------------------------------------------------
SDCC      := sdcc
SDASZ80   := sdasz80
MAKEBIN   := makebin

# --- Emulador (configurable) -------------------------------------------------
# Se puede sobreescribir en la linea de comandos, p.ej.:
#   make run OPENMSX=/ruta/openmsx MSX_MACHINE=C-BIOS_MSX2+
OPENMSX      ?= /Applications/openMSX.app/Contents/MacOS/openmsx
MSX_MACHINE  ?= C-BIOS_MSX1
OPENMSX_ARGS ?=

.PHONY: all clean run
all: $(PLATFORM)

# Compila y lanza en el emulador de la plataforma actual.
run: run-$(PLATFORM)

# ============================================================================
# MSX  ->  cartucho ROM de 16 KB (mapeado en 0x4000)
# ============================================================================
#
# Layout de memoria del cartucho:
#   _CODE  en ROM a partir de 0x4010 (justo tras la cabecera "AB" de 16 bytes;
#          la rutina init de crt0 se enlaza primera y arranca ahi).
#   _DATA  en RAM a partir de 0xC000 (RAM libre por debajo del area de la BIOS).
#
MSX_CODE_LOC := 0x4010
MSX_DATA_LOC := 0xC000

# Flags de compilacion (por unidad) y de enlazado (una vez).
# EXTRA_CFLAGS permite pasar defines al juego, p.ej.:  make GAME=gfxdemo EXTRA_CFLAGS=-DDEMO_MODE=2
EXTRA_CFLAGS ?=
MSX_CFLAGS  := -mz80 -I$(ENGINE)/include $(EXTRA_CFLAGS)
MSX_LDFLAGS := -mz80 --no-std-crt0 \
               --code-loc $(MSX_CODE_LOC) --data-loc $(MSX_DATA_LOC)

MSX_CRT0_SRC := $(ENGINE)/src/msx/crt0_msx.s

MSX_CRT0_REL := $(BUILD)/crt0_msx.rel
MSX_RELS     := $(BUILD)/engine_msx.rel $(BUILD)/vdp.rel $(BUILD)/psg.rel $(BUILD)/music.rel $(BUILD)/input.rel $(BUILD)/tilemap.rel $(BUILD)/tileset.rel $(BUILD)/scene.rel $(BUILD)/road.rel $(BUILD)/main.rel
MSX_IHX      := $(BUILD)/$(GAME).ihx
MSX_FULLBIN  := $(BUILD)/$(GAME).full.bin
MSX_ROM      := $(BUILD)/$(GAME).rom

.PHONY: msx
msx: $(MSX_ROM)
	@echo ""
	@echo "  OK  ->  $(MSX_ROM)  ($$(wc -c < $(MSX_ROM)) bytes)"
	@echo "  Ejecutar: openMSX/blueMSX/WebMSX cargando este .rom como cartucho."

# 1) Ensambla el crt0 (cabecera del cartucho + arranque).
$(MSX_CRT0_REL): $(MSX_CRT0_SRC) | $(BUILD)
	$(SDASZ80) -o $@ $<

# 2) Compila cada unidad C a un .rel (objeto reubicable).
$(BUILD)/engine_msx.rel: $(ENGINE)/src/msx/engine_msx.c | $(BUILD)
	$(SDCC) -c $(MSX_CFLAGS) $< -o $@

$(BUILD)/vdp.rel: $(ENGINE)/src/msx/vdp.c | $(BUILD)
	$(SDCC) -c $(MSX_CFLAGS) $< -o $@

$(BUILD)/psg.rel: $(ENGINE)/src/msx/psg.c | $(BUILD)
	$(SDCC) -c $(MSX_CFLAGS) $< -o $@

$(BUILD)/music.rel: $(ENGINE)/src/msx/music.c | $(BUILD)
	$(SDCC) -c $(MSX_CFLAGS) $< -o $@

$(BUILD)/input.rel: $(ENGINE)/src/msx/input.c | $(BUILD)
	$(SDCC) -c $(MSX_CFLAGS) $< -o $@

$(BUILD)/tilemap.rel: $(ENGINE)/src/msx/tilemap.c | $(BUILD)
	$(SDCC) -c $(MSX_CFLAGS) $< -o $@

$(BUILD)/tileset.rel: $(ENGINE)/src/msx/tileset.c | $(BUILD)
	$(SDCC) -c $(MSX_CFLAGS) $< -o $@

$(BUILD)/scene.rel: $(ENGINE)/src/msx/scene.c | $(BUILD)
	$(SDCC) -c $(MSX_CFLAGS) $< -o $@

$(BUILD)/road.rel: $(ENGINE)/src/msx/road.c | $(BUILD)
	$(SDCC) -c $(MSX_CFLAGS) $< -o $@

$(BUILD)/main.rel: $(GAMEDIR)/main.c | $(BUILD)
	$(SDCC) -c $(MSX_CFLAGS) $< -o $@

# 3) Enlaza crt0 + objetos -> Intel HEX (.ihx).
$(MSX_IHX): $(MSX_CRT0_REL) $(MSX_RELS) | $(BUILD)
	$(SDCC) $(MSX_LDFLAGS) $(MSX_CRT0_REL) $(MSX_RELS) -o $@

# 4) .ihx -> binario completo de 32 KB (0x0000-0x7FFF).
$(MSX_FULLBIN): $(MSX_IHX)
	$(MAKEBIN) -s 32768 $< $@

# 5) Extrae los 16 KB de la pagina 1 (0x4000-0x7FFF) = el cartucho real.
$(MSX_ROM): $(MSX_FULLBIN)
	dd if=$< of=$@ bs=16384 skip=1 count=1 2>/dev/null

# Lanza el cartucho en openMSX (maquina configurable via MSX_MACHINE).
.PHONY: run-msx
run-msx: $(MSX_ROM)
	"$(OPENMSX)" -machine $(MSX_MACHINE) -cart $(MSX_ROM) $(OPENMSX_ARGS)

$(BUILD):
	mkdir -p $(BUILD)

clean:
	rm -rf build

# ============================================================================
# Herramientas web (editor de sprites, etc.) — se sirven en local
# ============================================================================
# Puramente web y sin dependencias: puedes abrir tools/index.html directamente
# en el navegador, o levantar un servidor local con este target.
TOOLS_PORT ?= 8080
.PHONY: tools
tools:
	@echo "  Herramientas en  http://localhost:$(TOOLS_PORT)/"
	@echo "  (Ctrl-C para parar)"
	@cd tools && python3 -m http.server $(TOOLS_PORT)
