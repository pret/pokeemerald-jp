AS := tools/binutils/bin/arm-none-eabi-as
LD := tools/binutils/bin/arm-none-eabi-ld
OBJCOPY := tools/binutils/bin/arm-none-eabi-objcopy
NM := tools/binutils/bin/arm-none-eabi-nm
SHA1SUM := $(shell command -v sha1sum >/dev/null 2>&1 && printf 'sha1sum' || printf 'shasum -a 1') -c
TOOLS_DIR := tools
BIN2C := $(TOOLS_DIR)/bin2c/bin2c
GBAFIX := $(TOOLS_DIR)/gbafix/gbafix
GFX := $(TOOLS_DIR)/gbagfx/gbagfx
JSONPROC := $(TOOLS_DIR)/jsonproc/jsonproc
MAPJSON := $(TOOLS_DIR)/mapjson/mapjson
MID := $(TOOLS_DIR)/mid2agb/mid2agb
PREPROC := $(TOOLS_DIR)/preproc/preproc
RAMSCRGEN := $(TOOLS_DIR)/ramscrgen/ramscrgen
RSFONT := $(TOOLS_DIR)/rsfont/rsfont
SCANINC := $(TOOLS_DIR)/scaninc/scaninc
WAV2AGB := $(TOOLS_DIR)/wav2agb/wav2agb
CPP := cpp
AGBCC := tools/agbcc/bin/agbcc
AGBCC_ARM := tools/agbcc/bin/agbcc_arm
OLD_AGBCC := tools/agbcc/bin/old_agbcc
CC1 := $(AGBCC)
CPPFLAGS := -iquote include -Wno-trigraphs \
	-I tools/agbcc/include -I tools/agbcc \
	-nostdinc -undef -std=gnu89
SHELL := /bin/bash

# Compile with `make NONMATCHING=1` to use the readable C implementations
# instead of the byte-exact inline-asm versions (see include/config.h).
# Default (no NONMATCHING) keeps the ROM byte-identical to baserom_jp.gba.
ifdef NONMATCHING
CPPFLAGS += -DNONMATCHING
endif

ASFLAGS := -mcpu=arm7tdmi
CFLAGS := -mthumb-interwork -O2 -fhex-asm

# The per-file CFLAGS rules below would otherwise become the default goal;
# keep `make` (no target) building the ROM like the US pokeemerald Makefile.
.DEFAULT_GOAL := all

# Build host tools through the same dedicated makefile chain as pokeemerald.
AUTO_GEN_TARGETS :=
include make_tools.mk

.SUFFIXES:
.SECONDARY:
.DELETE_ON_ERROR:

RULES_NO_SCAN += libagbsyscall clean clean-generated generated
.PHONY: $(RULES_NO_SCAN)

NODEP ?= 0
SETUP_PREREQS ?= 1
ifneq (,$(MAKECMDGOALS))
  ifeq (,$(filter-out $(RULES_NO_SCAN),$(MAKECMDGOALS)))
    override NODEP := 1
    override SETUP_PREREQS := 0
  endif
endif

# Build the host tools and generate JSON sources before scaninc reads them.
# A restart after remaking .d files already has both sets of prerequisites.
ifeq ($(SETUP_PREREQS),1)
ifndef MAKE_RESTARTS
  $(shell $(MAKE) -f make_tools.mk >&2)
  ifneq ($(.SHELLSTATUS),0)
    $(error Errors occurred while building tools)
  endif
  $(shell $(MAKE) generated >&2)
  ifneq ($(.SHELLSTATUS),0)
    $(error Errors occurred while generating map-related sources)
  endif
endif
endif

# Build flavor.  Keep the current decompilation build under
# build/pokeemerald-jp/; alternate builds (e.g. BUILD_NAME=pokeemerald-jp-rev10)
# get their own subdirectory under build/, like pokefirered's BUILD_NAME.
BUILD_NAME ?= pokeemerald-jp
BUILD_DIR := build
OBJ_DIR := $(BUILD_DIR)/$(BUILD_NAME)
ASSETS_DIR_NAME := $(BUILD_DIR)/assets

# Commonly used directories
C_SUBDIR = src
ASM_SUBDIR = asm
DATA_SRC_SUBDIR = src/data
DATA_ASM_SUBDIR = data
MID_SUBDIR = sound/songs/midi

C_BUILDDIR = $(OBJ_DIR)/$(C_SUBDIR)
ASM_BUILDDIR = $(OBJ_DIR)/$(ASM_SUBDIR)
DATA_ASM_BUILDDIR = $(OBJ_DIR)/$(DATA_ASM_SUBDIR)
MID_BUILDDIR = $(OBJ_DIR)/$(MID_SUBDIR)

# Collect sources
C_SRCS_IN := $(wildcard $(C_SUBDIR)/*.c $(C_SUBDIR)/*/*.c $(C_SUBDIR)/*/*/*.c)
C_SRCS := $(foreach src,$(C_SRCS_IN),$(if $(findstring .inc.c,$(src)),,$(src)))
C_OBJS := $(patsubst $(C_SUBDIR)/%.c,$(C_BUILDDIR)/%.o,$(C_SRCS))

C_ASM_SRCS := $(wildcard $(C_SUBDIR)/*.s $(C_SUBDIR)/*/*.s $(C_SUBDIR)/*/*/*.s)
C_ASM_OBJS := $(patsubst $(C_SUBDIR)/%.s,$(C_BUILDDIR)/%.o,$(C_ASM_SRCS))

ASM_SRCS := $(wildcard $(ASM_SUBDIR)/*.s)
ASM_OBJS := $(patsubst $(ASM_SUBDIR)/%.s,$(ASM_BUILDDIR)/%.o,$(ASM_SRCS))

DATA_ASM_SRCS := $(wildcard $(DATA_ASM_SUBDIR)/*.s)
DATA_ASM_OBJS := $(patsubst $(DATA_ASM_SUBDIR)/%.s,$(DATA_ASM_BUILDDIR)/%.o,$(DATA_ASM_SRCS))

MID_SRCS := $(wildcard $(MID_SUBDIR)/*.mid)
MID_OBJS := $(patsubst $(MID_SUBDIR)/%.mid,$(MID_BUILDDIR)/%.o,$(MID_SRCS))

# The Japanese ROM ends before the English Bard songs.
PHONEME_OBJS := $(filter $(MID_BUILDDIR)/ph_%.o,$(MID_OBJS))
MID_OBJS := $(filter-out $(PHONEME_OBJS),$(MID_OBJS))

C_LIBC_OBJS := $(filter $(C_BUILDDIR)/libc/%,$(C_OBJS))
C_DEFAULT_CPP_OBJECTS := $(filter-out $(C_LIBC_OBJS),$(C_OBJS))

OBJS     := $(C_DEFAULT_CPP_OBJECTS) $(C_ASM_OBJS) $(ASM_OBJS) $(DATA_ASM_OBJS) $(MID_OBJS)
OBJS_REL := $(patsubst $(OBJ_DIR)/%,%,$(OBJS))

SUBDIRS  := $(sort $(dir $(OBJS)))
$(shell mkdir -p $(SUBDIRS))

C_DEPFILES := $(C_OBJS:.o=.d)
C_SDK_HEADERS := $(wildcard tools/agbcc/include/*.h tools/agbcc/include/*/*.h)

$(C_OBJS): Makefile
$(filter-out $(C_BUILDDIR)/librfu_intr.o,$(C_DEFAULT_CPP_OBJECTS)): $(AGBCC)
$(C_BUILDDIR)/librfu_intr.o: $(AGBCC_ARM)
$(C_LIBC_OBJS): $(OLD_AGBCC)
# Track the compiler's public headers as well as the project include graph.
$(C_DEFAULT_CPP_OBJECTS): $(C_SDK_HEADERS)

# Match the official flash library builds: agb_flash uses -O (not -O2).
$(C_BUILDDIR)/agb_flash.o: CFLAGS := -O -mthumb-interwork -fhex-asm
$(C_BUILDDIR)/agb_flash_1m.o: CFLAGS := -O -mthumb-interwork -fhex-asm
$(C_BUILDDIR)/agb_flash_mx.o: CFLAGS := -O -mthumb-interwork -fhex-asm

# The RTC library (SIIRTC_V001) is compiled without optimization, like the
# official agbcc build (matches the US pokeemerald build flags).
$(C_BUILDDIR)/siirtc.o: CFLAGS := -mthumb-interwork

# JP byte matching requires agbcc's debug flag for GenerateInitialRentalMons
# to retain the original 0x180-byte register allocation.
$(C_BUILDDIR)/battle_tent.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -g

$(C_BUILDDIR)/librfu_intr.o: CC1 := $(AGBCC_ARM)
$(C_BUILDDIR)/librfu_intr.o: CFLAGS := -O2 -mthumb-interwork -quiet

# JP uses the unoptimized AGBPrint library.
$(C_BUILDDIR)/libisagbprn.o: CFLAGS := -O0 -mthumb-interwork -fhex-asm

NAME := pokeemerald_jp
ROM := $(NAME).gba
ELF := $(NAME).elf
MAP := $(ROM:.gba=.map)
TITLE := POKEMON EMER
GAME_CODE := BPEJ
MAKER_CODE := 01
REVISION := 0

.PHONY: all compare

all: $(ROM)

compare: $(ROM)
	$(SHA1SUM) rom_jp.sha1

clean: clean-tools clean-generated
	@$(MAKE) clean -C libagbsyscall
	rm -rf build $(ROM) $(ELF) $(MAP)
	rm -f $(MID_SRCS:.mid=.s)
	rm -f $(JP_DIRECT_SOUND_ASSETS) $(PHONEME_SAMPLES)
	rm -f $(foreach dir,$(patsubst %/,%,$(GFX_DIRS)),$(dir)/*.4bpp $(dir)/*.gbapal)
	rm -f data/tilesets/secondary/sootopolis/anim/stormy_water/*.4bpp
	rm -f graphics/dodrio_berry_picking/*.lz $(UNUSEDGFXDIR)/redyellowgreen_frame.bin

# All build artifacts wait for the host-tool chain, so a fresh checkout can
# safely use `make -j` without racing the C/asset rules against tool builds.
$(OBJS) $(ELF) $(ROM): | tools
$(OBJS): $(AS)

$(ROM): $(ELF) $(OBJCOPY)
	$(OBJCOPY) --gap-fill 0xFF -O binary $< $@
	$(GBAFIX) $@ -p --silent

$(OBJ_DIR)/sym_bss.ld: sym_bss.txt $(RAMSCRGEN) | tools
	@mkdir -p $(dir $@)
	$(RAMSCRGEN) .bss $< JAPANESE > $@

$(OBJ_DIR)/sym_common.ld: sym_common.txt $(C_OBJS) $(wildcard common_syms/*.txt) $(RAMSCRGEN) | tools
	@mkdir -p $(dir $@)
	$(RAMSCRGEN) COMMON $< JAPANESE -c $(C_BUILDDIR),common_syms > $@

$(OBJ_DIR)/sym_ewram.ld: sym_ewram.txt $(RAMSCRGEN) | tools
	@mkdir -p $(dir $@)
	$(RAMSCRGEN) ewram_data $< JAPANESE > $@

# Either missing output must refresh both the script and its header dependencies.
.PRECIOUS: $(OBJ_DIR)/memory.ld $(OBJ_DIR)/memory.d
$(OBJ_DIR)/memory.ld $(OBJ_DIR)/memory.d &: memory.txt tools/cpp-toplevel-only.awk Makefile | generated
	@mkdir -p $(OBJ_DIR)
	@set -o pipefail; \
	base="$(OBJ_DIR)/memory"; temp="$$base.$$$$"; \
	trap 'rm -f "$$temp.ld" "$$temp.d"' EXIT; \
	$(CPP) $(CPPFLAGS) -C -MMD -MP -MQ "$$base.ld" -MQ "$$base.d" -MF "$$temp.d" -x c-header $< \
	    | awk -f tools/cpp-toplevel-only.awk > "$$temp.ld" && \
	mv -f "$$temp.ld" "$$base.ld" && mv -f "$$temp.d" "$$base.d"

ifneq ($(NODEP),1)
-include $(OBJ_DIR)/memory.d
endif

SYSCALL_LIB := libagbsyscall/libagbsyscall.a
# JP newlib uses the song header mus_end for _sbrk's end marker.
# Replace only the ARM monitor member in a build-local copy of libc.
$(OBJ_DIR)/libc.a: tools/agbcc/lib/libc.a $(C_LIBC_OBJS)
	cp $< $@
	$(AR) rcs $@ $(C_LIBC_OBJS)

LIBPATH := -L . -L ../../tools/agbcc/lib
LIB := $(LIBPATH) -lgcc -lc -L../../libagbsyscall -lagbsyscall

# Build optional BIOS substitutes separately so the SDK archive stays intact.
ifneq ($(filter NONMATCHING,$(shell $(CPP) $(CPPFLAGS) -dM include/config.h)),)
C_SYSCALLS := ArcTan2 BgAffineSet CpuFastSet CpuSet Div LZ77UnCompVram LZ77UnCompWram \
              MultiBoot ObjAffineSet RLUnCompVram RLUnCompWram RegisterRamReset SoftReset Sqrt VBlankIntrWait
C_SYSCALL_OBJS := $(addprefix $(OBJ_DIR)/libagbsyscall/,$(addsuffix .o,$(C_SYSCALLS)))
C_SYSCALL_LIB := $(OBJ_DIR)/libagbsyscall.a
LIB := ./libagbsyscall.a $(LIB)

$(C_SYSCALL_OBJS): CPPFLAGS += -DL_$(basename $(notdir $@))
$(C_SYSCALL_OBJS): libagbsyscall/libagbsyscall.c Makefile include/gba/types.h include/gba/multiboot.h include/gba/syscall.h $(AGBCC) $(AS) $(PREPROC) | tools
	$(compile_c)

$(C_SYSCALL_LIB): $(C_SYSCALL_OBJS)
	$(AR) rcs $@ $^
endif

libagbsyscall:
	@$(MAKE) -C libagbsyscall TOOLCHAIN=$(TOOLCHAIN) MODERN=$(MODERN)

# The submake can check its inputs without invalidating the ELF on a no-op build.
$(SYSCALL_LIB): libagbsyscall
	@test -s $@

LD_SCRIPT := ld_script.ld
LD_SCRIPT_DEPS := $(OBJ_DIR)/sym_bss.ld $(OBJ_DIR)/sym_common.ld $(OBJ_DIR)/sym_ewram.ld $(OBJ_DIR)/memory.ld

# JP agbcc builds the textbox pointer with mov/lsl instead of a literal pool.
# Resolve it from the graphics section and verify it against the final ELF.
GFX_BASE := $(shell awk '$$1 == "__gfx_load_address" { sub(/;/, "", $$3); print $$3 }' $(LD_SCRIPT))
textbox_symbol = $(NM) -P $(1) | awk '$$1 == "gBattleTextboxTiles" && $$2 == "R" {print "0x" $$3}'
TEXTBOX_ADDR = ($(GFX_BASE) + $(shell $(call textbox_symbol,$(C_BUILDDIR)/graphics.o)))
TEXTBOX_USERS := $(addprefix $(C_BUILDDIR)/,battle_bg.o egg_hatch.o trade.o)
$(TEXTBOX_USERS): $(C_BUILDDIR)/graphics.o $(LD_SCRIPT) $(NM)
$(TEXTBOX_USERS): private CPPFLAGS += -DBATTLE_TEXTBOX_TILES_ADDR='$(TEXTBOX_ADDR)'

# Elf from object files
LDFLAGS = -Map ../../$(MAP)
$(ELF): $(LD_SCRIPT) $(LD_SCRIPT_DEPS) $(OBJS) tools/agbcc/lib/libgcc.a $(OBJ_DIR)/libc.a $(SYSCALL_LIB) $(C_SYSCALL_LIB) $(GBAFIX) $(LD)
	cd $(OBJ_DIR) && ../../$(LD) $(LDFLAGS) -T ../../$< --print-memory-usage -o ../../$@ $(OBJS_REL) $(LIB)
	@test $$(( $(TEXTBOX_ADDR) )) -eq $$(( $$($(call textbox_symbol,$@)) )) || { echo "Unexpected gBattleTextboxTiles address"; exit 1; }
	$(GBAFIX) $@ -t"$(TITLE)" -c$(GAME_CODE) -m$(MAKER_CODE) -r$(REVISION) --silent

$(ASM_BUILDDIR)/%.o: $(ASM_SUBDIR)/%.s Makefile
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -o $@ $<

$(ASM_BUILDDIR)/%.d: $(ASM_SUBDIR)/%.s Makefile $(SCANINC) | tools
	@mkdir -p $(dir $@)
	$(SCANINC) -M $@ -g $(ASSETS_DIR_NAME) -I include -I "" $<

$(C_BUILDDIR)/%.o: $(C_SUBDIR)/%.s Makefile charmap.txt $(PREPROC)
	@mkdir -p $(dir $@)
	@set -o pipefail; $(PREPROC) $< charmap.txt | $(CPP) $(CPPFLAGS) - | $(PREPROC) -ie $< charmap.txt | $(AS) $(ASFLAGS) -o $@ -

$(C_BUILDDIR)/%.d: $(C_SUBDIR)/%.s Makefile $(SCANINC) | tools
	@mkdir -p $(dir $@)
	$(SCANINC) -M $@ -g $(ASSETS_DIR_NAME) -I include -I "" $<

ASM_DEPFILES := $(ASM_OBJS:.o=.d) $(C_ASM_OBJS:.o=.d)
ifneq ($(NODEP),1)
-include $(filter-out $(MAKEFILE_LIST),$(ASM_DEPFILES))
endif

# Ordinary data assembly follows the same preprocessing and dependency
# pipeline as pokeemerald. Source discovery supplies the object inventory.
DATA_DEPFILES := $(DATA_ASM_OBJS:.o=.d)

$(DATA_ASM_BUILDDIR)/%.o: $(DATA_ASM_SUBDIR)/%.s Makefile charmap.txt $(PREPROC)
	@mkdir -p $(dir $@)
	@set -o pipefail; $(PREPROC) $< charmap.txt | $(CPP) $(CPPFLAGS) - | $(PREPROC) -ie $< charmap.txt | $(AS) $(ASFLAGS) -o $@ -

$(DATA_ASM_BUILDDIR)/%.d: $(DATA_ASM_SUBDIR)/%.s Makefile $(SCANINC) | tools
	@mkdir -p $(dir $@)
	$(SCANINC) -M $@ -I include -I "" $<

ifneq ($(NODEP),1)
-include $(filter-out $(MAKEFILE_LIST),$(DATA_DEPFILES))
endif

include graphics_file_rules.mk
include map_data_rules.mk
include json_data_rules.mk
include audio_rules.mk

JP_DIRECT_SOUND_WAVS := $(wildcard sound/direct_sound_samples/*.wav sound/direct_sound_samples/cries/*.wav)
JP_DIRECT_SOUND_ASSETS := $(patsubst %.wav,%.bin,$(JP_DIRECT_SOUND_WAVS))

$(OBJ_DIR)/data/sound_data.o: sound/direct_sound_data.inc $(JP_DIRECT_SOUND_ASSETS) audio_rules.mk

JP_VOICEGROUP_INCLUDES := $(wildcard sound/voicegroups/*.inc sound/voicegroups/drumsets/*.inc sound/voicegroups/keysplits/*.inc)
JP_PROGRAMMABLE_WAVES := $(wildcard sound/programmable_wave_samples/*.pcm)

$(OBJ_DIR)/data/sound_data.o: asm/macros/m4a.inc asm/macros/music_voice.inc sound/voice_groups.inc sound/cry_tables.inc sound/keysplit_tables.inc sound/programmable_wave_data.inc sound/music_player_table.inc sound/song_table.inc $(JP_VOICEGROUP_INCLUDES) $(JP_PROGRAMMABLE_WAVES)

$(MID_SRCS:.mid=.s): audio_rules.mk $(MID) | tools
$(MID_OBJS) $(PHONEME_OBJS): sound/MPlayDef.s audio_rules.mk Makefile $(AS) | tools

# Build the English Bard bank separately in US song order.
PHONEME_SAMPLES := $(patsubst %.wav,%.bin,$(wildcard sound/direct_sound_samples/phonemes/*.wav))

$(JP_DIRECT_SOUND_ASSETS) $(PHONEME_SAMPLES): audio_rules.mk $(WAV2AGB) | tools

.PHONY: phonemes
phonemes: $(BUILD_DIR)/phonemes.o

$(BUILD_DIR)/phonemes.o: $(BUILD_DIR)/phoneme_data.o $(PHONEME_OBJS) $(LD)
	$(LD) -r -o $@ $< $$(awk '/^[[:space:]]*song ph_/ { sub(/,/, "", $$2); print "$(MID_BUILDDIR)/" $$2 ".o" }' sound/phonemes.s)

$(BUILD_DIR)/phoneme_data.o: sound/phonemes.s sound/voicegroups/bard.inc asm/macros/m4a.inc asm/macros/music_voice.inc $(PHONEME_SAMPLES) audio_rules.mk charmap.txt $(AS) $(PREPROC) | tools
	@mkdir -p $(dir $@)
	@set -o pipefail; $(PREPROC) $< charmap.txt | $(CPP) $(CPPFLAGS) - | $(PREPROC) -ie $< charmap.txt | $(AS) $(ASFLAGS) -o $@ -

# Allow a direct 'make generated' before any host executables exist.
$(AUTO_GEN_TARGETS): | tools

generated: $(AUTO_GEN_TARGETS)
	@:

clean-generated:
	@rm -f $(AUTO_GEN_TARGETS)
	@echo "rm -f <AUTO_GEN_TARGETS>"

# Limit cleanup to directories with generated composites or multi-input INCBINs.
# Other directories still contain original JP binary assets.
GFX_DIRS := $(CASTFORMGFXDIR) $(wildcard $(CASTFORMGFXDIR)/*/) \
            $(BTLANMSPRGFXDIR) $(UNUSEDGFXDIR) $(BATINTGFXDIR) $(BATTRANSGFXDIR) \
            $(TYPESGFXDIR) $(RAYQUAZAGFXDIR)/scene_3 $(ROULETTEGFXDIR) \
            $(SLOTMACHINEGFXDIR) $(PKNAVOPTIONSGFXDIR) $(WALLPAPERGFXDIR) \
            $(wildcard $(WALLPAPERGFXDIR)/*/) $(JPCONTESTGFXDIR) \
            $(TITLESCREENGFXDIR) graphics/dodrio_berry_picking

%.png: ;
%.pal: ;

%.1bpp:   %.png $(GFX) | tools ; $(GFX) $< $@
%.4bpp:   %.png $(GFX) | tools ; $(GFX) $< $@
%.8bpp:   %.png $(GFX) | tools ; $(GFX) $< $@
%.gbapal: %.pal $(GFX) | tools ; $(GFX) $< $@
%.gbapal: %.png $(GFX) | tools ; $(GFX) $< $@
%.lz:     %     $(GFX) | tools ; $(GFX) $< $@
%.rl:     %     $(GFX) | tools ; $(GFX) $< $@

define compile_c
@mkdir -p $(dir $@)
@set -o pipefail; $(CPP) $(CPPFLAGS) -P -x c $< | $(PREPROC) -i -g $(ASSETS_DIR_NAME) $< charmap.txt | $(CC1) $(CFLAGS) -o - - | cat - <(printf '.text\n\t.align\t2, 0\n') | $(AS) $(ASFLAGS) -o $@ -
endef

define scan_c
@mkdir -p $(dir $@)
$(SCANINC) -M $@ -g $(ASSETS_DIR_NAME) -I include -I tools/agbcc/include -I "" $<
endef

$(C_BUILDDIR)/%.o: $(C_SUBDIR)/%.c Makefile charmap.txt $(PREPROC)
	$(compile_c)

$(C_BUILDDIR)/%.d: $(C_SUBDIR)/%.c Makefile $(SCANINC) | tools
	$(scan_c)

# The bundled newlib has its own historical compiler and public headers.
$(C_BUILDDIR)/libc/%.o: CC1 := $(OLD_AGBCC)
$(C_BUILDDIR)/libc/%.o: CFLAGS := -O2 -fno-builtin
$(C_BUILDDIR)/libc/%.o $(C_BUILDDIR)/libc/%.d: CPPFLAGS := -I tools/agbcc-src/libc/include -I tools/agbcc-src/ginclude -nostdinc -undef -iquote include

$(C_BUILDDIR)/libc/%.d: $(C_SUBDIR)/libc/%.c Makefile | tools
	@mkdir -p $(dir $@)
	$(CPP) -M -MT $(patsubst %.d,%.o,$@) -MT $@ $(CPPFLAGS) -x c $< > $@

ifneq ($(NODEP),1)
-include $(filter-out $(MAKEFILE_LIST),$(C_DEPFILES))
endif
