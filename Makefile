# GBA rom header
TITLE       := POKEMON EMER
GAME_CODE   := BPEJ
MAKER_CODE  := 01
REVISION    := 0
MODERN      ?= 0
KEEP_TEMPS  ?= 0

# `File name`.gba ('_modern' will be appended to the modern builds)
FILE_NAME := pokeemerald_jp
BUILD_DIR := build

# Builds the ROM using a modern compiler
MODERN      ?= 0
# Compares the ROM to a checksum of the original - only makes sense using when non-modern
COMPARE     ?= 0

ifeq (modern,$(MAKECMDGOALS))
  MODERN := 1
endif
ifneq (,$(filter compare,$(MAKECMDGOALS)))
  COMPARE := 1
endif

# Default make rule
all: rom

# Toolchain selection
TOOLCHAIN := $(DEVKITARM)
# don't use dkP's base_tools anymore
# because the redefinition of $(CC) conflicts
# with when we want to use $(CC) to preprocess files
# thus, manually create the variables for the bin
# files, or use arm-none-eabi binaries on the system
# if dkP is not installed on this system
ifneq (,$(TOOLCHAIN))
  ifneq ($(wildcard $(TOOLCHAIN)/bin),)
    export PATH := $(TOOLCHAIN)/bin:$(PATH)
  endif
endif

PREFIX := arm-none-eabi-
NM := $(PREFIX)nm
OBJCOPY := $(PREFIX)objcopy
OBJDUMP := $(PREFIX)objdump
AS := $(PREFIX)as
LD := $(PREFIX)ld

EXE :=
ifeq ($(OS),Windows_NT)
  EXE := .exe
endif

# use arm-none-eabi-cpp for macOS
# as macOS's default compiler is clang
# and clang's preprocessor will warn on \u
# when preprocessing asm files, expecting a unicode literal
# we can't unconditionally use arm-none-eabi-cpp
# as installations which install binutils-arm-none-eabi
# don't come with it
ifneq ($(MODERN),1)
  ifeq ($(shell uname -s),Darwin)
    CPP := $(PREFIX)cpp
  else
    CPP := $(CC) -E
  endif
else
  CPP := $(PREFIX)cpp
endif

ROM_NAME := $(FILE_NAME).gba
BUILD_NAME ?= pokeemerald-jp
OBJ_DIR_NAME := $(BUILD_DIR)/$(BUILD_NAME)
MODERN_ROM_NAME := $(FILE_NAME)_modern.gba
MODERN_OBJ_DIR_NAME := $(BUILD_DIR)/modern
ASSETS_DIR_NAME := $(BUILD_DIR)/assets

ELF_NAME := $(ROM_NAME:.gba=.elf)
MAP_NAME := $(ROM_NAME:.gba=.map)
MODERN_ELF_NAME := $(MODERN_ROM_NAME:.gba=.elf)
MODERN_MAP_NAME := $(MODERN_ROM_NAME:.gba=.map)

# Pick our active variables
ifeq ($(MODERN),0)
  ROM := $(ROM_NAME)
  OBJ_DIR := $(OBJ_DIR_NAME)
else
  ROM := $(MODERN_ROM_NAME)
  OBJ_DIR := $(MODERN_OBJ_DIR_NAME)
endif
ELF := $(ROM:.gba=.elf)
MAP := $(ROM:.gba=.map)
SYM := $(ROM:.gba=.sym)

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

SHELL := bash -o pipefail

# Set flags for tools
ASFLAGS := -mcpu=arm7tdmi --defsym MODERN=$(MODERN)

INCLUDE_DIRS := include
INCLUDE_CPP_ARGS := $(INCLUDE_DIRS:%=-iquote %)
INCLUDE_SCANINC_ARGS := $(INCLUDE_DIRS:%=-I %)

O_LEVEL ?= 2
CPPFLAGS := $(INCLUDE_CPP_ARGS) -Wno-trigraphs -DMODERN=$(MODERN)
ifeq ($(MODERN),0)
  CPPFLAGS += -I tools/agbcc/include -I tools/agbcc -nostdinc -undef -std=gnu89
  CC1 := tools/agbcc/bin/agbcc$(EXE)
  override CFLAGS += -mthumb-interwork -Wimplicit -Wparentheses -Werror -O$(O_LEVEL) -fhex-asm -g
  LIBPATH := -L . -L ../../tools/agbcc/lib
  LIB := $(LIBPATH) -lgcc -lc -L../../libagbsyscall -lagbsyscall
else
  # Note: The makefile must be set up to not call these if modern == 0
  MODERNCC := $(PREFIX)gcc
  PATH_MODERNCC := PATH="$(PATH)" $(MODERNCC)
  CC1 := $(shell $(PATH_MODERNCC) --print-prog-name=cc1) -quiet
  override CFLAGS += -mthumb -mthumb-interwork -O$(O_LEVEL) -mabi=apcs-gnu -mtune=arm7tdmi -march=armv4t -fno-toplevel-reorder -Wno-pointer-to-int-cast
  LIBPATH := -L "$(dir $(shell $(PATH_MODERNCC) -mthumb -print-file-name=libgcc.a))" -L "$(dir $(shell $(PATH_MODERNCC) -mthumb -print-file-name=libnosys.a))" -L "$(dir $(shell $(PATH_MODERNCC) -mthumb -print-file-name=libc.a))"
  LIB := $(LIBPATH) -lc -lnosys -lgcc -L../../libagbsyscall -lagbsyscall
endif
ifdef NONMATCHING
  CPPFLAGS += -DNONMATCHING
endif
# Enable debug info if set
ifeq ($(DINFO),1)
  override CFLAGS += -g
endif

# Variable filled out in other make files
AUTO_GEN_TARGETS :=
include make_tools.mk
# Tool executables
GFX       := $(TOOLS_DIR)/gbagfx/gbagfx$(EXE)
WAV2AGB   := $(TOOLS_DIR)/wav2agb/wav2agb$(EXE)
MID       := $(TOOLS_DIR)/mid2agb/mid2agb$(EXE)
SCANINC   := $(TOOLS_DIR)/scaninc/scaninc$(EXE)
PREPROC   := $(TOOLS_DIR)/preproc/preproc$(EXE)
RAMSCRGEN := $(TOOLS_DIR)/ramscrgen/ramscrgen$(EXE)
FIX       := $(TOOLS_DIR)/gbafix/gbafix$(EXE)
MAPJSON   := $(TOOLS_DIR)/mapjson/mapjson$(EXE)
JSONPROC  := $(TOOLS_DIR)/jsonproc/jsonproc$(EXE)

PERL := perl
SHA1 := $(shell { command -v sha1sum || command -v shasum; } 2>/dev/null) -c

MAKEFLAGS += --no-print-directory

# Clear the default suffixes
.SUFFIXES:
# Don't delete intermediate files
.SECONDARY:
# Delete files that weren't built properly
.DELETE_ON_ERROR:

RULES_NO_SCAN += libagbsyscall clean clean-assets tidy tidymodern tidynonmodern generated clean-generated
.PHONY: all rom modern compare
.PHONY: $(RULES_NO_SCAN)

infoshell = $(foreach line, $(shell $1 | sed "s/ /__SPACE__/g"), $(info $(subst __SPACE__, ,$(line))))

# Check if we need to scan dependencies based on the chosen rule OR user preference
NODEP ?= 0
# Check if we need to pre-build tools and generate assets based on the chosen rule.
SETUP_PREREQS ?= 1
# Disable dependency scanning for rules that don't need it.
ifneq (,$(MAKECMDGOALS))
  ifeq (,$(filter-out $(RULES_NO_SCAN),$(MAKECMDGOALS)))
    override NODEP := 1
    override SETUP_PREREQS := 0
  endif
endif

.SHELLSTATUS ?= 0

ifeq ($(SETUP_PREREQS),1)
ifndef MAKE_RESTARTS
  # If set on: Default target or a rule requiring a scan
  # Forcibly execute `make tools` since we need them for what we are doing.
  $(foreach line, $(shell $(MAKE) -f make_tools.mk | sed "s/ /__SPACE__/g"), $(info $(subst __SPACE__, ,$(line))))
  ifneq ($(.SHELLSTATUS),0)
    $(error Errors occurred while building tools. See error messages above for more details)
  endif
  # Oh and also generate mapjson sources before we use `SCANINC`.
  $(foreach line, $(shell $(MAKE) generated | sed "s/ /__SPACE__/g"), $(info $(subst __SPACE__, ,$(line))))
  ifneq ($(.SHELLSTATUS),0)
    $(error Errors occurred while generating map-related sources. See error messages above for more details)
  endif
endif
endif

# Collect sources
C_SRCS_IN := $(wildcard $(C_SUBDIR)/*.c $(C_SUBDIR)/*/*.c $(C_SUBDIR)/*/*/*.c)
C_SRCS := $(foreach src,$(C_SRCS_IN),$(if $(findstring .inc.c,$(src)),,$(src)))
ifeq ($(MODERN),0)
C_LIBC_SRCS := $(filter $(C_SUBDIR)/libc/%,$(C_SRCS))
C_SRCS := $(filter-out $(C_LIBC_SRCS),$(C_SRCS))
endif
C_OBJS := $(patsubst $(C_SUBDIR)/%.c,$(C_BUILDDIR)/%.o,$(C_SRCS))

C_ASM_SRCS := $(wildcard $(C_SUBDIR)/*.s $(C_SUBDIR)/*/*.s $(C_SUBDIR)/*/*/*.s)
C_ASM_OBJS := $(patsubst $(C_SUBDIR)/%.s,$(C_BUILDDIR)/%.o,$(C_ASM_SRCS))

ASM_SRCS := $(wildcard $(ASM_SUBDIR)/*.s)
ASM_OBJS := $(patsubst $(ASM_SUBDIR)/%.s,$(ASM_BUILDDIR)/%.o,$(ASM_SRCS))

DATA_ASM_SRCS := $(wildcard $(DATA_ASM_SUBDIR)/*.s)
DATA_ASM_OBJS := $(patsubst $(DATA_ASM_SUBDIR)/%.s,$(DATA_ASM_BUILDDIR)/%.o,$(DATA_ASM_SRCS))

MID_SRCS := $(wildcard $(MID_SUBDIR)/*.mid)
MID_OBJS := $(patsubst $(MID_SUBDIR)/%.mid,$(MID_BUILDDIR)/%.o,$(MID_SRCS))

OBJS     := $(C_OBJS) $(C_ASM_OBJS) $(ASM_OBJS) $(DATA_ASM_OBJS) $(MID_OBJS)
OBJS_REL := $(patsubst $(OBJ_DIR)/%,%,$(OBJS))

SUBDIRS  := $(sort $(dir $(OBJS)))
$(shell mkdir -p $(SUBDIRS))

# Pretend rules that are actually flags defer to `make all`
modern: all
compare: all

# Other rules
rom: $(ROM)
ifeq ($(COMPARE),1)
	@$(SHA1) rom_jp.sha1
endif

syms: $(SYM)

clean: tidy clean-tools clean-generated clean-assets
	@$(MAKE) clean -C libagbsyscall

clean-assets:
	@test "$(abspath $(ASSETS_DIR_NAME))" = "$(CURDIR)/build/assets"
	rm -rf "$(ASSETS_DIR_NAME)"
	rm -f $(MID_SRCS:.mid=.s)
	rm -f $(DATA_ASM_SUBDIR)/layouts/layouts.inc $(DATA_ASM_SUBDIR)/layouts/layouts_table.inc
	rm -f $(DATA_ASM_SUBDIR)/maps/connections.inc $(DATA_ASM_SUBDIR)/maps/events.inc $(DATA_ASM_SUBDIR)/maps/groups.inc $(DATA_ASM_SUBDIR)/maps/headers.inc
	rm -f $(DIRECT_SOUND_BINS)
	find graphics data -type f \( -iname '*.1bpp' -o -iname '*.4bpp' -o -iname '*.8bpp' -o -iname '*.gbapal' -o -iname '*.lz' -o -iname '*.rl' -o -iname '*.latfont' -o -iname '*.hwjpnfont' -o -iname '*.fwjpnfont' \) -exec rm {} +
	rm -f $(UNUSEDGFXDIR)/redyellowgreen_frame.bin
	@rm -f $(MAP_CONNECTIONS) $(MAP_EVENTS) $(MAP_HEADERS)

tidy: tidynonmodern tidymodern

tidynonmodern:
	rm -f $(ROM_NAME) $(ELF_NAME) $(MAP_NAME) $(ROM_NAME:.gba=.sym)
	@test "$(abspath $(dir $(OBJ_DIR_NAME)))" = "$(CURDIR)/build" && test "$(abspath $(OBJ_DIR_NAME))" = "$(CURDIR)/build/$(notdir $(OBJ_DIR_NAME))"
	rm -rf "$(OBJ_DIR_NAME)"

tidymodern:
	rm -f $(MODERN_ROM_NAME) $(MODERN_ELF_NAME) $(MODERN_MAP_NAME) $(MODERN_ROM_NAME:.gba=.sym)
	@test "$(abspath $(MODERN_OBJ_DIR_NAME))" = "$(CURDIR)/build/modern"
	rm -rf "$(MODERN_OBJ_DIR_NAME)"

# Other rules
include graphics_file_rules.mk
include map_data_rules.mk
include json_data_rules.mk
include audio_rules.mk

DIRECT_SOUND_WAVS := $(wildcard sound/direct_sound_samples/*.wav $(CRY_SUBDIR)/*.wav)
DIRECT_SOUND_BINS := $(patsubst %.wav,%.bin,$(DIRECT_SOUND_WAVS))

ifeq ($(NODEP),1)
$(DATA_ASM_BUILDDIR)/sound_data.o: $(DIRECT_SOUND_BINS)
endif

$(MID_SRCS:.mid=.s): audio_rules.mk $(MID) | tools
$(MID_OBJS): sound/MPlayDef.s audio_rules.mk Makefile | tools
$(DIRECT_SOUND_BINS): audio_rules.mk $(WAV2AGB) | tools

# Allow a direct 'make generated' before any host executables exist.
$(AUTO_GEN_TARGETS): | tools

generated: $(AUTO_GEN_TARGETS)
	@: # Silence the "Nothing to be done for `generated'" message, which some people were confusing for an error.


%.s:   ;
%.png: ;
%.pal: ;
%.wav: ;

%.1bpp:   %.png $(GFX)  ; $(GFX) $< $@
%.4bpp:   %.png $(GFX)  ; $(GFX) $< $@
%.8bpp:   %.png $(GFX)  ; $(GFX) $< $@
%.gbapal: %.pal $(GFX)  ; $(GFX) $< $@
%.gbapal: %.png $(GFX)  ; $(GFX) $< $@
%.lz:     %     $(GFX)  ; $(GFX) $< $@
%.rl:     %     $(GFX)  ; $(GFX) $< $@

clean-generated:
	@rm -f $(AUTO_GEN_TARGETS)
	@echo "rm -f <AUTO_GEN_TARGETS>"

ifeq ($(MODERN),0)
# JP uses the unoptimized AGBPrint library.
$(C_BUILDDIR)/libisagbprn.o: CFLAGS := -O0 -mthumb-interwork -fhex-asm
$(C_BUILDDIR)/siirtc.o: CFLAGS := -mthumb-interwork
$(C_BUILDDIR)/agb_flash.o: CFLAGS := -O -mthumb-interwork
$(C_BUILDDIR)/agb_flash_1m.o: CFLAGS := -O -mthumb-interwork
$(C_BUILDDIR)/agb_flash_mx.o: CFLAGS := -O -mthumb-interwork
$(C_BUILDDIR)/m4a.o: CC1 := tools/agbcc/bin/old_agbcc$(EXE)
$(C_BUILDDIR)/record_mixing.o: CFLAGS += -ffreestanding
$(C_BUILDDIR)/librfu_intr.o: CC1 := $(TOOLS_DIR)/agbcc/bin/agbcc_arm$(EXE)
$(C_BUILDDIR)/librfu_intr.o: CFLAGS := -O2 -mthumb-interwork -quiet
else
$(C_BUILDDIR)/librfu_intr.o: CFLAGS := -mthumb-interwork -O2 -mabi=apcs-gnu -mtune=arm7tdmi -march=armv4t -fno-toplevel-reorder -Wno-pointer-to-int-cast -fno-strict-aliasing
endif

# Dependency rules (for the *.c & *.s sources to .o files)
# Have to be explicit or else missing files won't be reported.

# As a side effect, they're evaluated immediately instead of when the rule is invoked.
# It doesn't look like $(shell) can be deferred so there might not be a better way (Icedude_907: there is soon).

$(OBJS): Makefile
$(C_OBJS) $(C_ASM_OBJS) $(DATA_ASM_OBJS): charmap.txt $(PREPROC)
$(OBJS:.o=.d): Makefile $(SCANINC)
$(C_BUILDDIR)/%.o: $(C_SUBDIR)/%.c
ifneq ($(KEEP_TEMPS),1)
	@echo "$(CC1) <flags> -o $@ $<"
	@$(CPP) $(CPPFLAGS) $< | $(PREPROC) -i -g $(ASSETS_DIR_NAME) $< charmap.txt | $(CC1) $(CFLAGS) -o - - | cat - <(echo -e ".text\n\t.align\t2, 0") | $(AS) $(ASFLAGS) -o $@ -
else
	@$(CPP) $(CPPFLAGS) $< -o $(C_BUILDDIR)/$*.i
	@$(PREPROC) -g $(ASSETS_DIR_NAME) $(C_BUILDDIR)/$*.i charmap.txt | $(CC1) $(CFLAGS) -o $(C_BUILDDIR)/$*.s
	@echo -e ".text\n\t.align\t2, 0\n" >> $(C_BUILDDIR)/$*.s
	$(AS) $(ASFLAGS) -o $@ $(C_BUILDDIR)/$*.s
endif

$(C_BUILDDIR)/%.d: $(C_SUBDIR)/%.c
	$(SCANINC) -M $@ -g $(ASSETS_DIR_NAME) $(INCLUDE_SCANINC_ARGS) -I tools/agbcc/include -I "" $<

ifneq ($(NODEP),1)
-include $(addprefix $(OBJ_DIR)/,$(C_SRCS:.c=.d))
endif

$(ASM_BUILDDIR)/%.o: $(ASM_SUBDIR)/%.s
	$(AS) $(ASFLAGS) -o $@ $<

$(ASM_BUILDDIR)/%.d: $(ASM_SUBDIR)/%.s
	$(SCANINC) -M $@ -g $(ASSETS_DIR_NAME) $(INCLUDE_SCANINC_ARGS) -I "" $<

ifneq ($(NODEP),1)
-include $(addprefix $(OBJ_DIR)/,$(ASM_SRCS:.s=.d))
endif

$(C_BUILDDIR)/%.o: $(C_SUBDIR)/%.s
	$(PREPROC) $< charmap.txt | $(CPP) $(INCLUDE_SCANINC_ARGS) - | $(PREPROC) -ie $< charmap.txt | $(AS) $(ASFLAGS) -o $@

$(C_BUILDDIR)/%.d: $(C_SUBDIR)/%.s
	$(SCANINC) -M $@ -g $(ASSETS_DIR_NAME) $(INCLUDE_SCANINC_ARGS) -I "" $<

ifneq ($(NODEP),1)
-include $(addprefix $(OBJ_DIR)/,$(C_ASM_SRCS:.s=.d))
endif

$(DATA_ASM_BUILDDIR)/%.o: $(DATA_ASM_SUBDIR)/%.s
	$(PREPROC) $< charmap.txt | $(CPP) $(INCLUDE_SCANINC_ARGS) -DMODERN=$(MODERN) - | $(PREPROC) -ie $< charmap.txt | $(AS) $(ASFLAGS) -o $@

$(DATA_ASM_BUILDDIR)/%.d: $(DATA_ASM_SUBDIR)/%.s
	$(SCANINC) -M $@ -g $(ASSETS_DIR_NAME) $(INCLUDE_SCANINC_ARGS) -I "" $<

ifneq ($(NODEP),1)
-include $(addprefix $(OBJ_DIR)/,$(DATA_ASM_SRCS:.s=.d))
endif

$(OBJ_DIR)/sym_bss.ld: sym_bss.txt $(RAMSCRGEN)
	$(RAMSCRGEN) .bss $< JAPANESE > $@

$(OBJ_DIR)/sym_common.ld: sym_common.txt $(RAMSCRGEN) $(C_OBJS) $(wildcard common_syms/*.txt)
	$(RAMSCRGEN) COMMON $< JAPANESE -c $(C_BUILDDIR),common_syms > $@

$(OBJ_DIR)/sym_ewram.ld: sym_ewram.txt $(RAMSCRGEN)
	$(RAMSCRGEN) ewram_data $< JAPANESE > $@

# HINT: The '-x' prevents GCC from erroring on '-E' being used with a
# linker script.
# Either missing output must refresh both the script and its header dependencies.
$(OBJ_DIR)/memory.ld $(OBJ_DIR)/memory.d &: memory.txt tools/cpp-toplevel-only.awk Makefile | generated
	$(CPP) $(CPPFLAGS) -C -MMD -MP -MQ $(OBJ_DIR)/memory.ld -MQ $(OBJ_DIR)/memory.d -MF $(OBJ_DIR)/memory.d -x c-header $< | awk -f tools/cpp-toplevel-only.awk > $(OBJ_DIR)/memory.ld

ifneq ($(NODEP),1)
-include $(OBJ_DIR)/memory.d
endif

# Linker script
ifeq ($(MODERN),0)
LD_SCRIPT := ld_script.ld
LD_SCRIPT_DEPS := $(OBJ_DIR)/sym_bss.ld $(OBJ_DIR)/sym_common.ld $(OBJ_DIR)/sym_ewram.ld $(OBJ_DIR)/memory.ld

C_LIBC_OBJS := $(addprefix $(OBJ_DIR)/,$(C_LIBC_SRCS:.c=.o))
OLD_AGBCC := $(TOOLS_DIR)/agbcc/bin/old_agbcc$(EXE)
$(shell mkdir -p $(sort $(dir $(C_LIBC_OBJS))))
$(C_LIBC_OBJS): Makefile $(OLD_AGBCC) $(PREPROC)
$(C_BUILDDIR)/libc/%.o: CC1 := $(OLD_AGBCC)
$(C_BUILDDIR)/libc/%.o: CFLAGS := -O2 -fno-builtin
$(C_BUILDDIR)/libc/%.o $(C_BUILDDIR)/libc/%.d: CPPFLAGS := -I tools/agbcc/include -nostdinc -undef

$(C_BUILDDIR)/libc/%.d: $(C_SUBDIR)/libc/%.c Makefile | tools
	@mkdir -p $(dir $@)
	$(CPP) -M -MP -MT $(patsubst %.d,%.o,$@) -MT $@ $(CPPFLAGS) -x c $< > $@
ifneq ($(NODEP),1)
-include $(C_LIBC_OBJS:.o=.d)
endif

# JP agbcc builds the textbox pointer with mov/lsl instead of a literal pool.
# Resolve it from the graphics section and verify it against the final ELF.
GFX_BASE := $(shell awk '$$1 == "__gfx_load_address" { sub(/;/, "", $$3); print $$3 }' $(LD_SCRIPT))
textbox_symbol = $(NM) -P $(1) | awk '$$1 == "gBattleTextboxTiles" && $$2 == "R" {print "0x" $$3}'
TEXTBOX_ADDR = ($(GFX_BASE) + $(shell $(call textbox_symbol,$(C_BUILDDIR)/graphics.o)))
TEXTBOX_USERS := $(addprefix $(C_BUILDDIR)/,battle_bg.o egg_hatch.o trade.o)
$(TEXTBOX_USERS): $(C_BUILDDIR)/graphics.o $(LD_SCRIPT)
$(TEXTBOX_USERS): private CPPFLAGS += -DBATTLE_TEXTBOX_TILES_ADDR='$(TEXTBOX_ADDR)'

# JP newlib uses the song header mus_end for _sbrk's end marker.
# Replace only the ARM monitor member in a build-local copy of libc.
$(OBJ_DIR)/libc.a: tools/agbcc/lib/libc.a $(C_LIBC_OBJS)
	cp $< $@
	$(AR) rcs $@ $(C_LIBC_OBJS)

# Build optional BIOS substitutes separately so the SDK archive stays intact.
ifneq ($(filter NONMATCHING,$(shell $(CPP) $(CPPFLAGS) -dM include/config.h)),)
libagbsyscall: export C_OBJ_DIR := ../$(OBJ_DIR)/libagbsyscall
libagbsyscall: export AGBCC_FLAGS := $(CFLAGS)
C_SYSCALL_LIB := $(OBJ_DIR)/libagbsyscall/libagbsyscall.a
LIB := ./libagbsyscall/libagbsyscall.a $(LIB)
endif
JP_LIBS := tools/agbcc/lib/libgcc.a $(OBJ_DIR)/libc.a $(C_SYSCALL_LIB)
else
LD_SCRIPT := ld_script_modern.ld
LD_SCRIPT_DEPS := $(OBJ_DIR)/memory.ld
endif

# Final rules

libagbsyscall:
	@$(MAKE) -C libagbsyscall TOOLCHAIN=$(TOOLCHAIN) MODERN=$(MODERN)

SYSCALL_LIB := libagbsyscall/libagbsyscall.a
# The submake can check its inputs without invalidating the ELF on a no-op build.
$(SYSCALL_LIB) $(C_SYSCALL_LIB): libagbsyscall
	@test -s $@

# Elf from object files
LDFLAGS = -Map ../../$(MAP)
$(ELF): $(LD_SCRIPT) $(LD_SCRIPT_DEPS) $(OBJS) $(SYSCALL_LIB) $(JP_LIBS) $(FIX)
	@cd $(OBJ_DIR) && $(LD) $(LDFLAGS) -T ../../$< --print-memory-usage -o ../../$@ $(OBJS_REL) $(LIB) | grep -v '^ *_'
	@echo "cd $(OBJ_DIR) && $(LD) $(LDFLAGS) -T ../../$< --print-memory-usage -o ../../$@ <objs> <libs>"
ifeq ($(MODERN),0)
	@test $$(( $(TEXTBOX_ADDR) )) -eq $$(( $$($(call textbox_symbol,$@)) )) || { echo "Unexpected gBattleTextboxTiles address"; exit 1; }
endif
	$(FIX) $@ -t"$(TITLE)" -c$(GAME_CODE) -m$(MAKER_CODE) -r$(REVISION) --silent

# Builds the rom from the elf file
$(ROM): $(ELF)
	$(OBJCOPY) --gap-fill 0xFF -O binary $< $@
	$(FIX) $@ -p --silent

# Symbol file (`make syms`)
$(SYM): $(ELF)
	$(OBJDUMP) -t $< | sort -u | grep -E "^0[2389]" | $(PERL) -p -e 's/^(\w{8}) (\w).{6} \S+\t(\w{8}) (\S+)$$/\1 \2 \3 \4/g' > $@
