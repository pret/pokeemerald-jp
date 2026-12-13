AS := tools/binutils/bin/arm-none-eabi-as
LD := tools/binutils/bin/arm-none-eabi-ld
OBJCOPY := tools/binutils/bin/arm-none-eabi-objcopy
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

C_SUBDIR := src
DATA_SRC_SUBDIR = src/data

ASM_SUBDIR := asm
ASFILE := $(wildcard $(ASM_SUBDIR)/*.s)
AS_OBJS := $(patsubst $(ASM_SUBDIR)/%.s,$(OBJ_DIR)/asm/%.o,$(ASFILE))
# Assembly files that live under src/ like US pokeemerald
# (rom_header.s, crt0.s, libgcnmultiboot.s, m4a_1.s).
C_ASM_SRCS := $(wildcard $(C_SUBDIR)/*.s $(C_SUBDIR)/*/*.s $(C_SUBDIR)/*/*/*.s)
C_ASM_OBJS := $(patsubst $(C_SUBDIR)/%.s,$(OBJ_DIR)/src/%.o,$(C_ASM_SRCS))
C_ASM_PREPROC_OBJS := $(OBJ_DIR)/src/rom_header.o $(OBJ_DIR)/src/crt0.o
# Discover source files; the linker script controls their native ROM order.
C_SRCS_IN := $(wildcard $(C_SUBDIR)/*.c $(C_SUBDIR)/*/*.c $(C_SUBDIR)/*/*/*.c)
C_SRCS := $(filter-out %.inc.c,$(C_SRCS_IN))
C_BUILDDIR := $(OBJ_DIR)/src
C_OBJECTS := $(patsubst $(C_SUBDIR)/%.c,$(C_BUILDDIR)/%.o,$(C_SRCS))
C_OBJECTS := $(filter-out $(C_BUILDDIR)/libisagbprn.o,$(C_OBJECTS))
C_OBJECTS += $(C_BUILDDIR)/libisagbprn_a.o $(C_BUILDDIR)/libisagbprn_putc.o $(C_BUILDDIR)/libisagbprn_b.o
C_OBJECTS += $(C_BUILDDIR)/pokenav_conditions_gfx_tail.o

C_DEPFILES := $(C_OBJECTS:.o=.d)
C_SDK_HEADERS := $(wildcard tools/agbcc/include/*.h tools/agbcc/include/*/*.h)
C_LIBC_OBJS := $(filter $(C_BUILDDIR)/libc/%,$(C_OBJECTS))
C_DEFAULT_CPP_OBJECTS := $(filter-out $(C_LIBC_OBJS),$(C_OBJECTS))

$(C_OBJECTS): Makefile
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

# Keep the split newlib data objects sensitive to their shared header and flags.
$(C_BUILDDIR)/libc/stdio/vfprintf.o \
$(C_BUILDDIR)/libc/stdlib/dtoa.o \
$(C_BUILDDIR)/libc/arm/syscalls.o: Makefile src/libc/rom_init.h

# The split compiler lookup tables also depend on their build configuration.

# Match the official agbcc newlib build: each libc function is compiled
# from its own newlib source with old_agbcc -O2 -fno-builtin.

# Use the same SDK include context for generated libc dependencies.

# The JP AGBPrint library was built unoptimised (-O0); AGBPutc lives in its
# own object compiled from the unified source with -O2 because agbcc's -O0 naked-asm handling would
# emit a spurious parameter spill before the function body.
$(C_BUILDDIR)/libisagbprn_a.o: CFLAGS := -O0 -mthumb-interwork -fhex-asm
$(C_BUILDDIR)/libisagbprn_putc.o: CFLAGS := -O2 -mthumb-interwork -fhex-asm
$(C_BUILDDIR)/libisagbprn_b.o: CFLAGS := -O0 -mthumb-interwork -fhex-asm
$(C_BUILDDIR)/libisagbprn_a.o: CPPFLAGS += -DLIBISAGBPRN_PART_A
$(C_BUILDDIR)/libisagbprn_putc.o: CPPFLAGS += -DLIBISAGBPRN_PART_PUTC
$(C_BUILDDIR)/libisagbprn_b.o: CPPFLAGS += -DLIBISAGBPRN_PART_B

SONG_SUBDIR := sound/songs
MID_SUBDIR := $(SONG_SUBDIR)/midi
SONG_BUILDDIR = $(OBJ_DIR)/$(SONG_SUBDIR)
MID_BUILDDIR = $(OBJ_DIR)/$(MID_SUBDIR)
SONG_SRCS := $(wildcard $(SONG_SUBDIR)/*.s)
SONG_OBJS := $(patsubst $(SONG_SUBDIR)/%.s,$(SONG_BUILDDIR)/%.o,$(SONG_SRCS))

MID_SRCS := $(wildcard $(MID_SUBDIR)/*.mid)
MID_OBJS := $(patsubst $(MID_SUBDIR)/%.mid,$(MID_BUILDDIR)/%.o,$(MID_SRCS))

DATA_ASM_SUBDIR := data
DATA_ASM_BUILDDIR = $(OBJ_DIR)/$(DATA_ASM_SUBDIR)
DATA_ASM_SRCS := $(wildcard $(DATA_ASM_SUBDIR)/*.s)
DATA_ASM_OBJS := $(patsubst $(DATA_ASM_SUBDIR)/%.s,$(DATA_ASM_BUILDDIR)/%.o,$(DATA_ASM_SRCS))

OBJFILE := $(AS_OBJS) $(C_ASM_OBJS) $(C_OBJECTS) $(SONG_OBJS) $(MID_OBJS) $(DATA_ASM_OBJS)
OBJFILE_REL := $(patsubst $(OBJ_DIR)/%,%,$(OBJFILE))
NAME := pokeemerald_jp
ROM := $(NAME).gba
ELF := $(NAME).elf
TITLE := POKEMON EMER
GAMECODE := BPEJ

.PHONY: all compare

all: $(ROM)

compare: $(ROM)
	$(SHA1SUM) rom_jp.sha1

clean: clean-tools clean-generated
	@$(MAKE) clean -C libagbsyscall
	rm -rf build $(ROM) $(ELF)
	rm -f $(JP_DIRECT_SOUND_ASSETS)
	rm -f $(foreach dir,$(patsubst %/,%,$(GFX_DIRS)),$(dir)/*.4bpp $(dir)/*.gbapal)
	rm -f data/tilesets/secondary/sootopolis/anim/stormy_water/*.4bpp
	rm -f graphics/dodrio_berry_picking/*.lz $(UNUSEDGFXDIR)/redyellowgreen_frame.bin

# All build artifacts wait for the host-tool chain, so a fresh checkout can
# safely use `make -j` without racing the C/asset rules against tool builds.
$(OBJFILE) $(ELF) $(ROM): | tools
$(OBJFILE): $(AS)

$(ROM): $(ELF) $(OBJCOPY)
	$(OBJCOPY) -O binary $< $@

$(OBJ_DIR)/sym_bss.ld: sym_bss.txt $(RAMSCRGEN) | tools
	$(RAMSCRGEN) .bss $< JAPANESE > $@

$(OBJ_DIR)/sym_common.ld: sym_common.txt $(C_OBJECTS) $(wildcard common_syms/*.txt) $(RAMSCRGEN) | tools
	$(RAMSCRGEN) COMMON $< JAPANESE -c $(C_BUILDDIR),common_syms > $@

$(OBJ_DIR)/sym_ewram.ld: sym_ewram.txt $(RAMSCRGEN) | tools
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

LD_SCRIPT_DEPS := $(OBJ_DIR)/sym_bss.ld $(OBJ_DIR)/sym_common.ld $(OBJ_DIR)/sym_ewram.ld $(OBJ_DIR)/memory.ld

SYSCALL_LIB := libagbsyscall/libagbsyscall.a

libagbsyscall:
	@$(MAKE) -C libagbsyscall TOOLCHAIN=$(TOOLCHAIN) MODERN=$(MODERN)

# The submake checks member inputs while the ELF depends on the archive timestamp.
$(SYSCALL_LIB): libagbsyscall
	@test -s $@

$(ELF): %.elf: $(OBJFILE) ld_script_jp.txt $(LD_SCRIPT_DEPS) tools/agbcc/lib/libgcc.a $(SYSCALL_LIB) $(GBAFIX) $(LD)
	cd $(OBJ_DIR) && ../../$(LD) -T ../../ld_script_jp.txt -Map ../../$*.map -o ../../$@ $(OBJFILE_REL) -L ../../tools/agbcc/lib -lgcc -L../../libagbsyscall -lagbsyscall
	$(GBAFIX) -t"$(TITLE)" -c$(GAMECODE) -m01 --silent $@

$(OBJ_DIR)/asm/%.o: $(ASM_SUBDIR)/%.s Makefile
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) --MD $(@:.o=.d) -o $@ $<

$(OBJ_DIR)/src/%.o: $(C_SUBDIR)/%.s Makefile
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) --MD $(@:.o=.d) -o $@ $<

$(C_ASM_PREPROC_OBJS): $(OBJ_DIR)/src/%.o: $(C_SUBDIR)/%.s Makefile $(PREPROC) charmap.txt constants/gba_constants.inc
	@mkdir -p $(dir $@)
	@set -o pipefail; $(PREPROC) -i $< charmap.txt < $< | $(AS) $(ASFLAGS) --MD $(@:.o=.d) -o $@ -

ASM_DEPFILES := $(AS_OBJS:.o=.d) $(C_ASM_OBJS:.o=.d) $(SONG_OBJS:.o=.d) $(MID_OBJS:.o=.d)
ifneq ($(NODEP),1)
-include $(wildcard $(ASM_DEPFILES))
endif

$(C_BUILDDIR)/pokenav_conditions_gfx_tail.o: CPPFLAGS += -DPOKENAV_CONDITIONS_GFX_TAIL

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

$(C_BUILDDIR)/libc/reent/impure.o: src/libc/reent/impure.c Makefile src/libc/rom_init.h tools/agbcc-src/libc/include/reent.h tools/agbcc-src/libc/include/sys/reent.h tools/agbcc-src/libc/include/malloc.h tools/agbcc-src/libc/include/_ansi.h

$(C_BUILDDIR)/libc/locale/locale.o: src/libc/locale/locale.c Makefile src/libc/rom_init.h tools/agbcc-src/libc/include/reent.h tools/agbcc-src/libc/include/sys/reent.h tools/agbcc-src/libc/include/malloc.h tools/agbcc-src/libc/include/_ansi.h

$(C_BUILDDIR)/libc/stdlib/mallocr.o: src/libc/stdlib/mallocr.c Makefile src/libc/rom_init.h tools/agbcc-src/libc/include/reent.h tools/agbcc-src/libc/include/sys/reent.h tools/agbcc-src/libc/include/malloc.h tools/agbcc-src/libc/include/_ansi.h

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
$(C_BUILDDIR)/libc/mprec.o $(C_BUILDDIR)/libc/mprec.d: CPPFLAGS += -I tools/agbcc-src/libc/stdlib -D__IEEE_LITTLE_ENDIAN

$(C_BUILDDIR)/libc/%.d: $(C_SUBDIR)/libc/%.c Makefile | tools
	@mkdir -p $(dir $@)
	$(CPP) -M -MT $(patsubst %.d,%.o,$@) -MT $@ $(CPPFLAGS) -x c $< > $@

# These are existing independently compiled source variants, not native-unit whitelists.
$(C_BUILDDIR)/libisagbprn_%.o: $(C_SUBDIR)/libisagbprn.c Makefile charmap.txt $(PREPROC)
	$(compile_c)

$(C_BUILDDIR)/libisagbprn_%.d: $(C_SUBDIR)/libisagbprn.c Makefile $(SCANINC) | tools
	$(scan_c)

$(C_BUILDDIR)/pokenav_conditions_gfx_tail.o: $(C_SUBDIR)/pokenav_conditions_gfx.c Makefile charmap.txt $(PREPROC)
	$(compile_c)

$(C_BUILDDIR)/pokenav_conditions_gfx_tail.d: $(C_SUBDIR)/pokenav_conditions_gfx.c Makefile $(SCANINC) | tools
	$(scan_c)

ifneq ($(NODEP),1)
-include $(filter-out $(MAKEFILE_LIST),$(C_DEPFILES))
endif
