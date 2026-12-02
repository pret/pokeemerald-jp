AS := tools/binutils/bin/arm-none-eabi-as
LD := tools/binutils/bin/arm-none-eabi-ld
OBJCOPY := tools/binutils/bin/arm-none-eabi-objcopy
SHA1SUM := sha1sum -c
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
AIF2PCM := $(TOOLS_DIR)/aif2pcm/aif2pcm
CPP := cpp
CC := tools/agbcc/bin/agbcc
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
include make_tools.mk

# Build flavor.  Keep the current decompilation build under
# build/pokeemerald-jp/; alternate builds (e.g. BUILD_NAME=pokeemerald-jp-rev10)
# get their own subdirectory under build/, like pokefirered's BUILD_NAME.
BUILD_NAME ?= pokeemerald-jp
OBJ_DIR := build/$(BUILD_NAME)
JP_GRAPHICS_GFX_ROOT := $(OBJ_DIR)/incgfx/

JP_BERRY_BLENDER_CACHE_TARGETS := $(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/center.png.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/outer.png.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/unused.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/center.png.8bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/center.png.8bpp.lz \
    $(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/outer.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/outer.png.4bpp.lz \
    $(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/outer_map.bin.lz \
    $(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/misc.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/arrow.png.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/arrow_old.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/score_symbols.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/particles.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/countdown_numbers.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/start.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/arrow.png.4bpp
$(foreach target,$(JP_BERRY_BLENDER_CACHE_TARGETS),$(eval $(target) := defined))

JP_EVOLUTION_SCENE_ASSETS := $(JP_GRAPHICS_GFX_ROOT)graphics/evolution_scene/unused_1.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/evolution_scene/bg.png.4bpp.lz \
    $(JP_GRAPHICS_GFX_ROOT)graphics/evolution_scene/bg_inner.bin.lz \
    $(JP_GRAPHICS_GFX_ROOT)graphics/evolution_scene/bg_outer.bin.lz \
    $(JP_GRAPHICS_GFX_ROOT)graphics/evolution_scene/bg_anim_intro.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/evolution_scene/unused_2.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/evolution_scene/unused_3.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/evolution_scene/unused_4.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/evolution_scene/bg_anim.pal.gbapal
JP_EVOLUTION_SCENE_INTERMEDIATES := $(JP_GRAPHICS_GFX_ROOT)graphics/evolution_scene/bg.png.4bpp
JP_EVOLUTION_SPARKLE_ASSETS := $(JP_GRAPHICS_GFX_ROOT)graphics/misc/evo_sparkle.png.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/misc/evo_sparkle.png.4bpp.lz
JP_EVOLUTION_SPARKLE_INTERMEDIATES := $(JP_GRAPHICS_GFX_ROOT)graphics/misc/evo_sparkle.png.4bpp
$(foreach target,$(JP_EVOLUTION_SCENE_ASSETS) $(JP_EVOLUTION_SCENE_INTERMEDIATES) $(JP_EVOLUTION_SPARKLE_ASSETS) $(JP_EVOLUTION_SPARKLE_INTERMEDIATES),$(eval $(target) := defined))

JP_TRADE_CACHE_TARGETS := $(JP_GRAPHICS_GFX_ROOT)graphics/trade/text.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/pokeball.png.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/pokeball.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/pokeball_symbol.png.8bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/unused1.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/gba.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/unused2.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/wireless_signal_none.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/link_mon.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/link_mon_glow.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/link_mon_shadow.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/cable_end.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/gba_screen.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/gba_affine.png.8bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/crossing_highlight_wireless.bin.lz \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/wireless_signal_send.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/wireless_signal_receive.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/wireless_signal.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/wireless_signal.png.4bpp.lz \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/wireless_signal.bin.lz \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/link_mon_shadow.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/gba_pal2.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/gba.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/menu.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/cursor.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/menu.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/trade/cursor.png.4bpp
$(foreach target,$(JP_TRADE_CACHE_TARGETS),$(eval $(target) := defined))


JP_SLOT_MACHINE_CACHE_TARGETS := $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_pikachu.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_machine.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_gfx.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_gfx.4bpp.lz \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/menu.png.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/menu.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/menu.png.4bpp.lz \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_symbols/1.png.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_pikachu.png.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/shadow.png.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_machine.png.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/smoke.png.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_explosion/0.png.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/digital_display.png.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_symbols/1.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_symbols/2.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_symbols/3.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_symbols/4.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_symbols/5.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_symbols/6.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_symbols/7.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/digital_display.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/digital_display.png.4bpp.lz \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/numbers/0.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/numbers/1.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/numbers/2.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/numbers/3.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/numbers/4.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/numbers/5.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/numbers/6.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/numbers/7.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/numbers/8.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/numbers/9.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/bolt.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/duck.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/smoke.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_numbers/0.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_numbers/1.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_numbers/2.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_numbers/3.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_numbers/4.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_numbers/5.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/large_bolt/0.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/large_bolt/1.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_explosion/0.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_explosion/1.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/shadow.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/pika_aura.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_number_gap.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/flashing_lights_inside.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/flashing_lights_middle.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/flashing_lights_outside.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/pokeball_shining_0.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/pokeball_shining_1.pal.gbapal \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/pokeball_shining_2.pal.gbapal
$(foreach target,$(JP_SLOT_MACHINE_CACHE_TARGETS),$(eval $(target) := defined))

JP_SLOT_MACHINE_COMPOSITE_TARGET := $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_gfx.4bpp.lz
$(eval $(JP_SLOT_MACHINE_COMPOSITE_TARGET) := defined)

JP_BATTLE_INTERFACE_COMPOSITE_TARGETS := $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/textbox.gbapal.lz \
    $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/battle_bar.4bpp.lz
$(foreach target,$(JP_BATTLE_INTERFACE_COMPOSITE_TARGETS),$(eval $(target) := defined))

JP_BATTLE_TRANSITION_COMPOSITE_TARGETS := $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_square_1.4bpp.lz \
    $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_square_2.4bpp.lz \
    $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_square_3.4bpp.lz \
    $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_square_4.4bpp.lz
$(foreach target,$(JP_BATTLE_TRANSITION_COMPOSITE_TARGETS),$(eval $(target) := defined))

# JP keeps the US option-label sequence compressed in the build tree.
JP_POKENAV_OPTIONS_NAMES := hoenn_map condition match_call ribbons switch_off party search cool beauty cute smart tough cancel
JP_POKENAV_OPTIONS_DIR := $(JP_GRAPHICS_GFX_ROOT)graphics/pokenav/options
JP_POKENAV_OPTIONS_TILES := $(addprefix $(JP_POKENAV_OPTIONS_DIR)/,$(addsuffix .4bpp,$(JP_POKENAV_OPTIONS_NAMES)))
JP_POKENAV_OPTIONS_GFX := $(JP_POKENAV_OPTIONS_DIR)/options.4bpp.lz
# The explicit composite rule replaces scaninc's single-input fallback.
$(JP_POKENAV_OPTIONS_GFX) := defined

# Storage wallpaper tiles are composed from their US-style PNG parts.
JP_STORAGE_WALLPAPER_NAMES := forest city desert savanna crag \
	volcano snow cave beach seafloor \
	river sky polkadot pokecenter machine \
	plain zigzagoon screen horizontal diagonal \
	block ribbon pokecenter2 frame blank \
	circles azumarill pikachu legendary dusclops \
	ludicolo whiscash
JP_STORAGE_WALLPAPER_DIR := $(JP_GRAPHICS_GFX_ROOT)graphics/pokemon_storage/wallpapers
JP_STORAGE_WALLPAPER_GFX := $(addprefix $(JP_STORAGE_WALLPAPER_DIR)/,$(addsuffix /tiles.4bpp.lz,$(JP_STORAGE_WALLPAPER_NAMES)))
JP_STORAGE_WALLPAPER_PART_NAMES := azumarill/bg.4bpp beach/bg.4bpp beach/frame.4bpp blank/bg.4bpp block/bg.4bpp \
	cave/bg.4bpp cave/frame.4bpp circles/bg.4bpp city/bg.4bpp city/frame.4bpp \
	crag/bg.4bpp crag/frame.4bpp desert/bg.4bpp desert/frame.4bpp diagonal/bg.4bpp \
	dusclops/bg.4bpp forest/bg.4bpp forest/frame.4bpp frame/bg.4bpp friends_frame1.4bpp \
	friends_frame2.4bpp horizontal/bg.4bpp legendary/bg.4bpp ludicolo/bg.4bpp machine/bg.4bpp \
	machine/frame.4bpp pikachu/bg.4bpp plain/bg.4bpp plain/frame.4bpp pokecenter/bg.4bpp \
	pokecenter/frame.4bpp pokecenter2/bg.4bpp polkadot/bg.4bpp polkadot/frame.4bpp ribbon/bg.4bpp \
	river/bg.4bpp river/frame.4bpp savanna/bg.4bpp savanna/frame.4bpp screen/bg.4bpp \
	seafloor/bg.4bpp seafloor/frame.4bpp sky/bg.4bpp sky/frame.4bpp snow/bg.4bpp \
	snow/frame.4bpp volcano/bg.4bpp volcano/frame.4bpp whiscash/bg.4bpp zigzagoon/bg.4bpp
JP_STORAGE_WALLPAPER_PARTS := $(addprefix $(JP_STORAGE_WALLPAPER_DIR)/,$(JP_STORAGE_WALLPAPER_PART_NAMES))
$(foreach storage_gfx,$(JP_STORAGE_WALLPAPER_GFX),$(eval $(storage_gfx) := defined))

# Type icons retain the US label and palette composition order.
JP_MOVE_TYPES_DIR := $(JP_GRAPHICS_GFX_ROOT)graphics/types
JP_MOVE_TYPES_DATA := $(JP_MOVE_TYPES_DIR)/move_types.4bpp.lz $(JP_MOVE_TYPES_DIR)/move_types.gbapal.lz
$(foreach move_types_asset,$(JP_MOVE_TYPES_DATA),$(eval $(move_types_asset) := defined))

# The Rayquaza tail uses the same generated source fix as US.
JP_RAYQUAZA_SCENE_DIR := $(JP_GRAPHICS_GFX_ROOT)graphics/rayquaza_scene
JP_RAYQUAZA_SCENE_DATA := $(addprefix $(JP_RAYQUAZA_SCENE_DIR)/,scene_3/rayquaza_tail_fix.4bpp scene_3/rayquaza_tail_fix.4bpp.lz)
$(foreach ray_scene_asset,$(JP_RAYQUAZA_SCENE_DATA),$(eval $(ray_scene_asset) := defined))

C_SUBDIR := src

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
C_DEFAULT_CPP_OBJECTS := $(filter-out $(C_BUILDDIR)/libc/%,$(C_OBJECTS))

$(C_OBJECTS): Makefile
# Track the compiler's public headers as well as the project include graph.
$(C_DEFAULT_CPP_OBJECTS): $(C_SDK_HEADERS)

# Generate world and facility encounters and slot constants from the shared JSON.
JP_GENERATED_WILD_ENCOUNTER_HEADERS := src/data/wild_encounters.h include/constants/wild_encounter.h

src/data/wild_encounters.h: src/data/wild_encounters.json src/data/wild_encounters.json.txt | tools
	$(JSONPROC) $^ $@

include/constants/wild_encounter.h: src/data/wild_encounters.json src/data/wild_encounters.constants.json.txt | tools
	$(JSONPROC) $^ $@

$(C_BUILDDIR)/wild_encounter.o $(C_BUILDDIR)/wild_encounter.d: $(JP_GENERATED_WILD_ENCOUNTER_HEADERS)
# Dependency scanners must be able to open the generated public constants.
$(C_OBJECTS:.o=.d): | include/constants/wild_encounter.h

JP_GENERATED_HEAL_LOCATION_HEADERS := src/data/heal_locations.h include/constants/heal_locations.h

src/data/heal_locations.h: src/data/heal_locations.json src/data/heal_locations.json.txt | tools
	$(JSONPROC) $^ $@

include/constants/heal_locations.h: src/data/heal_locations.json src/data/heal_locations.constants.json.txt | tools
	$(JSONPROC) $^ $@

$(C_BUILDDIR)/heal_location.o: $(JP_GENERATED_HEAL_LOCATION_HEADERS)

$(OBJ_DIR)/data/event_scripts.o $(OBJ_DIR)/data/event_scripts.d: include/constants/heal_locations.h

JP_GENERATED_REGION_MAP_HEADERS := src/data/region_map/region_map_entries.h include/constants/region_map_sections.h
src/data/region_map/region_map_entries.h: src/data/region_map/region_map_sections.json src/data/region_map/region_map_sections.json.txt | tools
	$(JSONPROC) $^ $@

include/constants/region_map_sections.h: src/data/region_map/region_map_sections.json src/data/region_map/region_map_sections.constants.json.txt | tools
	$(JSONPROC) $^ $@

$(C_BUILDDIR)/region_map.d: $(JP_GENERATED_REGION_MAP_HEADERS) include/constants/heal_locations.h


$(C_BUILDDIR)/region_map.o: $(JP_GENERATED_REGION_MAP_HEADERS) include/constants/heal_locations.h

$(OBJ_DIR)/data/event_scripts.d: include/constants/region_map_sections.h

$(OBJ_DIR)/data/event_scripts.o: include/constants/region_map_sections.h



# Maps already migrated to the canonical map.json event-data structure.
# Layout metadata and every map header/connection now share their local JSON
# source of truth; this list only controls the remaining event-data migration.
JP_STRUCTURED_MAPS := Route101 Route102 Route103 Route104 Route104_MrBrineysHouse Route104_PrettyPetalFlowerShop Route105 Route106 Route107 Route108 Route109 Route111_WinstrateFamilysHouse Route111_OldLadysRestStop Route112_CableCarStation MtChimney_CableCarStation Route114_FossilManiacsHouse Route114_FossilManiacsTunnel Route114_LanettesHouse Route116_TunnelersRestHouse Route117_PokemonDayCare Route121_SafariZoneEntrance MeteorFalls_1F_1R MeteorFalls_1F_2R MeteorFalls_B1F_1R MeteorFalls_B1F_2R RusturfTunnel Underwater_SootopolisCity DesertRuins GraniteCave_1F GraniteCave_B1F GraniteCave_B2F GraniteCave_StevensRoom PetalburgWoods MtChimney JaggedPass FieryPath MtPyre_1F MtPyre_2F MtPyre_3F MtPyre_4F MtPyre_5F MtPyre_6F MtPyre_Exterior MtPyre_Summit AquaHideout_1F AquaHideout_B1F AquaHideout_B2F Underwater_SeafloorCavern SeafloorCavern_Entrance SeafloorCavern_Room1 SeafloorCavern_Room2 SeafloorCavern_Room3 SeafloorCavern_Room4 SeafloorCavern_Room5 SeafloorCavern_Room6 SeafloorCavern_Room7 SeafloorCavern_Room8 SeafloorCavern_Room9 CaveOfOrigin_Entrance CaveOfOrigin_B1F VictoryRoad_1F VictoryRoad_B1F VictoryRoad_B2F Route123 Route124 Route125 Route126 Route127 Route128 Route129 Route130 Route131 Route132 Route133 Route134 \
	Underwater_Route105 Underwater_Route124 Underwater_Route125 Underwater_Route126 \
	Underwater_Route127 Underwater_Route128 Underwater_Route129 Underwater_Route134 \
	LittlerootTown_BrendansHouse_1F LittlerootTown_BrendansHouse_2F \
	LittlerootTown_MaysHouse_1F LittlerootTown_MaysHouse_2F \
	LittlerootTown_ProfessorBirchsLab \
	OldaleTown OldaleTown_House1 OldaleTown_House2 OldaleTown_Mart \
	OldaleTown_PokemonCenter_1F \
	OldaleTown_PokemonCenter_2F \
	DewfordTown \
	DewfordTown_PokemonCenter_1F \
	DewfordTown_PokemonCenter_2F \
	DewfordTown_Gym \
	DewfordTown_Hall \
	DewfordTown_House1 \
	DewfordTown_House2 \
	LavaridgeTown \
	LavaridgeTown_HerbShop \
	LavaridgeTown_Gym_1F \
	LavaridgeTown_Gym_B1F \
	LavaridgeTown_House \
	LavaridgeTown_Mart \
	LavaridgeTown_PokemonCenter_1F \
	LavaridgeTown_PokemonCenter_2F \
	FallarborTown \
	FallarborTown_Mart \
	FallarborTown_BattleTentLobby \
	FallarborTown_BattleTentCorridor \
	FallarborTown_BattleTentBattleRoom \
	FallarborTown_PokemonCenter_1F \
	FallarborTown_PokemonCenter_2F \
	FallarborTown_CozmosHouse \
	FallarborTown_MoveRelearnersHouse \
	VerdanturfTown \
	VerdanturfTown_BattleTentLobby \
	VerdanturfTown_BattleTentCorridor \
	VerdanturfTown_BattleTentBattleRoom \
	VerdanturfTown_Mart \
	VerdanturfTown_PokemonCenter_1F \
	VerdanturfTown_PokemonCenter_2F \
	VerdanturfTown_WandasHouse \
	VerdanturfTown_FriendshipRatersHouse \
	VerdanturfTown_House \
	PacifidlogTown \
	PacifidlogTown_PokemonCenter_1F \
	PacifidlogTown_PokemonCenter_2F \
	PacifidlogTown_House1 \
	PacifidlogTown_House2 \
	PacifidlogTown_House3 \
	PacifidlogTown_House4 \
	PacifidlogTown_House5 \
	PetalburgCity \
	PetalburgCity_WallysHouse \
	PetalburgCity_Gym \
	PetalburgCity_House1 \
	PetalburgCity_House2 \
	PetalburgCity_PokemonCenter_1F \
	PetalburgCity_PokemonCenter_2F \
	PetalburgCity_Mart \
	SlateportCity \
	SlateportCity_SternsShipyard_1F \
	SlateportCity_SternsShipyard_2F \
	SlateportCity_BattleTentLobby \
	SlateportCity_BattleTentCorridor \
	SlateportCity_BattleTentBattleRoom \
	SlateportCity_NameRatersHouse \
	SlateportCity_PokemonFanClub \
	SlateportCity_OceanicMuseum_1F \
	SlateportCity_OceanicMuseum_2F \
	SlateportCity_Harbor \
	SlateportCity_House \
	SlateportCity_PokemonCenter_1F \
	SlateportCity_PokemonCenter_2F \
	SlateportCity_Mart \
	MauvilleCity \
	MauvilleCity_Gym \
	MauvilleCity_BikeShop \
	MauvilleCity_House1 \
	MauvilleCity_GameCorner \
	MauvilleCity_House2 \
	MauvilleCity_PokemonCenter_1F \
	MauvilleCity_PokemonCenter_2F \
	MauvilleCity_Mart \
	RustboroCity \
	RustboroCity_DevonCorp_1F \
	RustboroCity_DevonCorp_2F \
	RustboroCity_DevonCorp_3F \
	RustboroCity_Gym \
	RustboroCity_PokemonSchool \
	RustboroCity_PokemonCenter_1F \
	RustboroCity_PokemonCenter_2F \
	RustboroCity_Mart \
	RustboroCity_Flat1_1F \
	RustboroCity_Flat1_2F \
	RustboroCity_House1 \
	RustboroCity_CuttersHouse \
	RustboroCity_House2 \
	RustboroCity_Flat2_1F \
	RustboroCity_Flat2_2F \
	RustboroCity_Flat2_3F \
	RustboroCity_House3 \
	FortreeCity \
	FortreeCity_House1 \
	FortreeCity_Gym \
	FortreeCity_PokemonCenter_1F \
	FortreeCity_PokemonCenter_2F \
	FortreeCity_Mart \
	FortreeCity_House2 \
	FortreeCity_House3 \
	FortreeCity_House4 \
	FortreeCity_House5 \
	FortreeCity_DecorationShop \
	LilycoveCity \
	LilycoveCity_CoveLilyMotel_1F \
	LilycoveCity_CoveLilyMotel_2F \
	LilycoveCity_LilycoveMuseum_1F \
	LilycoveCity_LilycoveMuseum_2F \
	LilycoveCity_ContestLobby \
	LilycoveCity_ContestHall \
	LilycoveCity_PokemonCenter_1F \
	LilycoveCity_PokemonCenter_2F \
	LilycoveCity_UnusedMart \
	LilycoveCity_PokemonTrainerFanClub \
	LilycoveCity_Harbor \
	LilycoveCity_MoveDeletersHouse \
	LilycoveCity_House1 \
	LilycoveCity_House2 \
	LilycoveCity_House3 \
	LilycoveCity_House4 \
	LilycoveCity_DepartmentStore_1F \
	LilycoveCity_DepartmentStore_2F \
	LilycoveCity_DepartmentStore_3F \
	LilycoveCity_DepartmentStore_4F \
	LilycoveCity_DepartmentStore_5F \
	LilycoveCity_DepartmentStoreRooftop \
	LilycoveCity_DepartmentStoreElevator \
	MossdeepCity \
	MossdeepCity_Gym \
	MossdeepCity_House1 \
	MossdeepCity_House2 \
	MossdeepCity_PokemonCenter_1F \
	MossdeepCity_PokemonCenter_2F \
	MossdeepCity_Mart \
	MossdeepCity_House3 \
	MossdeepCity_StevensHouse \
	MossdeepCity_House4 \
	MossdeepCity_SpaceCenter_1F \
	MossdeepCity_SpaceCenter_2F \
	MossdeepCity_GameCorner_1F \
	MossdeepCity_GameCorner_B1F \
	SootopolisCity \
	SootopolisCity_Gym_1F \
	SootopolisCity_Gym_B1F \
	SootopolisCity_PokemonCenter_1F \
	SootopolisCity_PokemonCenter_2F \
	SootopolisCity_Mart \
	SootopolisCity_House1 \
	SootopolisCity_House2 \
	SootopolisCity_House3 \
	SootopolisCity_House4 \
	SootopolisCity_House5 \
	SootopolisCity_House6 \
	SootopolisCity_House7 \
	SootopolisCity_LotadAndSeedotHouse \
	SootopolisCity_MysteryEventsHouse_1F \
	SootopolisCity_MysteryEventsHouse_B1F \
	EverGrandeCity_SidneysRoom \
	EverGrandeCity_PhoebesRoom \
	EverGrandeCity_GlaciasRoom \
	EverGrandeCity_DrakesRoom \
	EverGrandeCity_ChampionsRoom \
	EverGrandeCity_Hall1 \
	EverGrandeCity_Hall2 \
	EverGrandeCity_Hall3 \
	EverGrandeCity_Hall4 \
	EverGrandeCity_Hall5 \
	EverGrandeCity_PokemonLeague_1F \
	EverGrandeCity_HallOfFame \
	EverGrandeCity_PokemonCenter_1F \
	EverGrandeCity_PokemonCenter_2F \
	EverGrandeCity_PokemonLeague_2F \
	EverGrandeCity \
	LittlerootTown
JP_STRUCTURED_MAPS += Route110
JP_STRUCTURED_MAPS += Route111
JP_STRUCTURED_MAPS += Route112
JP_STRUCTURED_MAPS += Route113
JP_STRUCTURED_MAPS += Route114
JP_STRUCTURED_MAPS += Route115
JP_STRUCTURED_MAPS += Route116
JP_STRUCTURED_MAPS += Route117
JP_STRUCTURED_MAPS += Route118
JP_STRUCTURED_MAPS += Route119
JP_STRUCTURED_MAPS += Route120
JP_STRUCTURED_MAPS += Route121
JP_STRUCTURED_MAPS += Route122
JP_STRUCTURED_MAPS += ShoalCave_LowTideEntranceRoom ShoalCave_LowTideInnerRoom ShoalCave_LowTideStairsRoom ShoalCave_LowTideLowerRoom ShoalCave_HighTideEntranceRoom ShoalCave_HighTideInnerRoom NewMauville_Entrance NewMauville_Inside
JP_STRUCTURED_MAPS += AbandonedShip_Deck AbandonedShip_Corridors_1F AbandonedShip_Rooms_1F AbandonedShip_Corridors_B1F \
	AbandonedShip_Rooms_B1F AbandonedShip_Rooms2_B1F AbandonedShip_Underwater1 AbandonedShip_Room_B1F \
	AbandonedShip_Rooms2_1F AbandonedShip_CaptainsOffice AbandonedShip_Underwater2 \
	AbandonedShip_HiddenFloorCorridors AbandonedShip_HiddenFloorRooms
JP_STRUCTURED_MAPS += IslandCave AncientTomb Underwater_SealedChamber \
	SealedChamber_OuterRoom SealedChamber_InnerRoom ScorchedSlab
JP_STRUCTURED_MAPS += CaveOfOrigin_1F CaveOfOrigin_UnusedRubySapphireMap1 \
	CaveOfOrigin_UnusedRubySapphireMap2 CaveOfOrigin_UnusedRubySapphireMap3
JP_STRUCTURED_MAPS += AquaHideout_UnusedRubyMap1 AquaHideout_UnusedRubyMap2 AquaHideout_UnusedRubyMap3
JP_STRUCTURED_MAPS += SkyPillar_Entrance SkyPillar_Outside SkyPillar_1F SkyPillar_2F SkyPillar_3F SkyPillar_4F
JP_STRUCTURED_MAPS += ShoalCave_LowTideIceRoom
JP_STRUCTURED_MAPS += SkyPillar_5F SkyPillar_Top
JP_STRUCTURED_MAPS += MagmaHideout_1F MagmaHideout_2F_1R MagmaHideout_2F_2R MagmaHideout_3F_1R \
	MagmaHideout_3F_2R MagmaHideout_4F MagmaHideout_3F_3R MagmaHideout_2F_3R
JP_STRUCTURED_MAPS += MirageTower_1F MirageTower_2F MirageTower_3F MirageTower_4F
JP_STRUCTURED_MAPS += DesertUnderpass
JP_STRUCTURED_MAPS += ArtisanCave_B1F ArtisanCave_1F
JP_STRUCTURED_MAPS += Underwater_MarineCave MarineCave_Entrance MarineCave_End
JP_STRUCTURED_MAPS += TerraCave_Entrance TerraCave_End
JP_STRUCTURED_MAPS += AlteringCave
JP_STRUCTURED_MAPS += MeteorFalls_StevensCave
JP_STRUCTURED_MAPS += SecretBase_RedCave1 SecretBase_BrownCave1 SecretBase_BlueCave1 SecretBase_YellowCave1 SecretBase_Tree1 SecretBase_Shrub1 \
	SecretBase_RedCave2 SecretBase_BrownCave2 SecretBase_BlueCave2 SecretBase_YellowCave2 SecretBase_Tree2 SecretBase_Shrub2 \
	SecretBase_RedCave3 SecretBase_BrownCave3 SecretBase_BlueCave3 SecretBase_YellowCave3 SecretBase_Tree3 SecretBase_Shrub3 \
	SecretBase_RedCave4 SecretBase_BrownCave4 SecretBase_BlueCave4 SecretBase_YellowCave4 SecretBase_Tree4 SecretBase_Shrub4
JP_STRUCTURED_MAPS += BattleColosseum_2P TradeCenter RecordCorner BattleColosseum_4P
# Contest Hall's alternate layouts share ContestHall_MapEvents. Keep their
# empty, map.json-generated events.inc stubs tracked; data/map_events.s emits
# the aggregate once, and the empty stubs add no ROM data.
JP_STRUCTURED_MAPS += ContestHall ContestHallBeauty ContestHallCool ContestHallCute ContestHallSmart ContestHallTough \
	UnusedContestHall1 UnusedContestHall2 UnusedContestHall3 UnusedContestHall4 UnusedContestHall5 UnusedContestHall6
JP_STRUCTURED_MAPS += InsideOfTruck
JP_STRUCTURED_MAPS += SSTidalCorridor SSTidalLowerDeck SSTidalRooms
JP_STRUCTURED_MAPS += BattlePyramidSquare01 BattlePyramidSquare02 BattlePyramidSquare03 BattlePyramidSquare04 \
	BattlePyramidSquare05 BattlePyramidSquare06 BattlePyramidSquare07 BattlePyramidSquare08 \
	BattlePyramidSquare09 BattlePyramidSquare10 BattlePyramidSquare11 BattlePyramidSquare12 \
	BattlePyramidSquare13 BattlePyramidSquare14 BattlePyramidSquare15 BattlePyramidSquare16
JP_STRUCTURED_MAPS += UnionRoom
JP_STRUCTURED_MAPS += SafariZone_Northwest SafariZone_North SafariZone_Southwest SafariZone_South
JP_STRUCTURED_MAPS += BattleFrontier_OutsideWest BattleFrontier_BattleTowerLobby BattleFrontier_BattleTowerElevator \
	BattleFrontier_BattleTowerCorridor BattleFrontier_BattleTowerBattleRoom
JP_STRUCTURED_MAPS += SouthernIsland_Exterior SouthernIsland_Interior
JP_STRUCTURED_MAPS += SafariZone_RestHouse SafariZone_Northeast SafariZone_Southeast
JP_STRUCTURED_MAPS += BattleFrontier_OutsideEast BattleFrontier_BattleTowerMultiPartnerRoom \
	BattleFrontier_BattleTowerMultiCorridor BattleFrontier_BattleTowerMultiBattleRoom
JP_STRUCTURED_MAPS += BattleFrontier_BattleDomeLobby BattleFrontier_BattleDomeCorridor \
	BattleFrontier_BattleDomePreBattleRoom BattleFrontier_BattleDomeBattleRoom
JP_STRUCTURED_MAPS += BattleFrontier_BattlePalaceLobby BattleFrontier_BattlePalaceCorridor \
	BattleFrontier_BattlePalaceBattleRoom
JP_STRUCTURED_MAPS += BattleFrontier_BattlePyramidLobby BattleFrontier_BattlePyramidFloor \
	BattleFrontier_BattlePyramidTop
JP_STRUCTURED_MAPS += BattleFrontier_BattleArenaLobby BattleFrontier_BattleArenaCorridor \
	BattleFrontier_BattleArenaBattleRoom
JP_STRUCTURED_MAPS += BattleFrontier_BattleFactoryLobby BattleFrontier_BattleFactoryPreBattleRoom \
	BattleFrontier_BattleFactoryBattleRoom BattleFrontier_BattlePikeLobby \
	BattleFrontier_BattlePikeCorridor BattleFrontier_BattlePikeThreePathRoom \
	BattleFrontier_BattlePikeRoomNormal BattleFrontier_BattlePikeRoomFinal \
	BattleFrontier_BattlePikeRoomWildMons BattleFrontier_RankingHall \
	BattleFrontier_Lounge1 BattleFrontier_ExchangeServiceCorner BattleFrontier_Lounge2 \
	BattleFrontier_Lounge3 BattleFrontier_Lounge4 BattleFrontier_ScottsHouse \
	BattleFrontier_Lounge5 BattleFrontier_Lounge6 BattleFrontier_Lounge7 \
	BattleFrontier_ReceptionGate BattleFrontier_Lounge8 BattleFrontier_Lounge9 \
	BattleFrontier_PokemonCenter_1F BattleFrontier_PokemonCenter_2F BattleFrontier_Mart
JP_STRUCTURED_MAPS += FarawayIsland_Entrance FarawayIsland_Interior BirthIsland_Exterior BirthIsland_Harbor
JP_STRUCTURED_MAPS += TrainerHill_Entrance TrainerHill_1F TrainerHill_2F TrainerHill_3F TrainerHill_4F TrainerHill_Roof TrainerHill_Elevator
JP_STRUCTURED_MAPS += NavelRock_Exterior NavelRock_Harbor NavelRock_Entrance NavelRock_B1F NavelRock_Fork \
	NavelRock_Up1 NavelRock_Up2 NavelRock_Up3 NavelRock_Up4 NavelRock_Top \
	NavelRock_Down01 NavelRock_Down02 NavelRock_Down03 NavelRock_Down04 NavelRock_Down05 \
	NavelRock_Down06 NavelRock_Down07 NavelRock_Down08 NavelRock_Down09 NavelRock_Down10 \
	NavelRock_Down11 NavelRock_Bottom
JP_STRUCTURED_MAPS += Route104_Prototype Route104_PrototypePrettyPetalFlowerShop
JP_STRUCTURED_MAPS += Route109_SeashoreHouse
JP_STRUCTURED_MAPS += Route110_TrickHouseEntrance Route110_TrickHouseEnd Route110_TrickHouseCorridor \
	Route110_TrickHousePuzzle1 Route110_TrickHousePuzzle2 Route110_TrickHousePuzzle3 \
	Route110_TrickHousePuzzle4 Route110_TrickHousePuzzle5 Route110_TrickHousePuzzle6 \
	Route110_TrickHousePuzzle7 Route110_TrickHousePuzzle8
JP_STRUCTURED_MAPS += Route110_SeasideCyclingRoadSouthEntrance Route110_SeasideCyclingRoadNorthEntrance
JP_STRUCTURED_MAPS += Route113_GlassWorkshop
JP_STRUCTURED_MAPS += Route123_BerryMastersHouse
JP_STRUCTURED_MAPS += Route119_WeatherInstitute_1F Route119_WeatherInstitute_2F Route119_House
JP_STRUCTURED_MAPS += Route124_DivingTreasureHuntersHouse
JP_STRUCTURED_MAP_EVENTS := $(JP_STRUCTURED_MAPS:%=data/maps/%/events.inc)

$(JP_STRUCTURED_MAP_EVENTS): data/maps/%/events.inc: data/maps/%/map.json | tools
	$(MAPJSON) events emerald $< $(@D)

# Match pokeemerald's aggregate map hierarchy. These four files are generated
# together from canonical group order; data/maps.s consumes headers, groups,
# and connections while data/map_events.s consumes events.
JP_MAP_GROUP_AGGREGATES := data/maps/connections.inc data/maps/events.inc data/maps/groups.inc data/maps/headers.inc

$(JP_MAP_GROUP_AGGREGATES) &: data/maps/map_groups.json | tools
	$(MAPJSON) groups emerald $< data/maps include/constants

# These maps also own local headers and connections. The JP layout table is
# still centralized, so the local generator directly references its existing
# gMapLayout_* labels while keeping canonical sources beside each map.json.
JP_STRUCTURED_MAP_METADATA_MAPS := CaveOfOrigin_B1F VictoryRoad_1F VictoryRoad_B1F VictoryRoad_B2F Underwater_Route124 Underwater_Route126 \
	Underwater_Route127 Underwater_Route128 Underwater_Route129 \
	Underwater_Route105 Underwater_Route125
JP_STRUCTURED_MAP_METADATA_MAPS += ShoalCave_LowTideEntranceRoom ShoalCave_LowTideInnerRoom ShoalCave_LowTideStairsRoom ShoalCave_LowTideLowerRoom ShoalCave_HighTideEntranceRoom ShoalCave_HighTideInnerRoom NewMauville_Entrance NewMauville_Inside
JP_STRUCTURED_MAP_METADATA_MAPS += AbandonedShip_Deck AbandonedShip_Corridors_1F AbandonedShip_Rooms_1F AbandonedShip_Corridors_B1F \
	AbandonedShip_Rooms_B1F AbandonedShip_Rooms2_B1F AbandonedShip_Underwater1 AbandonedShip_Room_B1F \
	AbandonedShip_Rooms2_1F AbandonedShip_CaptainsOffice AbandonedShip_Underwater2 \
	AbandonedShip_HiddenFloorCorridors AbandonedShip_HiddenFloorRooms
JP_STRUCTURED_MAP_METADATA_MAPS += IslandCave AncientTomb Underwater_Route134 Underwater_SealedChamber \
	SealedChamber_OuterRoom SealedChamber_InnerRoom ScorchedSlab
JP_STRUCTURED_MAP_METADATA_MAPS += PetalburgCity SlateportCity MauvilleCity RustboroCity FortreeCity \
	LilycoveCity MossdeepCity SootopolisCity EverGrandeCity
JP_STRUCTURED_MAP_METADATA_MAPS += LittlerootTown OldaleTown DewfordTown LavaridgeTown FallarborTown \
	VerdanturfTown PacifidlogTown
JP_STRUCTURED_MAP_METADATA_MAPS += Route101 Route102 Route103 Route104 Route105 Route106 Route107 Route108 \
	Route109 Route110
JP_STRUCTURED_MAP_METADATA_MAPS += Route111 Route112 Route113 Route114 Route115 Route116 Route117 Route118 \
	Route119 Route120
JP_STRUCTURED_MAP_METADATA_MAPS += Route121 Route122 Route123 Route124 Route125 Route126 Route127 Route128
JP_STRUCTURED_MAP_METADATA_MAPS += Route129 Route130 Route131 Route132 Route133 Route134
JP_STRUCTURED_MAP_METADATA_MAPS += LittlerootTown_BrendansHouse_1F LittlerootTown_BrendansHouse_2F \
	LittlerootTown_MaysHouse_1F LittlerootTown_MaysHouse_2F LittlerootTown_ProfessorBirchsLab
JP_STRUCTURED_MAP_METADATA_MAPS += OldaleTown_House1 OldaleTown_House2 OldaleTown_PokemonCenter_1F \
	OldaleTown_PokemonCenter_2F OldaleTown_Mart
JP_STRUCTURED_MAP_METADATA_MAPS += DewfordTown_House1 DewfordTown_PokemonCenter_1F DewfordTown_PokemonCenter_2F \
	DewfordTown_Gym DewfordTown_Hall DewfordTown_House2
JP_STRUCTURED_MAP_METADATA_MAPS += LavaridgeTown_HerbShop LavaridgeTown_Gym_1F LavaridgeTown_Gym_B1F \
	LavaridgeTown_House LavaridgeTown_Mart LavaridgeTown_PokemonCenter_1F LavaridgeTown_PokemonCenter_2F
JP_STRUCTURED_MAP_METADATA_MAPS += FallarborTown_Mart FallarborTown_BattleTentLobby FallarborTown_BattleTentCorridor \
	FallarborTown_BattleTentBattleRoom FallarborTown_PokemonCenter_1F FallarborTown_PokemonCenter_2F \
	FallarborTown_CozmosHouse FallarborTown_MoveRelearnersHouse
JP_STRUCTURED_MAP_METADATA_MAPS += VerdanturfTown_BattleTentLobby VerdanturfTown_BattleTentCorridor \
	VerdanturfTown_BattleTentBattleRoom VerdanturfTown_Mart VerdanturfTown_PokemonCenter_1F \
	VerdanturfTown_PokemonCenter_2F VerdanturfTown_WandasHouse VerdanturfTown_FriendshipRatersHouse \
	VerdanturfTown_House
JP_STRUCTURED_MAP_METADATA_MAPS += PacifidlogTown_PokemonCenter_1F PacifidlogTown_PokemonCenter_2F \
	PacifidlogTown_House1 PacifidlogTown_House2 PacifidlogTown_House3 PacifidlogTown_House4 \
	PacifidlogTown_House5
JP_STRUCTURED_MAP_METADATA_MAPS += PetalburgCity_WallysHouse PetalburgCity_Gym PetalburgCity_House1 \
	PetalburgCity_House2 PetalburgCity_PokemonCenter_1F PetalburgCity_PokemonCenter_2F \
	PetalburgCity_Mart
JP_STRUCTURED_MAP_METADATA_MAPS += SlateportCity_SternsShipyard_1F SlateportCity_SternsShipyard_2F \
	SlateportCity_BattleTentLobby SlateportCity_BattleTentCorridor SlateportCity_BattleTentBattleRoom \
	SlateportCity_NameRatersHouse SlateportCity_PokemonFanClub SlateportCity_OceanicMuseum_1F \
	SlateportCity_OceanicMuseum_2F SlateportCity_Harbor SlateportCity_House \
	SlateportCity_PokemonCenter_1F SlateportCity_PokemonCenter_2F SlateportCity_Mart
JP_STRUCTURED_MAP_METADATA_MAPS += MauvilleCity_Gym MauvilleCity_BikeShop MauvilleCity_House1 \
	MauvilleCity_GameCorner MauvilleCity_House2 MauvilleCity_PokemonCenter_1F \
	MauvilleCity_PokemonCenter_2F MauvilleCity_Mart
JP_STRUCTURED_MAP_METADATA_MAPS += RustboroCity_DevonCorp_1F RustboroCity_DevonCorp_2F \
	RustboroCity_DevonCorp_3F RustboroCity_Gym RustboroCity_PokemonSchool \
	RustboroCity_PokemonCenter_1F RustboroCity_PokemonCenter_2F RustboroCity_Mart \
	RustboroCity_Flat1_1F RustboroCity_Flat1_2F RustboroCity_House1 \
	RustboroCity_CuttersHouse RustboroCity_House2 RustboroCity_Flat2_1F \
	RustboroCity_Flat2_2F RustboroCity_Flat2_3F RustboroCity_House3
JP_STRUCTURED_MAP_METADATA_MAPS += FortreeCity_House1 FortreeCity_Gym \
	FortreeCity_PokemonCenter_1F FortreeCity_PokemonCenter_2F FortreeCity_Mart \
	FortreeCity_House2 FortreeCity_House3 FortreeCity_House4 FortreeCity_House5 \
	FortreeCity_DecorationShop
JP_STRUCTURED_MAP_METADATA_MAPS += LilycoveCity_CoveLilyMotel_1F LilycoveCity_CoveLilyMotel_2F \
	LilycoveCity_LilycoveMuseum_1F LilycoveCity_LilycoveMuseum_2F \
	LilycoveCity_ContestLobby LilycoveCity_ContestHall LilycoveCity_PokemonCenter_1F \
	LilycoveCity_PokemonCenter_2F LilycoveCity_UnusedMart \
	LilycoveCity_PokemonTrainerFanClub LilycoveCity_Harbor LilycoveCity_MoveDeletersHouse \
	LilycoveCity_House1 LilycoveCity_House2 LilycoveCity_House3 LilycoveCity_House4 \
	LilycoveCity_DepartmentStore_1F LilycoveCity_DepartmentStore_2F \
	LilycoveCity_DepartmentStore_3F LilycoveCity_DepartmentStore_4F \
	LilycoveCity_DepartmentStore_5F LilycoveCity_DepartmentStoreRooftop \
	LilycoveCity_DepartmentStoreElevator
JP_STRUCTURED_MAP_METADATA_MAPS += MossdeepCity_Gym MossdeepCity_House1 MossdeepCity_House2 \
	MossdeepCity_PokemonCenter_1F MossdeepCity_PokemonCenter_2F MossdeepCity_Mart \
	MossdeepCity_House3 MossdeepCity_StevensHouse MossdeepCity_House4 \
	MossdeepCity_SpaceCenter_1F MossdeepCity_SpaceCenter_2F \
	MossdeepCity_GameCorner_1F MossdeepCity_GameCorner_B1F
JP_STRUCTURED_MAP_METADATA_MAPS += SootopolisCity_Gym_1F SootopolisCity_Gym_B1F \
	SootopolisCity_PokemonCenter_1F SootopolisCity_PokemonCenter_2F SootopolisCity_Mart \
	SootopolisCity_House1 SootopolisCity_House2 SootopolisCity_House3 SootopolisCity_House4 \
	SootopolisCity_House5 SootopolisCity_House6 SootopolisCity_House7 \
	SootopolisCity_LotadAndSeedotHouse SootopolisCity_MysteryEventsHouse_1F \
	SootopolisCity_MysteryEventsHouse_B1F
JP_STRUCTURED_MAP_METADATA_MAPS += EverGrandeCity_SidneysRoom EverGrandeCity_PhoebesRoom \
	EverGrandeCity_GlaciasRoom EverGrandeCity_DrakesRoom EverGrandeCity_ChampionsRoom \
	EverGrandeCity_Hall1 EverGrandeCity_Hall2 EverGrandeCity_Hall3 EverGrandeCity_Hall4 \
	EverGrandeCity_Hall5 EverGrandeCity_PokemonLeague_1F EverGrandeCity_HallOfFame \
	EverGrandeCity_PokemonCenter_1F EverGrandeCity_PokemonCenter_2F \
	EverGrandeCity_PokemonLeague_2F
JP_STRUCTURED_MAP_METADATA_MAPS += Route104_MrBrineysHouse Route104_PrettyPetalFlowerShop
JP_STRUCTURED_MAP_METADATA_MAPS += Route111_WinstrateFamilysHouse Route111_OldLadysRestStop
JP_STRUCTURED_MAP_METADATA_MAPS += Route112_CableCarStation MtChimney_CableCarStation
JP_STRUCTURED_MAP_METADATA_MAPS += Route114_FossilManiacsHouse Route114_FossilManiacsTunnel \
	Route114_LanettesHouse
JP_STRUCTURED_MAP_METADATA_MAPS += Route116_TunnelersRestHouse
JP_STRUCTURED_MAP_METADATA_MAPS += Route117_PokemonDayCare
JP_STRUCTURED_MAP_METADATA_MAPS += Route121_SafariZoneEntrance
JP_STRUCTURED_MAP_METADATA_MAPS += MeteorFalls_1F_1R MeteorFalls_1F_2R MeteorFalls_B1F_1R \
	MeteorFalls_B1F_2R
JP_STRUCTURED_MAP_METADATA_MAPS += RusturfTunnel
JP_STRUCTURED_MAP_METADATA_MAPS += Underwater_SootopolisCity
JP_STRUCTURED_MAP_METADATA_MAPS += DesertRuins
JP_STRUCTURED_MAP_METADATA_MAPS += GraniteCave_1F GraniteCave_B1F GraniteCave_B2F \
	GraniteCave_StevensRoom
JP_STRUCTURED_MAP_METADATA_MAPS += PetalburgWoods
JP_STRUCTURED_MAP_METADATA_MAPS += MtChimney JaggedPass FieryPath
JP_STRUCTURED_MAP_METADATA_MAPS += MtPyre_1F MtPyre_2F MtPyre_3F MtPyre_4F MtPyre_5F \
	MtPyre_6F MtPyre_Exterior MtPyre_Summit
JP_STRUCTURED_MAP_METADATA_MAPS += AquaHideout_1F AquaHideout_B1F AquaHideout_B2F
JP_STRUCTURED_MAP_METADATA_MAPS += Underwater_SeafloorCavern SeafloorCavern_Entrance \
	SeafloorCavern_Room1 SeafloorCavern_Room2 SeafloorCavern_Room3 SeafloorCavern_Room4
JP_STRUCTURED_MAP_METADATA_MAPS += SeafloorCavern_Room5 SeafloorCavern_Room6 \
	SeafloorCavern_Room7 SeafloorCavern_Room8 SeafloorCavern_Room9
JP_STRUCTURED_MAP_METADATA_MAPS += CaveOfOrigin_Entrance CaveOfOrigin_1F \
	CaveOfOrigin_UnusedRubySapphireMap1 CaveOfOrigin_UnusedRubySapphireMap2 \
	CaveOfOrigin_UnusedRubySapphireMap3
JP_STRUCTURED_MAP_METADATA_MAPS += AquaHideout_UnusedRubyMap1 AquaHideout_UnusedRubyMap2 \
	AquaHideout_UnusedRubyMap3
JP_STRUCTURED_MAP_METADATA_MAPS += SkyPillar_Entrance SkyPillar_Outside SkyPillar_1F \
	SkyPillar_2F SkyPillar_3F SkyPillar_4F
JP_STRUCTURED_MAP_METADATA_MAPS += ShoalCave_LowTideIceRoom
JP_STRUCTURED_MAP_METADATA_MAPS += SkyPillar_5F SkyPillar_Top
JP_STRUCTURED_MAP_METADATA_MAPS += MagmaHideout_1F MagmaHideout_2F_1R MagmaHideout_2F_2R \
	MagmaHideout_3F_1R MagmaHideout_3F_2R MagmaHideout_4F MagmaHideout_3F_3R \
	MagmaHideout_2F_3R
JP_STRUCTURED_MAP_METADATA_MAPS += MirageTower_1F MirageTower_2F MirageTower_3F MirageTower_4F
JP_STRUCTURED_MAP_METADATA_MAPS += DesertUnderpass
JP_STRUCTURED_MAP_METADATA_MAPS += ArtisanCave_B1F ArtisanCave_1F
JP_STRUCTURED_MAP_METADATA_MAPS += Underwater_MarineCave MarineCave_Entrance MarineCave_End
JP_STRUCTURED_MAP_METADATA_MAPS += TerraCave_Entrance TerraCave_End
JP_STRUCTURED_MAP_METADATA_MAPS += AlteringCave
JP_STRUCTURED_MAP_METADATA_MAPS += MeteorFalls_StevensCave
JP_STRUCTURED_MAP_METADATA_MAPS += SecretBase_RedCave1 SecretBase_BrownCave1 SecretBase_BlueCave1 SecretBase_YellowCave1 SecretBase_Tree1 SecretBase_Shrub1 \
	SecretBase_RedCave2 SecretBase_BrownCave2 SecretBase_BlueCave2 SecretBase_YellowCave2 SecretBase_Tree2 SecretBase_Shrub2 \
	SecretBase_RedCave3 SecretBase_BrownCave3 SecretBase_BlueCave3 SecretBase_YellowCave3 SecretBase_Tree3 SecretBase_Shrub3 \
	SecretBase_RedCave4 SecretBase_BrownCave4 SecretBase_BlueCave4 SecretBase_YellowCave4 SecretBase_Tree4 SecretBase_Shrub4
JP_STRUCTURED_MAP_METADATA_MAPS += BattleColosseum_2P TradeCenter RecordCorner BattleColosseum_4P
JP_STRUCTURED_MAP_METADATA_MAPS += ContestHall UnusedContestHall1 UnusedContestHall2 UnusedContestHall3 UnusedContestHall4 UnusedContestHall5 UnusedContestHall6 \
	ContestHallBeauty ContestHallTough ContestHallCool ContestHallSmart ContestHallCute
JP_STRUCTURED_MAP_METADATA_MAPS += InsideOfTruck
JP_STRUCTURED_MAP_METADATA_MAPS += SSTidalCorridor SSTidalLowerDeck SSTidalRooms
JP_STRUCTURED_MAP_METADATA_MAPS += BattlePyramidSquare01 BattlePyramidSquare02 BattlePyramidSquare03 BattlePyramidSquare04 \
	BattlePyramidSquare05 BattlePyramidSquare06 BattlePyramidSquare07 BattlePyramidSquare08 \
	BattlePyramidSquare09 BattlePyramidSquare10 BattlePyramidSquare11 BattlePyramidSquare12 \
	BattlePyramidSquare13 BattlePyramidSquare14 BattlePyramidSquare15 BattlePyramidSquare16
JP_STRUCTURED_MAP_METADATA_MAPS += UnionRoom
JP_STRUCTURED_MAP_METADATA_MAPS += SafariZone_Northwest SafariZone_North SafariZone_Southwest SafariZone_South
JP_STRUCTURED_MAP_METADATA_MAPS += BattleFrontier_OutsideWest BattleFrontier_BattleTowerLobby BattleFrontier_BattleTowerElevator \
	BattleFrontier_BattleTowerCorridor BattleFrontier_BattleTowerBattleRoom
JP_STRUCTURED_MAP_METADATA_MAPS += SouthernIsland_Exterior SouthernIsland_Interior
JP_STRUCTURED_MAP_METADATA_MAPS += SafariZone_RestHouse SafariZone_Northeast SafariZone_Southeast
JP_STRUCTURED_MAP_METADATA_MAPS += BattleFrontier_OutsideEast BattleFrontier_BattleTowerMultiPartnerRoom \
	BattleFrontier_BattleTowerMultiCorridor BattleFrontier_BattleTowerMultiBattleRoom
JP_STRUCTURED_MAP_METADATA_MAPS += BattleFrontier_BattleDomeLobby BattleFrontier_BattleDomeCorridor \
	BattleFrontier_BattleDomePreBattleRoom BattleFrontier_BattleDomeBattleRoom
JP_STRUCTURED_MAP_METADATA_MAPS += BattleFrontier_BattlePalaceLobby BattleFrontier_BattlePalaceCorridor \
	BattleFrontier_BattlePalaceBattleRoom
JP_STRUCTURED_MAP_METADATA_MAPS += BattleFrontier_BattlePyramidLobby BattleFrontier_BattlePyramidFloor \
	BattleFrontier_BattlePyramidTop
JP_STRUCTURED_MAP_METADATA_MAPS += BattleFrontier_BattleArenaLobby BattleFrontier_BattleArenaCorridor \
	BattleFrontier_BattleArenaBattleRoom
JP_STRUCTURED_MAP_METADATA_MAPS += BattleFrontier_BattleFactoryLobby BattleFrontier_BattleFactoryPreBattleRoom \
	BattleFrontier_BattleFactoryBattleRoom BattleFrontier_BattlePikeLobby \
	BattleFrontier_BattlePikeCorridor BattleFrontier_BattlePikeThreePathRoom \
	BattleFrontier_BattlePikeRoomNormal BattleFrontier_BattlePikeRoomFinal \
	BattleFrontier_BattlePikeRoomWildMons BattleFrontier_RankingHall \
	BattleFrontier_Lounge1 BattleFrontier_ExchangeServiceCorner BattleFrontier_Lounge2 \
	BattleFrontier_Lounge3 BattleFrontier_Lounge4 BattleFrontier_ScottsHouse \
	BattleFrontier_Lounge5 BattleFrontier_Lounge6 BattleFrontier_Lounge7 \
	BattleFrontier_ReceptionGate BattleFrontier_Lounge8 BattleFrontier_Lounge9 \
	BattleFrontier_PokemonCenter_1F BattleFrontier_PokemonCenter_2F BattleFrontier_Mart
JP_STRUCTURED_MAP_METADATA_MAPS += FarawayIsland_Entrance FarawayIsland_Interior BirthIsland_Exterior BirthIsland_Harbor
JP_STRUCTURED_MAP_METADATA_MAPS += TrainerHill_Entrance TrainerHill_1F TrainerHill_2F TrainerHill_3F TrainerHill_4F TrainerHill_Roof TrainerHill_Elevator
JP_STRUCTURED_MAP_METADATA_MAPS += NavelRock_Exterior NavelRock_Harbor NavelRock_Entrance NavelRock_B1F NavelRock_Fork \
	NavelRock_Up1 NavelRock_Up2 NavelRock_Up3 NavelRock_Up4 NavelRock_Top \
	NavelRock_Down01 NavelRock_Down02 NavelRock_Down03 NavelRock_Down04 NavelRock_Down05 \
	NavelRock_Down06 NavelRock_Down07 NavelRock_Down08 NavelRock_Down09 NavelRock_Down10 \
	NavelRock_Down11 NavelRock_Bottom
JP_STRUCTURED_MAP_METADATA_MAPS += Route104_Prototype Route104_PrototypePrettyPetalFlowerShop
JP_STRUCTURED_MAP_METADATA_MAPS += Route109_SeashoreHouse
JP_STRUCTURED_MAP_METADATA_MAPS += Route110_TrickHouseEntrance Route110_TrickHouseEnd Route110_TrickHouseCorridor \
	Route110_TrickHousePuzzle1 Route110_TrickHousePuzzle2 Route110_TrickHousePuzzle3 \
	Route110_TrickHousePuzzle4 Route110_TrickHousePuzzle5 Route110_TrickHousePuzzle6 \
	Route110_TrickHousePuzzle7 Route110_TrickHousePuzzle8
JP_STRUCTURED_MAP_METADATA_MAPS += Route110_SeasideCyclingRoadSouthEntrance Route110_SeasideCyclingRoadNorthEntrance
JP_STRUCTURED_MAP_METADATA_MAPS += Route113_GlassWorkshop
JP_STRUCTURED_MAP_METADATA_MAPS += Route123_BerryMastersHouse
JP_STRUCTURED_MAP_METADATA_MAPS += Route119_WeatherInstitute_1F Route119_WeatherInstitute_2F Route119_House
JP_STRUCTURED_MAP_METADATA_MAPS += Route124_DivingTreasureHuntersHouse
JP_STRUCTURED_MAP_HEADERS := $(JP_STRUCTURED_MAP_METADATA_MAPS:%=data/maps/%/header.inc)
JP_STRUCTURED_MAP_CONNECTIONS := $(JP_STRUCTURED_MAP_METADATA_MAPS:%=data/maps/%/connections.inc)
JP_STRUCTURED_MAP_METADATA := $(JP_STRUCTURED_MAP_HEADERS) $(JP_STRUCTURED_MAP_CONNECTIONS)

data/maps/%/header.inc data/maps/%/connections.inc &: data/maps/%/map.json tools/jp_map_metadata.py
	python3 tools/jp_map_metadata.py $< $(@D)

# Keep generated map metadata on its actual aggregate so changed map.json
# files cannot race their generated inputs during parallel assembly.
$(OBJ_DIR)/data/maps.o: $(JP_STRUCTURED_MAP_METADATA) $(JP_MAP_GROUP_AGGREGATES)
$(OBJ_DIR)/data/map_events.o: data/maps/events.inc $(JP_STRUCTURED_MAP_EVENTS)
data/layouts/layouts.inc data/layouts/layouts_table.inc include/constants/layouts.h &: data/layouts/layouts.json tools/jp_generate_layouts.py tools/mapjson/mapjson
	python3 tools/jp_generate_layouts.py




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

$(C_BUILDDIR)/contest_effect.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -ffunction-sections
$(C_BUILDDIR)/pokemon_storage_system.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -ffunction-sections
$(C_BUILDDIR)/party_menu.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -ffunction-sections


$(C_BUILDDIR)/slot_machine.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -ffunction-sections


$(C_BUILDDIR)/librfu_intr.o: CC1 := tools/agbcc/bin/agbcc_arm
$(C_BUILDDIR)/librfu_intr.o: CFLAGS := -O2 -mthumb-interwork -quiet


$(C_BUILDDIR)/battle_transition.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -ffunction-sections

$(C_BUILDDIR)/mystery_event_script.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -ffunction-sections



$(C_BUILDDIR)/battle_message.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -ffunction-sections
$(C_BUILDDIR)/cable_car.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -ffunction-sections
$(C_BUILDDIR)/palette_util.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -ffunction-sections
$(C_BUILDDIR)/battle_anim_effects_3.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -ffunction-sections
$(C_BUILDDIR)/battle_anim_effects_2.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -ffunction-sections
$(C_BUILDDIR)/battle_anim_ghost.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -ffunction-sections


$(C_BUILDDIR)/starter_choose.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -ffunction-sections

$(C_BUILDDIR)/title_screen.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -ffunction-sections
$(C_BUILDDIR)/battle_tv.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -ffunction-sections
$(C_BUILDDIR)/tv.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -ffunction-sections


$(C_BUILDDIR)/mirage_tower.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -ffunction-sections

$(C_BUILDDIR)/match_call.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -ffunction-sections


$(C_BUILDDIR)/bike.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -ffunction-sections




$(C_BUILDDIR)/battle_setup.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -ffunction-sections

$(C_BUILDDIR)/trainer_see.o: CFLAGS := -mthumb-interwork -O2 -fhex-asm -ffunction-sections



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


SONG_SUBDIR := sound/songs/midi
SONG_SRCS := $(wildcard $(SONG_SUBDIR)/*.s)
SONG_OBJS := $(patsubst $(SONG_SUBDIR)/%.s,$(OBJ_DIR)/sound/songs/midi/%.o,$(SONG_SRCS))

DATA_ASM_SUBDIR := data
DATA_ASM_SRCS := $(wildcard $(DATA_ASM_SUBDIR)/*.s)
DATA_OBJS := $(patsubst $(DATA_ASM_SUBDIR)/%.s,$(OBJ_DIR)/data/%.o,$(DATA_ASM_SRCS))

OBJFILE := $(AS_OBJS) $(C_ASM_OBJS) $(C_OBJECTS) $(SONG_OBJS) $(DATA_OBJS)
OBJFILE_REL := $(patsubst $(OBJ_DIR)/%,%,$(OBJFILE))
NAME := pokeemerald_jp
ROM := $(NAME).gba
ELF := $(NAME).elf
TITLE := POKEMON EMER
GAMECODE := BPEJ

.PHONY: all compare clean check-map-script-owners check-map-json-events

all: $(ROM)

check-map-script-owners:
	python3 tools/audit_map_script_owners.py --strict

check-map-json-events:
	python3 tools/audit_map_event_generation.py

compare: $(ROM)
	$(SHA1SUM) rom_jp.sha1

clean: clean-tools
	rm -rf build $(ROM) $(ELF)
	rm -f $(JP_MAP_GROUP_AGGREGATES)
	rm -f $(JP_STRUCTURED_MAP_EVENTS)
	rm -f $(JP_GENERATED_WILD_ENCOUNTER_HEADERS)
	rm -f $(JP_GENERATED_HEAL_LOCATION_HEADERS)
	rm -f $(JP_GENERATED_REGION_MAP_HEADERS)
	rm -f $(JP_SLOT_MACHINE_INTERMEDIATES)
	rm -f $(JP_MON_MARKINGS_ASSETS)
	rm -f $(JP_USE_POKEBLOCK_ASSETS) $(JP_USE_POKEBLOCK_INTERMEDIATES)
	rm -f $(JP_FLDEFF_MISC_ASSETS)
	rm -f $(JP_BATTLE_ANIM_FAMILY_ASSETS) $(JP_BATTLE_ANIM_FAMILY_INTERMEDIATES)
	rm -f $(JP_EVOLUTION_SCENE_ASSETS) $(JP_EVOLUTION_SCENE_INTERMEDIATES) $(JP_EVOLUTION_SPARKLE_ASSETS) $(JP_EVOLUTION_SPARKLE_INTERMEDIATES)
	rm -f $(JP_BATTLE_ENTRY_ASSETS) $(JP_BATTLE_ENTRY_INTERMEDIATES)
	rm -f $(JP_BATTLE_ANIM_REMAINING_ASSETS) $(JP_BATTLE_ANIM_REMAINING_INTERMEDIATES)
	rm -f $(JP_CONTEST_ASSETS) $(JP_CONTEST_INTERMEDIATES)
	rm -f $(JP_ITEM_ICON_ASSETS) $(JP_ITEM_ICON_INTERMEDIATES)
	rm -f $(JP_ROULETTE_ASSETS) $(JP_ROULETTE_INTERMEDIATES)
	rm -f $(JP_MAIL_ASSETS) $(JP_MAIL_INTERMEDIATES)
	rm -f $(JP_ANIM_MON_FRONT_PIC_ASSETS) $(JP_ANIM_MON_FRONT_PIC_INTERMEDIATES)
	rm -f $(JP_TRAINER_GRAPHICS_ASSETS) $(JP_TRAINER_GRAPHICS_INTERMEDIATES)
	rm -f $(JP_DIRECT_SOUND_ASSETS)
	rm -f $(JP_QUESTION_MARK_AND_OLD_CHARMAP_ASSETS) $(JP_QUESTION_MARK_AND_OLD_CHARMAP_INTERMEDIATES)
	# Keep cleanup commands within the host shell argument limit.
	rm -f $(filter %/front.png.4bpp.lz,$(JP_POKEMON_STILL_ASSETS)) $(patsubst %.lz,%,$(filter %/front.png.4bpp.lz,$(JP_POKEMON_STILL_ASSETS)))
	rm -f $(filter %/back.png.4bpp.lz,$(JP_POKEMON_STILL_ASSETS)) $(patsubst %.lz,%,$(filter %/back.png.4bpp.lz,$(JP_POKEMON_STILL_ASSETS)))
	rm -f $(filter %/normal.pal.gbapal.lz,$(JP_POKEMON_STILL_ASSETS)) $(patsubst %.lz,%,$(filter %/normal.pal.gbapal.lz,$(JP_POKEMON_STILL_ASSETS)))
	rm -f $(filter %/shiny.pal.gbapal.lz,$(JP_POKEMON_STILL_ASSETS)) $(patsubst %.lz,%,$(filter %/shiny.pal.gbapal.lz,$(JP_POKEMON_STILL_ASSETS)))
	rm -f $(filter %.1bpp graphics/pokemon/castform/%,$(JP_POKEMON_STILL_ASSETS)) $(filter graphics/pokemon/castform/%,$(JP_POKEMON_STILL_INTERMEDIATES))
	rm -f $(JP_CONTEST_RESULTS_ASSETS)
	rm -f $(JP_FRONTIER_UI_ASSETS) $(JP_FRONTIER_UI_INTERMEDIATES)

# All build artifacts wait for the host-tool chain, so a fresh checkout can
# safely use `make -j` without racing the C/asset rules against tool builds.
$(OBJFILE) $(ELF) $(ROM): | tools
$(OBJFILE): | include/constants/region_map_sections.h

# Match pokeemerald's generic LZ77 asset rule; generated dependencies
# track the resources required by each source file.
%.lz: % | tools
	$(GFX) $< $@


%.4bpp: %.png | tools
	$(GFX) $< $@

graphics/easy_chat/%.png.4bpp: graphics/easy_chat/%.png | tools
	$(GFX) $< $@

graphics/easy_chat/%.png.gbapal: graphics/easy_chat/%.png | tools
	$(GFX) $< $@

graphics/easy_chat/%.pal.gbapal: graphics/easy_chat/%.pal | tools
	$(GFX) $< $@

graphics/rotating_gates/%.png.4bpp: graphics/rotating_gates/%.png | tools
	$(GFX) $< $@

graphics/battle_frontier/factory_screen/%.png.4bpp: graphics/battle_frontier/factory_screen/%.png | tools
	$(GFX) $< $@


graphics/cave_transition/%.png.4bpp: graphics/cave_transition/%.png | tools
	$(GFX) $< $@

graphics/cave_transition/%.pal.gbapal: graphics/cave_transition/%.pal | tools
	$(GFX) $< $@

graphics/battle_frontier/factory_screen/%.pal.gbapal: graphics/battle_frontier/factory_screen/%.pal | tools
	$(GFX) $< $@

graphics/field_effects/pics/%.png.4bpp: graphics/field_effects/pics/%.png | tools
	$(GFX) $< $@

graphics/field_effects/palettes/%.pal.gbapal: graphics/field_effects/palettes/%.pal | tools
	$(GFX) $< $@

graphics/field_effects/pics/%.png_mwidth_2__mheight_1.4bpp: graphics/field_effects/pics/%.png | tools
	$(GFX) $< $@ -mwidth 2 -mheight 1

graphics/field_effects/pics/%.png_mwidth_2__mheight_2.4bpp: graphics/field_effects/pics/%.png | tools
	$(GFX) $< $@ -mwidth 2 -mheight 2

graphics/field_effects/pics/%.png_mwidth_2__mheight_4.4bpp: graphics/field_effects/pics/%.png | tools
	$(GFX) $< $@ -mwidth 2 -mheight 4

graphics/field_effects/pics/%.png_mwidth_4__mheight_4.4bpp: graphics/field_effects/pics/%.png | tools
	$(GFX) $< $@ -mwidth 4 -mheight 4

graphics/object_events/pics/%.png.4bpp: graphics/object_events/pics/%.png | tools
	$(GFX) $< $@

graphics/object_events/palettes/%.pal.gbapal: graphics/object_events/palettes/%.pal | tools
	$(GFX) $< $@

graphics/object_events/pics/pokemon/%.png_mwidth_2__mheight_4.4bpp: graphics/object_events/pics/pokemon/%.png | tools
	$(GFX) $< $@ -mwidth 2 -mheight 4

graphics/object_events/pics/pokemon/%.png_mwidth_4__mheight_4.4bpp: graphics/object_events/pics/pokemon/%.png | tools
	$(GFX) $< $@ -mwidth 4 -mheight 4

graphics/object_events/pics/people/%.png_mwidth_2__mheight_4.4bpp: graphics/object_events/pics/people/%.png | tools
	$(GFX) $< $@ -mwidth 2 -mheight 4

graphics/object_events/pics/people/%.png_mwidth_4__mheight_4.4bpp: graphics/object_events/pics/people/%.png | tools
	$(GFX) $< $@ -mwidth 4 -mheight 4

graphics/object_events/pics/berry_trees/%.png_mwidth_2__mheight_2.4bpp: graphics/object_events/pics/berry_trees/%.png | tools
	$(GFX) $< $@ -mwidth 2 -mheight 2

graphics/object_events/pics/berry_trees/%.png_mwidth_2__mheight_4.4bpp: graphics/object_events/pics/berry_trees/%.png | tools
	$(GFX) $< $@ -mwidth 2 -mheight 4


%.gbapal: %.pal | tools
	$(GFX) $< $@

%.gbapal: %.png | tools
	$(GFX) $< $@

graphics/interface/%.pal.gbapal: graphics/interface/%.pal | tools
	$(GFX) $< $@

graphics/interface/%.png.4bpp: graphics/interface/%.png | tools
	$(GFX) $< $@

graphics/interface/%.png.gbapal: graphics/interface/%.png | tools
	$(GFX) $< $@

# Keep the JP Egg Hatch graphics reproducible from tracked PNG/PAL inputs.



# Keep Evolution Sparkle graphics reproducible from the tracked PNG input.


# Keep Match Call UI graphics reproducible from tracked PNG inputs.


# Keep the Pokedex caught-ball graphic reproducible from its tracked PNG input.



$(ROM): $(ELF)
	$(OBJCOPY) -O binary $< $@

$(ELF): %.elf: $(OBJFILE) ld_script_jp.txt sym_ewram_jp.txt sym_iwram_jp.txt
	cd $(OBJ_DIR) && ../../$(LD) -T ../../ld_script_jp.txt -Map ../../$*.map -o ../../$@ $(OBJFILE_REL) -L ../../tools/agbcc/lib -lgcc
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


$(OBJ_DIR)/sound/songs/midi/%.o: $(SONG_SUBDIR)/%.s Makefile
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) --MD $(@:.o=.d) -o $@ $<




ASM_DEPFILES := $(AS_OBJS:.o=.d) $(C_ASM_OBJS:.o=.d) $(SONG_OBJS:.o=.d)
-include $(wildcard $(ASM_DEPFILES))

$(C_BUILDDIR)/pokenav_region_map.d: include/constants/region_map_sections.h


$(C_BUILDDIR)/field_specials.d: include/constants/heal_locations.h


$(C_BUILDDIR)/pokenav_conditions_gfx_tail.o: CPPFLAGS += -DPOKENAV_CONDITIONS_GFX_TAIL




$(C_BUILDDIR)/graphics.o: src/data/graphics/rayquaza_scene.h src/data/graphics/berries.h src/data/graphics/pokeballs.h graphics/summary_screen/effect_battle.bin graphics/summary_screen/effect_contest.bin graphics/summary_screen/effect_cancel.bin graphics/battle_anims/sprites/flying_dirt.png.4bpp.lz graphics/battle_anims/sprites/flying_dirt.png.gbapal.lz graphics/battle_anims/backgrounds/sandstorm_brew.bin.lz graphics/battle_anims/backgrounds/sandstorm_brew.png.4bpp.lz graphics/battle_anims/sprites/metal_sound_waves.png.4bpp.lz graphics/battle_anims/sprites/metal_sound_waves.png.gbapal.lz graphics/battle_anims/backgrounds/ice.png.4bpp.lz graphics/battle_anims/backgrounds/ice.png.gbapal.lz graphics/battle_anims/backgrounds/ice.bin.lz graphics/battle_anims/sprites/icicle_spear.png.4bpp.lz graphics/battle_anims/sprites/icicle_spear.png.gbapal.lz graphics/contest/nextturn.png.4bpp.lz graphics/contest/nextturn_numbers.png.4bpp graphics/contest/nextturn_random.png.4bpp graphics/contest/applause.png.4bpp.lz graphics/contest/applause_meter.png.4bpp graphics/contest/nextturn.png.gbapal graphics/battle_anims/unused/unknown_1.bin graphics/battle_anims/unused/unknown_2.bin graphics/battle_anims/unused/unknown_3.bin graphics/battle_anims/sprites/splash.png.4bpp.lz graphics/battle_anims/sprites/splash.png.gbapal.lz graphics/battle_anims/sprites/sweat_bead.png.4bpp.lz graphics/battle_anims/sprites/pokeblock.png.4bpp.lz graphics/battle_anims/sprites/pokeblock.png.gbapal.lz graphics/battle_anims/sprites/gem_1.png.4bpp.lz graphics/battle_anims/sprites/gem_2.png.4bpp.lz graphics/battle_anims/sprites/gem_3.png.4bpp.lz graphics/battle_anims/sprites/gem_1.png.gbapal.lz graphics/battle_anims/backgrounds/in_air.png.4bpp.lz graphics/battle_anims/backgrounds/in_air.png.gbapal.lz graphics/battle_anims/backgrounds/in_air.bin.lz graphics/battle_anims/sprites/protect.png.4bpp.lz graphics/battle_anims/sprites/protect.png.gbapal.lz graphics/battle_anims/backgrounds/water_muddy.pal.gbapal.lz graphics/pokemon/egg/icon.png.4bpp graphics/battle_anims/backgrounds/ghost.png.4bpp.lz graphics/battle_anims/backgrounds/ghost.png.gbapal.lz graphics/battle_anims/backgrounds/ghost.bin.lz graphics/battle_anims/sprites/whip_hit.pal.gbapal.lz graphics/battle_anims/backgrounds/solarbeam.pal.gbapal.lz graphics/battle_anims/backgrounds/solarbeam.bin.lz graphics/battle_anims/backgrounds/cosmic.png.gbapal.lz graphics/battle_anims/backgrounds/cosmic.png.4bpp.lz graphics/battle_anims/backgrounds/cosmic.bin.lz graphics/battle_anims/sprites/slam_hit_2.png.gbapal.lz graphics/battle_anims/sprites/slam_hit_2.png.4bpp.lz graphics/battle_anims/backgrounds/fog.bin.lz graphics/battle_anims/sprites/weather_ball.png.gbapal.lz graphics/battle_anims/sprites/weather_ball.png.4bpp.lz graphics/battle_anims/backgrounds/scary_face_player.bin.lz graphics/battle_anims/backgrounds/scary_face_opponent.bin.lz graphics/battle_anims/backgrounds/scary_face_contest.bin.lz graphics/battle_anims/sprites/hail.png.4bpp.lz graphics/battle_anims/sprites/hail.png.gbapal.lz graphics/battle_anims/sprites/green_spike.png.4bpp.lz graphics/battle_anims/sprites/green_spike.png.gbapal.lz graphics/battle_anims/sprites/white_circle_of_light.pal.gbapal.lz graphics/battle_anims/sprites/glowy_blue_orb.pal.gbapal.lz graphics/battle_anims/sprites/recycle.png.4bpp.lz graphics/battle_anims/sprites/recycle.png.gbapal.lz graphics/battle_anims/sprites/red_particles.png.4bpp.lz graphics/battle_anims/sprites/red_particles.png.gbapal.lz graphics/battle_anims/sprites/dirt_mound.png.4bpp.lz graphics/battle_anims/sprites/dirt_mound.png.gbapal.lz graphics/battle_anims/backgrounds/fissure.png.4bpp.lz graphics/battle_anims/backgrounds/fissure.png.gbapal.lz graphics/battle_anims/backgrounds/fissure.bin.lz graphics/battle_anims/sprites/bird.png.4bpp.lz graphics/battle_anims/sprites/bird.png.gbapal.lz graphics/battle_anims/sprites/cross_impact.png.4bpp.lz graphics/battle_anims/sprites/cross_impact.png.gbapal.lz graphics/battle_anims/backgrounds/water.png.4bpp.lz graphics/battle_anims/backgrounds/water.png.gbapal.lz graphics/battle_anims/backgrounds/water_opponent.bin.lz graphics/battle_anims/backgrounds/water_player.bin.lz graphics/battle_anims/backgrounds/water_contest.bin.lz graphics/battle_anims/sprites/slash_2.pal.gbapal.lz graphics/battle_anims/sprites/white_shadow.png.4bpp.lz graphics/battle_anims/sprites/white_shadow.png.gbapal.lz $(wildcard graphics/bag/* graphics/berries/* graphics/pokeblock/* graphics/pokenav/*.lz graphics/pokenav/*.gbapal graphics/pokenav/left_headers/*.lz graphics/pokenav/left_headers/*.gbapal graphics/unused/cherry.* graphics/unused/jp/menu_specialized/* graphics/pokemon/icon_palettes/*.gbapal)















$(C_BUILDDIR)/trade.d: src/data/trade.h






# Encode the JP-only unused task-overflow text while preserving the module code.

# JP fixed-width default names in strings.c use _()/__() charmap literals.




$(C_BUILDDIR)/pokemon_storage_system.o: graphics_file_rules.mk src/data/wallpapers.h include/constants/moves.h include/constants/maps.h include/constants/map_groups.h














# Ordinary data assembly follows the same preprocessing and dependency
# pipeline as pokeemerald. Source discovery supplies the object inventory.
DATA_DEPFILES := $(DATA_OBJS:.o=.d)

$(OBJ_DIR)/data/%.o: $(DATA_ASM_SUBDIR)/%.s Makefile charmap.txt $(PREPROC)
	@mkdir -p $(dir $@)
	@set -o pipefail; $(PREPROC) $< charmap.txt | $(CPP) $(CPPFLAGS) - | $(PREPROC) -ie $< charmap.txt | $(AS) $(ASFLAGS) -o $@ -

$(OBJ_DIR)/data/%.d: $(DATA_ASM_SUBDIR)/%.s Makefile | tools
	@mkdir -p $(dir $@)
	$(SCANINC) -M $@ -I include -I "" $<

# Generate the complete JSON-derived include graph before scanning it.
# scaninc cannot discover nested includes that do not exist yet.
$(DATA_DEPFILES): | $(JP_MAP_GROUP_AGGREGATES) $(JP_STRUCTURED_MAP_METADATA) \
	$(JP_STRUCTURED_MAP_EVENTS) $(JP_GENERATED_WILD_ENCOUNTER_HEADERS) \
	$(JP_GENERATED_HEAL_LOCATION_HEADERS) $(JP_GENERATED_REGION_MAP_HEADERS) \
	data/layouts/layouts.inc data/layouts/layouts_table.inc include/constants/layouts.h

ifeq ($(filter clean clean-tools,$(MAKECMDGOALS)),)
-include $(filter-out $(MAKEFILE_LIST),$(DATA_DEPFILES))
endif

JP_SLOT_MACHINE_INTERMEDIATES := $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_pikachu.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_machine.png.4bpp \
    $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_gfx.4bpp


JP_MON_MARKINGS_MENU_ASSETS := graphics/interface/mon_markings_menu.png.gbapal \
    graphics/interface/mon_markings_menu.png.4bpp
JP_MON_MARKINGS_COMBO_ASSETS := graphics/interface/mon_markings.png.gbapal \
    graphics/interface/mon_markings.png.4bpp
JP_MON_MARKINGS_ASSETS := $(JP_MON_MARKINGS_MENU_ASSETS) $(JP_MON_MARKINGS_COMBO_ASSETS)

$(C_BUILDDIR)/graphics.o: $(JP_MON_MARKINGS_MENU_ASSETS)

JP_USE_POKEBLOCK_ASSETS := graphics/pokeblock/use_screen/updown.png.gbapal \
    graphics/pokeblock/use_screen/updown.png.4bpp \
    graphics/pokeblock/use_screen/condition.png.4bpp.lz \
    graphics/pokeblock/use_screen/condition.png.gbapal \
    graphics/pokeblock/use_screen/mon_frame.png.4bpp \
    graphics/pokeblock/use_screen/mon_frame.bin.lz \
    graphics/pokeblock/use_screen/graph.png.gbapal \
    graphics/pokeblock/use_screen/graph.png.4bpp.lz \
    graphics/pokeblock/use_screen/graph.bin.lz \
    graphics/pokeblock/use_screen/nature.pal.gbapal \
    graphics/pokeblock/use_screen/graph_data.bin.lz
JP_USE_POKEBLOCK_INTERMEDIATES := graphics/pokeblock/use_screen/condition.png.4bpp \
    graphics/pokeblock/use_screen/graph.png.4bpp

graphics/pokeblock/use_screen/%.png.4bpp: graphics/pokeblock/use_screen/%.png | tools
	$(GFX) $< $@

graphics/pokeblock/use_screen/%.png.gbapal: graphics/pokeblock/use_screen/%.png | tools
	$(GFX) $< $@

# The native JP graph contains 125 tiles, rather than the US 208-tile image.
graphics/pokeblock/use_screen/graph.png.4bpp: graphics/pokeblock/use_screen/graph.png | tools
	$(GFX) $< $@ -num_tiles 125

graphics/pokeblock/use_screen/nature.pal.gbapal: graphics/pokeblock/use_screen/nature.pal | tools
	$(GFX) $< $@

$(C_BUILDDIR)/graphics.o: $(JP_USE_POKEBLOCK_ASSETS)
$(C_BUILDDIR)/use_pokeblock.o: $(JP_USE_POKEBLOCK_ASSETS) graphics/pokeblock/use_screen/mon_frame_pal.bin


$(C_BUILDDIR)/mon_markings.o: src/mon_markings.c charmap.txt $(JP_MON_MARKINGS_COMBO_ASSETS)



include audio_rules.mk
include graphics_file_rules.mk

JP_MON_ICON_GFX := graphics/pokemon/abra/icon.png.4bpp \
	graphics/pokemon/absol/icon.png.4bpp \
	graphics/pokemon/aerodactyl/icon.png.4bpp \
	graphics/pokemon/aggron/icon.png.4bpp \
	graphics/pokemon/aipom/icon.png.4bpp \
	graphics/pokemon/alakazam/icon.png.4bpp \
	graphics/pokemon/altaria/icon.png.4bpp \
	graphics/pokemon/ampharos/icon.png.4bpp \
	graphics/pokemon/anorith/icon.png.4bpp \
	graphics/pokemon/arbok/icon.png.4bpp \
	graphics/pokemon/arcanine/icon.png.4bpp \
	graphics/pokemon/ariados/icon.png.4bpp \
	graphics/pokemon/armaldo/icon.png.4bpp \
	graphics/pokemon/aron/icon.png.4bpp \
	graphics/pokemon/articuno/icon.png.4bpp \
	graphics/pokemon/azumarill/icon.png.4bpp \
	graphics/pokemon/azurill/icon.png.4bpp \
	graphics/pokemon/bagon/icon.png.4bpp \
	graphics/pokemon/baltoy/icon.png.4bpp \
	graphics/pokemon/banette/icon.png.4bpp \
	graphics/pokemon/barboach/icon.png.4bpp \
	graphics/pokemon/bayleef/icon.png.4bpp \
	graphics/pokemon/beautifly/icon.png.4bpp \
	graphics/pokemon/beedrill/icon.png.4bpp \
	graphics/pokemon/beldum/icon.png.4bpp \
	graphics/pokemon/bellossom/icon.png.4bpp \
	graphics/pokemon/bellsprout/icon.png.4bpp \
	graphics/pokemon/blastoise/icon.png.4bpp \
	graphics/pokemon/blaziken/icon.png.4bpp \
	graphics/pokemon/blissey/icon.png.4bpp \
	graphics/pokemon/breloom/icon.png.4bpp \
	graphics/pokemon/bulbasaur/icon.png.4bpp \
	graphics/pokemon/butterfree/icon.png.4bpp \
	graphics/pokemon/cacnea/icon.png.4bpp \
	graphics/pokemon/cacturne/icon.png.4bpp \
	graphics/pokemon/camerupt/icon.png.4bpp \
	graphics/pokemon/carvanha/icon.png.4bpp \
	graphics/pokemon/cascoon/icon.png.4bpp \
	graphics/pokemon/castform/icon.png.4bpp \
	graphics/pokemon/caterpie/icon.png.4bpp \
	graphics/pokemon/celebi/icon.png.4bpp \
	graphics/pokemon/chansey/icon.png.4bpp \
	graphics/pokemon/charizard/icon.png.4bpp \
	graphics/pokemon/charmander/icon.png.4bpp \
	graphics/pokemon/charmeleon/icon.png.4bpp \
	graphics/pokemon/chikorita/icon.png.4bpp \
	graphics/pokemon/chimecho/icon.png.4bpp \
	graphics/pokemon/chinchou/icon.png.4bpp \
	graphics/pokemon/clamperl/icon.png.4bpp \
	graphics/pokemon/claydol/icon.png.4bpp \
	graphics/pokemon/clefable/icon.png.4bpp \
	graphics/pokemon/clefairy/icon.png.4bpp \
	graphics/pokemon/cleffa/icon.png.4bpp \
	graphics/pokemon/cloyster/icon.png.4bpp \
	graphics/pokemon/combusken/icon.png.4bpp \
	graphics/pokemon/corphish/icon.png.4bpp \
	graphics/pokemon/corsola/icon.png.4bpp \
	graphics/pokemon/cradily/icon.png.4bpp \
	graphics/pokemon/crawdaunt/icon.png.4bpp \
	graphics/pokemon/crobat/icon.png.4bpp \
	graphics/pokemon/croconaw/icon.png.4bpp \
	graphics/pokemon/cubone/icon.png.4bpp \
	graphics/pokemon/cyndaquil/icon.png.4bpp \
	graphics/pokemon/delcatty/icon.png.4bpp \
	graphics/pokemon/delibird/icon.png.4bpp \
	graphics/pokemon/deoxys/icon.png.4bpp \
	graphics/pokemon/deoxys/icon_speed.png.4bpp \
	graphics/pokemon/deoxys/icon_speed_wide.png.4bpp \
	graphics/pokemon/dewgong/icon.png.4bpp \
	graphics/pokemon/diglett/icon.png.4bpp \
	graphics/pokemon/ditto/icon.png.4bpp \
	graphics/pokemon/dodrio/icon.png.4bpp \
	graphics/pokemon/doduo/icon.png.4bpp \
	graphics/pokemon/donphan/icon.png.4bpp \
	graphics/pokemon/dragonair/icon.png.4bpp \
	graphics/pokemon/dragonite/icon.png.4bpp \
	graphics/pokemon/dratini/icon.png.4bpp \
	graphics/pokemon/drowzee/icon.png.4bpp \
	graphics/pokemon/dugtrio/icon.png.4bpp \
	graphics/pokemon/dunsparce/icon.png.4bpp \
	graphics/pokemon/dusclops/icon.png.4bpp \
	graphics/pokemon/duskull/icon.png.4bpp \
	graphics/pokemon/dustox/icon.png.4bpp \
	graphics/pokemon/eevee/icon.png.4bpp \
	graphics/pokemon/egg/icon.png.4bpp \
	graphics/pokemon/ekans/icon.png.4bpp \
	graphics/pokemon/electabuzz/icon.png.4bpp \
	graphics/pokemon/electrike/icon.png.4bpp \
	graphics/pokemon/electrode/icon.png.4bpp \
	graphics/pokemon/elekid/icon.png.4bpp \
	graphics/pokemon/entei/icon.png.4bpp \
	graphics/pokemon/espeon/icon.png.4bpp \
	graphics/pokemon/exeggcute/icon.png.4bpp \
	graphics/pokemon/exeggutor/icon.png.4bpp \
	graphics/pokemon/exploud/icon.png.4bpp \
	graphics/pokemon/farfetchd/icon.png.4bpp \
	graphics/pokemon/fearow/icon.png.4bpp \
	graphics/pokemon/feebas/icon.png.4bpp \
	graphics/pokemon/feraligatr/icon.png.4bpp \
	graphics/pokemon/flaaffy/icon.png.4bpp \
	graphics/pokemon/flareon/icon.png.4bpp \
	graphics/pokemon/flygon/icon.png.4bpp \
	graphics/pokemon/forretress/icon.png.4bpp \
	graphics/pokemon/furret/icon.png.4bpp \
	graphics/pokemon/gardevoir/icon.png.4bpp \
	graphics/pokemon/gastly/icon.png.4bpp \
	graphics/pokemon/gengar/icon.png.4bpp \
	graphics/pokemon/geodude/icon.png.4bpp \
	graphics/pokemon/girafarig/icon.png.4bpp \
	graphics/pokemon/glalie/icon.png.4bpp \
	graphics/pokemon/gligar/icon.png.4bpp \
	graphics/pokemon/gloom/icon.png.4bpp \
	graphics/pokemon/golbat/icon.png.4bpp \
	graphics/pokemon/goldeen/icon.png.4bpp \
	graphics/pokemon/golduck/icon.png.4bpp \
	graphics/pokemon/golem/icon.png.4bpp \
	graphics/pokemon/gorebyss/icon.png.4bpp \
	graphics/pokemon/granbull/icon.png.4bpp \
	graphics/pokemon/graveler/icon.png.4bpp \
	graphics/pokemon/grimer/icon.png.4bpp \
	graphics/pokemon/groudon/icon.png.4bpp \
	graphics/pokemon/grovyle/icon.png.4bpp \
	graphics/pokemon/growlithe/icon.png.4bpp \
	graphics/pokemon/grumpig/icon.png.4bpp \
	graphics/pokemon/gulpin/icon.png.4bpp \
	graphics/pokemon/gyarados/icon.png.4bpp \
	graphics/pokemon/hariyama/icon.png.4bpp \
	graphics/pokemon/haunter/icon.png.4bpp \
	graphics/pokemon/heracross/icon.png.4bpp \
	graphics/pokemon/hitmonchan/icon.png.4bpp \
	graphics/pokemon/hitmonlee/icon.png.4bpp \
	graphics/pokemon/hitmontop/icon.png.4bpp \
	graphics/pokemon/ho_oh/icon.png.4bpp \
	graphics/pokemon/hoothoot/icon.png.4bpp \
	graphics/pokemon/hoppip/icon.png.4bpp \
	graphics/pokemon/horsea/icon.png.4bpp \
	graphics/pokemon/houndoom/icon.png.4bpp \
	graphics/pokemon/houndour/icon.png.4bpp \
	graphics/pokemon/huntail/icon.png.4bpp \
	graphics/pokemon/hypno/icon.png.4bpp \
	graphics/pokemon/igglybuff/icon.png.4bpp \
	graphics/pokemon/illumise/icon.png.4bpp \
	graphics/pokemon/ivysaur/icon.png.4bpp \
	graphics/pokemon/jigglypuff/icon.png.4bpp \
	graphics/pokemon/jirachi/icon.png.4bpp \
	graphics/pokemon/jolteon/icon.png.4bpp \
	graphics/pokemon/jumpluff/icon.png.4bpp \
	graphics/pokemon/jynx/icon.png.4bpp \
	graphics/pokemon/kabuto/icon.png.4bpp \
	graphics/pokemon/kabutops/icon.png.4bpp \
	graphics/pokemon/kadabra/icon.png.4bpp \
	graphics/pokemon/kakuna/icon.png.4bpp \
	graphics/pokemon/kangaskhan/icon.png.4bpp \
	graphics/pokemon/kecleon/icon.png.4bpp \
	graphics/pokemon/kingdra/icon.png.4bpp \
	graphics/pokemon/kingler/icon.png.4bpp \
	graphics/pokemon/kirlia/icon.png.4bpp \
	graphics/pokemon/koffing/icon.png.4bpp \
	graphics/pokemon/krabby/icon.png.4bpp \
	graphics/pokemon/kyogre/icon.png.4bpp \
	graphics/pokemon/lairon/icon.png.4bpp \
	graphics/pokemon/lanturn/icon.png.4bpp \
	graphics/pokemon/lapras/icon.png.4bpp \
	graphics/pokemon/larvitar/icon.png.4bpp \
	graphics/pokemon/latias/icon.png.4bpp \
	graphics/pokemon/latios/icon.png.4bpp \
	graphics/pokemon/ledian/icon.png.4bpp \
	graphics/pokemon/ledyba/icon.png.4bpp \
	graphics/pokemon/lickitung/icon.png.4bpp \
	graphics/pokemon/lileep/icon.png.4bpp \
	graphics/pokemon/linoone/icon.png.4bpp \
	graphics/pokemon/lombre/icon.png.4bpp \
	graphics/pokemon/lotad/icon.png.4bpp \
	graphics/pokemon/loudred/icon.png.4bpp \
	graphics/pokemon/ludicolo/icon.png.4bpp \
	graphics/pokemon/lugia/icon.png.4bpp \
	graphics/pokemon/lunatone/icon.png.4bpp \
	graphics/pokemon/luvdisc/icon.png.4bpp \
	graphics/pokemon/machamp/icon.png.4bpp \
	graphics/pokemon/machoke/icon.png.4bpp \
	graphics/pokemon/machop/icon.png.4bpp \
	graphics/pokemon/magby/icon.png.4bpp \
	graphics/pokemon/magcargo/icon.png.4bpp \
	graphics/pokemon/magikarp/icon.png.4bpp \
	graphics/pokemon/magmar/icon.png.4bpp \
	graphics/pokemon/magnemite/icon.png.4bpp \
	graphics/pokemon/magneton/icon.png.4bpp \
	graphics/pokemon/makuhita/icon.png.4bpp \
	graphics/pokemon/manectric/icon.png.4bpp \
	graphics/pokemon/mankey/icon.png.4bpp \
	graphics/pokemon/mantine/icon.png.4bpp \
	graphics/pokemon/mareep/icon.png.4bpp \
	graphics/pokemon/marill/icon.png.4bpp \
	graphics/pokemon/marowak/icon.png.4bpp \
	graphics/pokemon/marshtomp/icon.png.4bpp \
	graphics/pokemon/masquerain/icon.png.4bpp \
	graphics/pokemon/mawile/icon.png.4bpp \
	graphics/pokemon/medicham/icon.png.4bpp \
	graphics/pokemon/meditite/icon.png.4bpp \
	graphics/pokemon/meganium/icon.png.4bpp \
	graphics/pokemon/meowth/icon.png.4bpp \
	graphics/pokemon/metagross/icon.png.4bpp \
	graphics/pokemon/metang/icon.png.4bpp \
	graphics/pokemon/metapod/icon.png.4bpp \
	graphics/pokemon/mew/icon.png.4bpp \
	graphics/pokemon/mewtwo/icon.png.4bpp \
	graphics/pokemon/mightyena/icon.png.4bpp \
	graphics/pokemon/milotic/icon.png.4bpp \
	graphics/pokemon/miltank/icon.png.4bpp \
	graphics/pokemon/minun/icon.png.4bpp \
	graphics/pokemon/misdreavus/icon.png.4bpp \
	graphics/pokemon/moltres/icon.png.4bpp \
	graphics/pokemon/mr_mime/icon.png.4bpp \
	graphics/pokemon/mudkip/icon.png.4bpp \
	graphics/pokemon/muk/icon.png.4bpp \
	graphics/pokemon/murkrow/icon.png.4bpp \
	graphics/pokemon/natu/icon.png.4bpp \
	graphics/pokemon/nidoking/icon.png.4bpp \
	graphics/pokemon/nidoqueen/icon.png.4bpp \
	graphics/pokemon/nidoran_f/icon.png.4bpp \
	graphics/pokemon/nidoran_m/icon.png.4bpp \
	graphics/pokemon/nidorina/icon.png.4bpp \
	graphics/pokemon/nidorino/icon.png.4bpp \
	graphics/pokemon/nincada/icon.png.4bpp \
	graphics/pokemon/ninetales/icon.png.4bpp \
	graphics/pokemon/ninjask/icon.png.4bpp \
	graphics/pokemon/noctowl/icon.png.4bpp \
	graphics/pokemon/nosepass/icon.png.4bpp \
	graphics/pokemon/numel/icon.png.4bpp \
	graphics/pokemon/nuzleaf/icon.png.4bpp \
	graphics/pokemon/octillery/icon.png.4bpp \
	graphics/pokemon/oddish/icon.png.4bpp \
	graphics/pokemon/omanyte/icon.png.4bpp \
	graphics/pokemon/omastar/icon.png.4bpp \
	graphics/pokemon/onix/icon.png.4bpp \
	graphics/pokemon/paras/icon.png.4bpp \
	graphics/pokemon/parasect/icon.png.4bpp \
	graphics/pokemon/pelipper/icon.png.4bpp \
	graphics/pokemon/persian/icon.png.4bpp \
	graphics/pokemon/phanpy/icon.png.4bpp \
	graphics/pokemon/pichu/icon.png.4bpp \
	graphics/pokemon/pidgeot/icon.png.4bpp \
	graphics/pokemon/pidgeotto/icon.png.4bpp \
	graphics/pokemon/pidgey/icon.png.4bpp \
	graphics/pokemon/pikachu/icon.png.4bpp \
	graphics/pokemon/piloswine/icon.png.4bpp \
	graphics/pokemon/pineco/icon.png.4bpp \
	graphics/pokemon/pinsir/icon.png.4bpp \
	graphics/pokemon/plusle/icon.png.4bpp \
	graphics/pokemon/politoed/icon.png.4bpp \
	graphics/pokemon/poliwag/icon.png.4bpp \
	graphics/pokemon/poliwhirl/icon.png.4bpp \
	graphics/pokemon/poliwrath/icon.png.4bpp \
	graphics/pokemon/ponyta/icon.png.4bpp \
	graphics/pokemon/poochyena/icon.png.4bpp \
	graphics/pokemon/porygon/icon.png.4bpp \
	graphics/pokemon/porygon2/icon.png.4bpp \
	graphics/pokemon/primeape/icon.png.4bpp \
	graphics/pokemon/psyduck/icon.png.4bpp \
	graphics/pokemon/pupitar/icon.png.4bpp \
	graphics/pokemon/quagsire/icon.png.4bpp \
	graphics/pokemon/question_mark/icon.png.4bpp \
	graphics/pokemon/quilava/icon.png.4bpp \
	graphics/pokemon/qwilfish/icon.png.4bpp \
	graphics/pokemon/raichu/icon.png.4bpp \
	graphics/pokemon/raikou/icon.png.4bpp \
	graphics/pokemon/ralts/icon.png.4bpp \
	graphics/pokemon/rapidash/icon.png.4bpp \
	graphics/pokemon/raticate/icon.png.4bpp \
	graphics/pokemon/rattata/icon.png.4bpp \
	graphics/pokemon/rayquaza/icon.png.4bpp \
	graphics/pokemon/regice/icon.png.4bpp \
	graphics/pokemon/regirock/icon.png.4bpp \
	graphics/pokemon/registeel/icon.png.4bpp \
	graphics/pokemon/relicanth/icon.png.4bpp \
	graphics/pokemon/remoraid/icon.png.4bpp \
	graphics/pokemon/rhydon/icon.png.4bpp \
	graphics/pokemon/rhyhorn/icon.png.4bpp \
	graphics/pokemon/roselia/icon.png.4bpp \
	graphics/pokemon/sableye/icon.png.4bpp \
	graphics/pokemon/salamence/icon.png.4bpp \
	graphics/pokemon/sandshrew/icon.png.4bpp \
	graphics/pokemon/sandslash/icon.png.4bpp \
	graphics/pokemon/sceptile/icon.png.4bpp \
	graphics/pokemon/scizor/icon.png.4bpp \
	graphics/pokemon/scyther/icon.png.4bpp \
	graphics/pokemon/seadra/icon.png.4bpp \
	graphics/pokemon/seaking/icon.png.4bpp \
	graphics/pokemon/sealeo/icon.png.4bpp \
	graphics/pokemon/seedot/icon.png.4bpp \
	graphics/pokemon/seel/icon.png.4bpp \
	graphics/pokemon/sentret/icon.png.4bpp \
	graphics/pokemon/seviper/icon.png.4bpp \
	graphics/pokemon/sharpedo/icon.png.4bpp \
	graphics/pokemon/shedinja/icon.png.4bpp \
	graphics/pokemon/shelgon/icon.png.4bpp \
	graphics/pokemon/shellder/icon.png.4bpp \
	graphics/pokemon/shiftry/icon.png.4bpp \
	graphics/pokemon/shroomish/icon.png.4bpp \
	graphics/pokemon/shuckle/icon.png.4bpp \
	graphics/pokemon/shuppet/icon.png.4bpp \
	graphics/pokemon/silcoon/icon.png.4bpp \
	graphics/pokemon/skarmory/icon.png.4bpp \
	graphics/pokemon/skiploom/icon.png.4bpp \
	graphics/pokemon/skitty/icon.png.4bpp \
	graphics/pokemon/slaking/icon.png.4bpp \
	graphics/pokemon/slakoth/icon.png.4bpp \
	graphics/pokemon/slowbro/icon.png.4bpp \
	graphics/pokemon/slowking/icon.png.4bpp \
	graphics/pokemon/slowpoke/icon.png.4bpp \
	graphics/pokemon/slugma/icon.png.4bpp \
	graphics/pokemon/smeargle/icon.png.4bpp \
	graphics/pokemon/smoochum/icon.png.4bpp \
	graphics/pokemon/sneasel/icon.png.4bpp \
	graphics/pokemon/snorlax/icon.png.4bpp \
	graphics/pokemon/snorunt/icon.png.4bpp \
	graphics/pokemon/snubbull/icon.png.4bpp \
	graphics/pokemon/solrock/icon.png.4bpp \
	graphics/pokemon/spearow/icon.png.4bpp \
	graphics/pokemon/spheal/icon.png.4bpp \
	graphics/pokemon/spinarak/icon.png.4bpp \
	graphics/pokemon/spinda/icon.png.4bpp \
	graphics/pokemon/spoink/icon.png.4bpp \
	graphics/pokemon/squirtle/icon.png.4bpp \
	graphics/pokemon/stantler/icon.png.4bpp \
	graphics/pokemon/starmie/icon.png.4bpp \
	graphics/pokemon/staryu/icon.png.4bpp \
	graphics/pokemon/steelix/icon.png.4bpp \
	graphics/pokemon/sudowoodo/icon.png.4bpp \
	graphics/pokemon/suicune/icon.png.4bpp \
	graphics/pokemon/sunflora/icon.png.4bpp \
	graphics/pokemon/sunkern/icon.png.4bpp \
	graphics/pokemon/surskit/icon.png.4bpp \
	graphics/pokemon/swablu/icon.png.4bpp \
	graphics/pokemon/swalot/icon.png.4bpp \
	graphics/pokemon/swampert/icon.png.4bpp \
	graphics/pokemon/swellow/icon.png.4bpp \
	graphics/pokemon/swinub/icon.png.4bpp \
	graphics/pokemon/taillow/icon.png.4bpp \
	graphics/pokemon/tangela/icon.png.4bpp \
	graphics/pokemon/tauros/icon.png.4bpp \
	graphics/pokemon/teddiursa/icon.png.4bpp \
	graphics/pokemon/tentacool/icon.png.4bpp \
	graphics/pokemon/tentacruel/icon.png.4bpp \
	graphics/pokemon/togepi/icon.png.4bpp \
	graphics/pokemon/togetic/icon.png.4bpp \
	graphics/pokemon/torchic/icon.png.4bpp \
	graphics/pokemon/torkoal/icon.png.4bpp \
	graphics/pokemon/totodile/icon.png.4bpp \
	graphics/pokemon/trapinch/icon.png.4bpp \
	graphics/pokemon/treecko/icon.png.4bpp \
	graphics/pokemon/tropius/icon.png.4bpp \
	graphics/pokemon/typhlosion/icon.png.4bpp \
	graphics/pokemon/tyranitar/icon.png.4bpp \
	graphics/pokemon/tyrogue/icon.png.4bpp \
	graphics/pokemon/umbreon/icon.png.4bpp \
	graphics/pokemon/unown/a/icon.png.4bpp \
	graphics/pokemon/unown/b/icon.png.4bpp \
	graphics/pokemon/unown/c/icon.png.4bpp \
	graphics/pokemon/unown/d/icon.png.4bpp \
	graphics/pokemon/unown/e/icon.png.4bpp \
	graphics/pokemon/unown/exclamation_mark/icon.png.4bpp \
	graphics/pokemon/unown/f/icon.png.4bpp \
	graphics/pokemon/unown/g/icon.png.4bpp \
	graphics/pokemon/unown/h/icon.png.4bpp \
	graphics/pokemon/unown/i/icon.png.4bpp \
	graphics/pokemon/unown/j/icon.png.4bpp \
	graphics/pokemon/unown/k/icon.png.4bpp \
	graphics/pokemon/unown/l/icon.png.4bpp \
	graphics/pokemon/unown/m/icon.png.4bpp \
	graphics/pokemon/unown/n/icon.png.4bpp \
	graphics/pokemon/unown/o/icon.png.4bpp \
	graphics/pokemon/unown/p/icon.png.4bpp \
	graphics/pokemon/unown/q/icon.png.4bpp \
	graphics/pokemon/unown/question_mark/icon.png.4bpp \
	graphics/pokemon/unown/r/icon.png.4bpp \
	graphics/pokemon/unown/s/icon.png.4bpp \
	graphics/pokemon/unown/t/icon.png.4bpp \
	graphics/pokemon/unown/u/icon.png.4bpp \
	graphics/pokemon/unown/v/icon.png.4bpp \
	graphics/pokemon/unown/w/icon.png.4bpp \
	graphics/pokemon/unown/x/icon.png.4bpp \
	graphics/pokemon/unown/y/icon.png.4bpp \
	graphics/pokemon/unown/z/icon.png.4bpp \
	graphics/pokemon/ursaring/icon.png.4bpp \
	graphics/pokemon/vaporeon/icon.png.4bpp \
	graphics/pokemon/venomoth/icon.png.4bpp \
	graphics/pokemon/venonat/icon.png.4bpp \
	graphics/pokemon/venusaur/icon.png.4bpp \
	graphics/pokemon/vibrava/icon.png.4bpp \
	graphics/pokemon/victreebel/icon.png.4bpp \
	graphics/pokemon/vigoroth/icon.png.4bpp \
	graphics/pokemon/vileplume/icon.png.4bpp \
	graphics/pokemon/volbeat/icon.png.4bpp \
	graphics/pokemon/voltorb/icon.png.4bpp \
	graphics/pokemon/vulpix/icon.png.4bpp \
	graphics/pokemon/wailmer/icon.png.4bpp \
	graphics/pokemon/wailord/icon.png.4bpp \
	graphics/pokemon/walrein/icon.png.4bpp \
	graphics/pokemon/wartortle/icon.png.4bpp \
	graphics/pokemon/weedle/icon.png.4bpp \
	graphics/pokemon/weepinbell/icon.png.4bpp \
	graphics/pokemon/weezing/icon.png.4bpp \
	graphics/pokemon/whiscash/icon.png.4bpp \
	graphics/pokemon/whismur/icon.png.4bpp \
	graphics/pokemon/wigglytuff/icon.png.4bpp \
	graphics/pokemon/wingull/icon.png.4bpp \
	graphics/pokemon/wobbuffet/icon.png.4bpp \
	graphics/pokemon/wooper/icon.png.4bpp \
	graphics/pokemon/wurmple/icon.png.4bpp \
	graphics/pokemon/wynaut/icon.png.4bpp \
	graphics/pokemon/xatu/icon.png.4bpp \
	graphics/pokemon/yanma/icon.png.4bpp \
	graphics/pokemon/zangoose/icon.png.4bpp \
	graphics/pokemon/zapdos/icon.png.4bpp \
	graphics/pokemon/zigzagoon/icon.png.4bpp \
	graphics/pokemon/zubat/icon.png.4bpp

JP_MON_ICON_PALETTES := graphics/pokemon/icon_palettes/icon_palette_0.pal.gbapal \
	graphics/pokemon/icon_palettes/icon_palette_1.pal.gbapal \
	graphics/pokemon/icon_palettes/icon_palette_2.pal.gbapal

JP_MON_ICON_ASSETS := $(JP_MON_ICON_GFX) $(JP_MON_ICON_PALETTES) graphics/pokemon/question_mark/footprint.png.1bpp

$(JP_MON_ICON_GFX): %.png.4bpp: %.png | tools
	$(GFX) $< $@

$(JP_MON_ICON_PALETTES): %.pal.gbapal: %.pal | tools
	$(GFX) $< $@

graphics/pokemon/question_mark/footprint.png.1bpp: graphics/pokemon/question_mark/footprint.png | tools
	$(GFX) $< $@

$(C_BUILDDIR)/graphics.o: src/data/graphics/pokemon.h $(JP_MON_ICON_ASSETS)

clean: clean-mon-icon-assets
.PHONY: clean-mon-icon-assets
clean-mon-icon-assets:
	rm -f $(JP_MON_ICON_ASSETS)

JP_FLDEFF_MISC_ASSETS := graphics/field_effects/pics/secret_power_cave.png_mwidth_2__mheight_2.4bpp \
	graphics/field_effects/palettes/secret_power_cave.pal.gbapal \
	graphics/field_effects/pics/secret_power_shrub.png_mwidth_2__mheight_2.4bpp \
	graphics/field_effects/pics/secret_power_tree.png_mwidth_2__mheight_2.4bpp \
	graphics/field_effects/palettes/secret_power_plant.pal.gbapal \
	graphics/field_effects/pics/sand_pillar/0.png.4bpp \
	graphics/field_effects/pics/sand_pillar/1.png.4bpp \
	graphics/field_effects/pics/sand_pillar/2.png.4bpp \
	graphics/field_effects/pics/record_mix_lights.png_mwidth_4__mheight_1.4bpp \
	graphics/field_effects/palettes/record_mix_lights.pal.gbapal

graphics/field_effects/pics/secret_power_cave.png_mwidth_2__mheight_2.4bpp: graphics/field_effects/pics/secret_power_cave.png | tools
	$(GFX) $< $@ -mwidth 2 -mheight 2

graphics/field_effects/palettes/secret_power_cave.pal.gbapal: graphics/field_effects/palettes/secret_power_cave.pal | tools
	$(GFX) $< $@

graphics/field_effects/pics/secret_power_shrub.png_mwidth_2__mheight_2.4bpp: graphics/field_effects/pics/secret_power_shrub.png | tools
	$(GFX) $< $@ -mwidth 2 -mheight 2

graphics/field_effects/pics/secret_power_tree.png_mwidth_2__mheight_2.4bpp: graphics/field_effects/pics/secret_power_tree.png | tools
	$(GFX) $< $@ -mwidth 2 -mheight 2

graphics/field_effects/palettes/secret_power_plant.pal.gbapal: graphics/field_effects/palettes/secret_power_plant.pal | tools
	$(GFX) $< $@

graphics/field_effects/pics/sand_pillar/0.png.4bpp: graphics/field_effects/pics/sand_pillar/0.png | tools
	$(GFX) $< $@

graphics/field_effects/pics/sand_pillar/1.png.4bpp: graphics/field_effects/pics/sand_pillar/1.png | tools
	$(GFX) $< $@

graphics/field_effects/pics/sand_pillar/2.png.4bpp: graphics/field_effects/pics/sand_pillar/2.png | tools
	$(GFX) $< $@

graphics/field_effects/pics/record_mix_lights.png_mwidth_4__mheight_1.4bpp: graphics/field_effects/pics/record_mix_lights.png | tools
	$(GFX) $< $@ -mwidth 4 -mheight 1

graphics/field_effects/palettes/record_mix_lights.pal.gbapal: graphics/field_effects/palettes/record_mix_lights.pal | tools
	$(GFX) $< $@

$(C_BUILDDIR)/fldeff_misc.o: $(JP_FLDEFF_MISC_ASSETS) include/fldeff_misc.h include/constants/field_effects.h include/event_object_movement.h

JP_BATTLE_ANIM_FAMILY_ASSETS := graphics/interface/blank.png.4bpp.lz \
	graphics/battle_anims/sprites/bubble.png.4bpp.lz \
	graphics/battle_anims/sprites/bone.png.4bpp.lz \
	graphics/battle_anims/sprites/air_wave.png.4bpp.lz \
	graphics/battle_anims/sprites/orb.png.4bpp.lz \
	graphics/battle_anims/sprites/sword.png.4bpp.lz \
	graphics/battle_anims/sprites/seed.png.4bpp.lz \
	graphics/battle_anims/sprites/rain_drops.png.gbapal.lz \
	graphics/battle_anims/sprites/bone.png.gbapal.lz \
	graphics/battle_anims/sprites/air_wave.png.gbapal.lz \
	graphics/battle_anims/sprites/orb.png.gbapal.lz \
	graphics/battle_anims/sprites/sword.png.gbapal.lz \
	graphics/battle_anims/sprites/seed.png.gbapal.lz \
	graphics/battle_anims/sprites/needle.png.4bpp.lz \
	graphics/battle_anims/sprites/needle.png.gbapal.lz \
	graphics/battle_anims/sprites/explosion_6.png.4bpp.lz \
	graphics/battle_anims/sprites/explosion_6.png.gbapal.lz \
	graphics/battle_anims/sprites/pink_orb.png.4bpp.lz \
	graphics/battle_anims/sprites/pink_orb.png.gbapal.lz \
	graphics/battle_anims/sprites/ice_cube.pal.gbapal.lz \
	graphics/battle_anims/sprites/ice_cube.4bpp.lz \
	graphics/battle_anims/sprites/gust.png.4bpp.lz \
	graphics/battle_anims/sprites/gust.png.gbapal.lz \
	graphics/battle_anims/sprites/spark_2.png.4bpp.lz \
	graphics/battle_anims/sprites/spark_2.png.gbapal.lz \
	graphics/battle_anims/sprites/orange.png.4bpp.lz \
	graphics/battle_anims/sprites/orange.png.gbapal.lz \
	graphics/battle_anims/sprites/spikes.png.4bpp.lz \
	graphics/battle_anims/sprites/spikes.png.gbapal.lz \
	graphics/battle_anims/sprites/yellow_ball.png.4bpp.lz \
	graphics/battle_anims/sprites/yellow_ball.png.gbapal.lz \
	graphics/battle_anims/sprites/tied_bag.png.4bpp.lz \
	graphics/battle_anims/sprites/tied_bag.png.gbapal.lz \
	graphics/battle_anims/sprites/black_smoke.png.4bpp.lz \
	graphics/battle_anims/sprites/black_smoke.png.gbapal.lz \
	graphics/battle_anims/sprites/black_ball.png.4bpp.lz \
	graphics/battle_anims/sprites/black_ball.pal.gbapal.lz \
	graphics/battle_anims/sprites/glass.png.gbapal.lz \
	graphics/battle_anims/sprites/glass.png.4bpp.lz \
	graphics/battle_anims/sprites/horn_hit.png.4bpp.lz \
	graphics/battle_anims/sprites/horn_hit.png.gbapal.lz \
	graphics/battle_anims/sprites/blue_shards.png.gbapal.lz \
	graphics/battle_anims/sprites/blue_shards.png.4bpp.lz \
	graphics/battle_anims/unused/music_notes.pal.gbapal.lz \
	graphics/battle_anims/unused/music_notes.png.4bpp.lz \
	graphics/battle_anims/sprites/hit.png.gbapal.lz \
	graphics/battle_anims/sprites/hit.png.4bpp.lz \
	graphics/battle_anims/sprites/hit_2.pal.gbapal.lz \
	graphics/battle_anims/sprites/waving_hand.png.gbapal.lz \
	graphics/battle_anims/sprites/waving_hand.png.4bpp.lz \
	graphics/battle_anims/sprites/closing_eye.png.4bpp.lz \
	graphics/battle_anims/sprites/closing_eye.png.gbapal.lz \
	graphics/battle_anims/sprites/blue_star.png.4bpp.lz \
	graphics/battle_anims/sprites/blue_star.png.gbapal.lz \
	graphics/battle_anims/sprites/bubble_burst.png.gbapal.lz \
	graphics/battle_anims/sprites/bubble_burst.png.4bpp.lz \
	graphics/battle_anims/sprites/hit_duplicate.png.4bpp.lz \
	graphics/battle_anims/sprites/hit_duplicate.png.gbapal.lz \
	graphics/battle_anims/sprites/leer.png.gbapal.lz \
	graphics/battle_anims/sprites/leer.png.4bpp.lz \
	graphics/battle_anims/sprites/blue_burst.png.gbapal.lz \
	graphics/battle_anims/sprites/blue_burst.png.4bpp.lz \
	graphics/battle_anims/sprites/small_ember.png.4bpp.lz \
	graphics/battle_anims/sprites/small_ember.png.gbapal.lz \
	graphics/battle_anims/sprites/gray_smoke.png.4bpp.lz \
	graphics/battle_anims/sprites/gray_smoke.png.gbapal.lz \
	graphics/battle_anims/sprites/fire.png.gbapal.lz \
	graphics/battle_anims/sprites/fire.png.4bpp.lz \
	graphics/battle_anims/sprites/spinning_fire.png.4bpp.lz \
	graphics/battle_anims/sprites/fire_plume.png.4bpp.lz \
	graphics/battle_anims/sprites/lightning_2.png.gbapal.lz \
	graphics/battle_anims/sprites/lightning_2.png.4bpp.lz \
	graphics/battle_anims/sprites/lightning.png.4bpp.lz \
	graphics/battle_anims/unused/spinning_ball.png.4bpp.lz \
	graphics/battle_anims/unused/spinning_ball.png.gbapal.lz \
	graphics/battle_anims/unused/spinning_ball_2.pal.gbapal.lz \
	graphics/unused/obi1.4bpp.lz \
	graphics/unused/obi_palpak1.gbapal.lz \
	graphics/unused/old_pal4.pal.gbapal.lz \
	graphics/unused/obi_palpak3.gbapal.lz \
	graphics/unused/obi2.4bpp.lz \
	graphics/unused/old_battle_interface_tilemap.bin.lz \
	graphics/battle_anims/sprites/claw_slash_2.png.gbapal.lz \
	graphics/battle_anims/sprites/claw_slash.png.gbapal.lz \
	graphics/battle_anims/sprites/claw_slash_2.png.4bpp.lz \
	graphics/battle_anims/sprites/claw_slash.png.4bpp.lz \
	graphics/battle_anims/sprites/scratch_3.png.4bpp.lz \
	graphics/battle_anims/sprites/scratch_2.png.4bpp.lz \
	graphics/battle_anims/sprites/bubble_burst_2.png.4bpp.lz \
	graphics/battle_anims/sprites/bubble_burst_2.png.gbapal.lz \
	graphics/battle_anims/sprites/ice_chunk.png.4bpp.lz \
	graphics/battle_anims/sprites/ice_chunk.png.gbapal.lz \
	graphics/battle_anims/sprites/glass_2.png.gbapal.lz \
	graphics/battle_anims/sprites/glass_2.png.4bpp.lz \
	graphics/battle_anims/sprites/pink_heart_2.png.gbapal.lz \
	graphics/battle_anims/sprites/pink_heart_2.png.4bpp.lz \
	graphics/battle_anims/sprites/sap_drip.png.4bpp.lz \
	graphics/battle_anims/sprites/sap_drip.png.gbapal.lz \
	graphics/battle_anims/sprites/sap_drip_2.pal.gbapal.lz \
	graphics/battle_anims/sprites/sparkle_1.png.4bpp.lz \
	graphics/battle_anims/sprites/sparkle_1.png.gbapal.lz \
	graphics/battle_anims/sprites/sparkle_2.pal.gbapal.lz \
	graphics/battle_anims/sprites/humanoid_foot.png.gbapal.lz \
	graphics/battle_anims/sprites/humanoid_foot.png.4bpp.lz \
	graphics/battle_anims/sprites/monster_foot.png.4bpp.lz \
	graphics/battle_anims/sprites/humanoid_hand.png.4bpp.lz \
	graphics/battle_anims/unused/line_sketch.png.4bpp.lz \
	graphics/battle_anims/unused/line_sketch.png.gbapal.lz \
	graphics/battle_anims/sprites/yellow_unk.png.4bpp.lz \
	graphics/battle_anims/sprites/yellow_unk.png.gbapal.lz \
	graphics/battle_anims/sprites/slam_hit.png.4bpp.lz \
	graphics/battle_anims/sprites/slam_hit.png.gbapal.lz \
	graphics/battle_anims/sprites/red_fist.png.4bpp.lz \
	graphics/battle_anims/sprites/ring.png.4bpp.lz \
	graphics/battle_anims/sprites/ring.png.gbapal.lz \
	graphics/battle_anims/sprites/rocks.png.4bpp.lz \
	graphics/battle_anims/sprites/rocks.png.gbapal.lz \
	graphics/battle_anims/sprites/z.png.4bpp.lz \
	graphics/battle_anims/sprites/z.png.gbapal.lz \
	graphics/battle_anims/sprites/yellow_unk_2.png.4bpp.lz \
	graphics/battle_anims/sprites/yellow_unk_2.png.gbapal.lz \
	graphics/battle_anims/sprites/air_slash.png.4bpp.lz \
	graphics/battle_anims/sprites/air_slash.png.gbapal.lz \
	graphics/battle_anims/sprites/spinning_green_orbs.png.4bpp.lz \
	graphics/battle_anims/sprites/spinning_green_orbs.png.gbapal.lz \
	graphics/battle_anims/sprites/leaf.png.4bpp.lz \
	graphics/battle_anims/sprites/leaf.png.gbapal.lz \
	graphics/battle_anims/unused/metronome_hand_small.png.4bpp.lz \
	graphics/battle_anims/sprites/clapping.png.gbapal.lz \
	graphics/battle_anims/sprites/poison_powder.png.4bpp.lz \
	graphics/battle_anims/sprites/poison_powder.png.gbapal.lz \
	graphics/battle_anims/sprites/brown_triangle.png.4bpp.lz \
	graphics/battle_anims/sprites/brown_triangle.png.gbapal.lz \
	graphics/battle_anims/sprites/sparkle_3.png.4bpp.lz \
	graphics/battle_anims/sprites/sparkle_3.png.gbapal.lz \
	graphics/battle_anims/sprites/sparkle_4.png.4bpp.lz \
	graphics/battle_anims/sprites/music_notes.png.4bpp.lz \
	graphics/battle_anims/sprites/music_notes.png.gbapal.lz \
	graphics/battle_anims/sprites/duck.png.4bpp.lz \
	graphics/battle_anims/sprites/duck.png.gbapal.lz \
	graphics/battle_anims/sprites/alert.png.4bpp.lz \
	graphics/battle_anims/sprites/alert.png.gbapal.lz \
	graphics/battle_anims/sprites/shock_4.png.4bpp.lz \
	graphics/battle_anims/sprites/shock_4.png.gbapal.lz \
	graphics/battle_anims/sprites/shock.png.4bpp.lz \
	graphics/battle_anims/sprites/bell_2.png.4bpp.lz \
	graphics/battle_anims/sprites/bell_2.png.gbapal.lz \
	graphics/battle_anims/sprites/pink_glove.png.4bpp.lz \
	graphics/battle_anims/sprites/pink_glove.png.gbapal.lz \
	graphics/battle_anims/unused/line_sketch_2.png.8bpp.lz \
	graphics/battle_anims/unused/line_sketch_2.pal.gbapal.lz \
	graphics/battle_anims/unused/line_sketch_2.bin.lz \
	graphics/battle_anims/sprites/blue_lines.png.4bpp.lz \
	graphics/battle_anims/sprites/blue_lines.png.gbapal.lz \
	graphics/battle_anims/sprites/impact_3.png.gbapal.lz \
	graphics/battle_anims/sprites/impact_2.png.gbapal.lz \
	graphics/battle_anims/sprites/reticle.png.gbapal.lz \
	graphics/battle_anims/sprites/breath.png.gbapal.lz \
	graphics/battle_anims/sprites/snowball.png.gbapal.lz \
	graphics/battle_anims/sprites/vine.png.gbapal.lz \
	graphics/battle_anims/sprites/sword_2.png.gbapal.lz \
	graphics/battle_anims/sprites/red_tube.png.gbapal.lz \
	graphics/battle_anims/sprites/amnesia.png.gbapal.lz \
	graphics/battle_anims/sprites/string_2.png.gbapal.lz \
	graphics/battle_anims/unused/unknown_4.bin.lz \
	graphics/battle_anims/sprites/pencil_2.png.gbapal.lz \
	graphics/battle_anims/sprites/petal.png.gbapal.lz \
	graphics/battle_anims/sprites/bent_spoon.png.gbapal.lz \
	graphics/battle_anims/sprites/coin.png.gbapal.lz \
	graphics/battle_anims/sprites/cracked_egg.png.gbapal.lz \
	graphics/battle_anims/sprites/fresh_egg.png.gbapal.lz \
	graphics/battle_anims/sprites/impact_3.png.4bpp.lz \
	graphics/battle_anims/sprites/impact_2.png.4bpp.lz \
	graphics/battle_anims/sprites/reticle.png.4bpp.lz \
	graphics/battle_anims/sprites/breath.png.4bpp.lz \
	graphics/battle_anims/sprites/snowball.png.4bpp.lz \
	graphics/battle_anims/sprites/vine.png.4bpp.lz \
	graphics/battle_anims/sprites/sword_2.png.4bpp.lz \
	graphics/battle_anims/sprites/clapping.png.4bpp.lz \
	graphics/battle_anims/sprites/red_tube.png.4bpp.lz \
	graphics/battle_anims/sprites/amnesia.png.4bpp.lz \
	graphics/battle_anims/sprites/string_2.png.4bpp.lz \
	graphics/battle_anims/sprites/pencil_2.png.4bpp.lz \
	graphics/battle_anims/sprites/petal.png.4bpp.lz \
	graphics/battle_anims/sprites/bent_spoon.png.4bpp.lz \
	graphics/battle_anims/sprites/web.png.4bpp.lz \
	graphics/battle_anims/sprites/coin.png.4bpp.lz \
	graphics/battle_anims/sprites/cracked_egg.png.4bpp.lz \
	graphics/battle_anims/sprites/hatched_egg.png.4bpp.lz \
	graphics/battle_anims/sprites/fresh_egg.png.4bpp.lz \
	graphics/battle_anims/sprites/fangs.png.4bpp.lz \
	graphics/battle_anims/sprites/fangs.png.gbapal.lz \
	graphics/battle_anims/sprites/explosion_2.png.4bpp.lz \
	graphics/battle_anims/sprites/explosion_2.png.gbapal.lz \
	graphics/battle_anims/sprites/explosion_3.png.4bpp.lz \
	graphics/battle_anims/sprites/water_droplet.png.4bpp.lz \
	graphics/battle_anims/sprites/water_droplet.png.gbapal.lz \
	graphics/battle_anims/sprites/water_droplet_2.png.4bpp.lz \
	graphics/battle_anims/sprites/seed_2.png.4bpp.lz \
	graphics/battle_anims/sprites/seed_2.png.gbapal.lz \
	graphics/battle_anims/sprites/sprout.png.4bpp.lz \
	graphics/battle_anims/sprites/red_wand.png.4bpp.lz \
	graphics/battle_anims/sprites/red_wand.png.gbapal.lz \
	graphics/battle_anims/sprites/purple_green_unk.png.4bpp.lz \
	graphics/battle_anims/sprites/purple_green_unk.png.gbapal.lz \
	graphics/battle_anims/sprites/water_column.png.4bpp.lz \
	graphics/battle_anims/sprites/water_column.png.gbapal.lz \
	graphics/battle_anims/sprites/mud_unk.png.4bpp.lz \
	graphics/battle_anims/sprites/mud_unk.png.gbapal.lz \
	graphics/unused/blue_frame.bin.lz \
	graphics/unused/redyellowgreen_frame.bin.lz \
	graphics/unused/color_frames.png_num_tiles_353__Wnum_tiles.4bpp.lz \
	graphics/unused/color_frames.png.gbapal.lz \
	graphics/battle_anims/sprites/rain_drops.png.4bpp.lz \
	graphics/battle_anims/unused/water_splash.png.8bpp.lz \
	graphics/battle_anims/unused/water_splash.bin.lz \
	graphics/battle_anims/unused/water_splash.png.gbapal.lz \
	graphics/unused/basic_frame.png.4bpp.lz \
	graphics/unused/basic_frame.png.gbapal.lz \
	graphics/unused/basic_frame.bin.lz \
	graphics/battle_anims/sprites/fury_swipes.png.4bpp.lz \
	graphics/battle_anims/sprites/fury_swipes.png.gbapal.lz \
	graphics/battle_anims/sprites/vine_2.png.4bpp.lz \
	graphics/battle_anims/sprites/vine_2.png.gbapal.lz \
	graphics/battle_anims/sprites/teeth.png.4bpp.lz \
	graphics/battle_anims/sprites/teeth.png.gbapal.lz \
	graphics/battle_anims/sprites/bone_2.png.4bpp.lz \
	graphics/battle_anims/sprites/bone_2.png.gbapal.lz \
	graphics/battle_anims/sprites/white_bag.png.4bpp.lz \
	graphics/battle_anims/sprites/white_bag.png.gbapal.lz \
	graphics/battle_anims/sprites/unknown.png.4bpp.lz \
	graphics/battle_anims/sprites/unknown.png.gbapal.lz \
	graphics/battle_anims/sprites/purple_coral.png.4bpp.lz \
	graphics/battle_anims/sprites/purple_coral.png.gbapal.lz \
	graphics/battle_anims/sprites/purple_droplet.png.4bpp.lz \
	graphics/battle_anims/sprites/shock_2.png.4bpp.lz \
	graphics/battle_anims/sprites/shock_2.png.gbapal.lz \
	graphics/battle_anims/sprites/closing_eye_2.png.4bpp.lz \
	graphics/battle_anims/sprites/closing_eye_2.png.gbapal.lz \
	graphics/battle_anims/sprites/metal_ball.png.4bpp.lz \
	graphics/battle_anims/sprites/metal_ball.png.gbapal.lz \
	graphics/battle_anims/sprites/monster_doll.png.4bpp.lz \
	graphics/battle_anims/sprites/monster_doll.png.gbapal.lz \
	graphics/battle_anims/sprites/whirlwind.png.4bpp.lz \
	graphics/battle_anims/sprites/whirlwind.png.gbapal.lz \
	graphics/battle_anims/sprites/whirlwind_2.png.4bpp.lz \
	graphics/battle_anims/sprites/explosion_4.png.4bpp.lz \
	graphics/battle_anims/sprites/explosion_4.png.gbapal.lz \
	graphics/battle_anims/sprites/explosion_5.png.4bpp.lz \
	graphics/battle_anims/sprites/tongue.png.4bpp.lz \
	graphics/battle_anims/sprites/tongue.png.gbapal.lz \
	graphics/battle_anims/sprites/smoke.png.4bpp.lz \
	graphics/battle_anims/sprites/smoke.png.gbapal.lz \
	graphics/battle_anims/sprites/smoke_2.png.4bpp.lz \
	graphics/battle_anims/sprites/blue_flames.png.4bpp.lz \
	graphics/battle_anims/sprites/blue_flames.png.gbapal.lz \
	graphics/battle_anims/sprites/blue_flames_2.png.4bpp.lz
JP_BATTLE_ANIM_FAMILY_INTERMEDIATES := graphics/battle_anims/sprites/air_slash.png.4bpp \
	graphics/battle_anims/sprites/air_slash.png.gbapal \
	graphics/battle_anims/sprites/air_wave.png.4bpp \
	graphics/battle_anims/sprites/air_wave.png.gbapal \
	graphics/battle_anims/sprites/alert.png.4bpp \
	graphics/battle_anims/sprites/alert.png.gbapal \
	graphics/battle_anims/sprites/amnesia.png.4bpp \
	graphics/battle_anims/sprites/amnesia.png.gbapal \
	graphics/battle_anims/sprites/bell_2.png.4bpp \
	graphics/battle_anims/sprites/bell_2.png.gbapal \
	graphics/battle_anims/sprites/bent_spoon.png.4bpp \
	graphics/battle_anims/sprites/bent_spoon.png.gbapal \
	graphics/battle_anims/sprites/black_ball.pal.gbapal \
	graphics/battle_anims/sprites/black_ball.png.4bpp \
	graphics/battle_anims/sprites/black_smoke.png.4bpp \
	graphics/battle_anims/sprites/black_smoke.png.gbapal \
	graphics/battle_anims/sprites/blue_burst.png.4bpp \
	graphics/battle_anims/sprites/blue_burst.png.gbapal \
	graphics/battle_anims/sprites/blue_flames.png.4bpp \
	graphics/battle_anims/sprites/blue_flames.png.gbapal \
	graphics/battle_anims/sprites/blue_flames_2.png.4bpp \
	graphics/battle_anims/sprites/blue_lines.png.4bpp \
	graphics/battle_anims/sprites/blue_lines.png.gbapal \
	graphics/battle_anims/sprites/blue_shards.png.4bpp \
	graphics/battle_anims/sprites/blue_shards.png.gbapal \
	graphics/battle_anims/sprites/blue_star.png.4bpp \
	graphics/battle_anims/sprites/blue_star.png.gbapal \
	graphics/battle_anims/sprites/bone.png.4bpp \
	graphics/battle_anims/sprites/bone.png.gbapal \
	graphics/battle_anims/sprites/bone_2.png.4bpp \
	graphics/battle_anims/sprites/bone_2.png.gbapal \
	graphics/battle_anims/sprites/breath.png.4bpp \
	graphics/battle_anims/sprites/breath.png.gbapal \
	graphics/battle_anims/sprites/brown_triangle.png.4bpp \
	graphics/battle_anims/sprites/brown_triangle.png.gbapal \
	graphics/battle_anims/sprites/bubble.png.4bpp \
	graphics/battle_anims/sprites/bubble_burst.png.4bpp \
	graphics/battle_anims/sprites/bubble_burst.png.gbapal \
	graphics/battle_anims/sprites/bubble_burst_2.png.4bpp \
	graphics/battle_anims/sprites/bubble_burst_2.png.gbapal \
	graphics/battle_anims/sprites/clapping.png.4bpp \
	graphics/battle_anims/sprites/clapping.png.gbapal \
	graphics/battle_anims/sprites/claw_slash.png.4bpp \
	graphics/battle_anims/sprites/claw_slash.png.gbapal \
	graphics/battle_anims/sprites/claw_slash_2.png.4bpp \
	graphics/battle_anims/sprites/claw_slash_2.png.gbapal \
	graphics/battle_anims/sprites/closing_eye.png.4bpp \
	graphics/battle_anims/sprites/closing_eye.png.gbapal \
	graphics/battle_anims/sprites/closing_eye_2.png.4bpp \
	graphics/battle_anims/sprites/closing_eye_2.png.gbapal \
	graphics/battle_anims/sprites/coin.png.4bpp \
	graphics/battle_anims/sprites/coin.png.gbapal \
	graphics/battle_anims/sprites/cracked_egg.png.4bpp \
	graphics/battle_anims/sprites/cracked_egg.png.gbapal \
	graphics/battle_anims/sprites/duck.png.4bpp \
	graphics/battle_anims/sprites/duck.png.gbapal \
	graphics/battle_anims/sprites/explosion_2.png.4bpp \
	graphics/battle_anims/sprites/explosion_2.png.gbapal \
	graphics/battle_anims/sprites/explosion_3.png.4bpp \
	graphics/battle_anims/sprites/explosion_4.png.4bpp \
	graphics/battle_anims/sprites/explosion_4.png.gbapal \
	graphics/battle_anims/sprites/explosion_5.png.4bpp \
	graphics/battle_anims/sprites/explosion_6.png.4bpp \
	graphics/battle_anims/sprites/explosion_6.png.gbapal \
	graphics/battle_anims/sprites/fangs.png.4bpp \
	graphics/battle_anims/sprites/fangs.png.gbapal \
	graphics/battle_anims/sprites/fire.png.4bpp \
	graphics/battle_anims/sprites/fire.png.gbapal \
	graphics/battle_anims/sprites/fire_plume.png.4bpp \
	graphics/battle_anims/sprites/fresh_egg.png.4bpp \
	graphics/battle_anims/sprites/fresh_egg.png.gbapal \
	graphics/battle_anims/sprites/fury_swipes.png.4bpp \
	graphics/battle_anims/sprites/fury_swipes.png.gbapal \
	graphics/battle_anims/sprites/glass.png.4bpp \
	graphics/battle_anims/sprites/glass.png.gbapal \
	graphics/battle_anims/sprites/glass_2.png.4bpp \
	graphics/battle_anims/sprites/glass_2.png.gbapal \
	graphics/battle_anims/sprites/gray_smoke.png.4bpp \
	graphics/battle_anims/sprites/gray_smoke.png.gbapal \
	graphics/battle_anims/sprites/gust.png.4bpp \
	graphics/battle_anims/sprites/gust.png.gbapal \
	graphics/battle_anims/sprites/hatched_egg.png.4bpp \
	graphics/battle_anims/sprites/hit.png.4bpp \
	graphics/battle_anims/sprites/hit.png.gbapal \
	graphics/battle_anims/sprites/hit_2.pal.gbapal \
	graphics/battle_anims/sprites/hit_duplicate.png.4bpp \
	graphics/battle_anims/sprites/hit_duplicate.png.gbapal \
	graphics/battle_anims/sprites/horn_hit.png.4bpp \
	graphics/battle_anims/sprites/horn_hit.png.gbapal \
	graphics/battle_anims/sprites/humanoid_foot.png.4bpp \
	graphics/battle_anims/sprites/humanoid_foot.png.gbapal \
	graphics/battle_anims/sprites/humanoid_hand.png.4bpp \
	graphics/battle_anims/sprites/ice_chunk.png.4bpp \
	graphics/battle_anims/sprites/ice_chunk.png.gbapal \
	graphics/battle_anims/sprites/ice_cube.4bpp \
	graphics/battle_anims/sprites/ice_cube.pal.gbapal \
	graphics/battle_anims/sprites/ice_cube_0.png.4bpp \
	graphics/battle_anims/sprites/ice_cube_1.png.4bpp \
	graphics/battle_anims/sprites/ice_cube_2.png.4bpp \
	graphics/battle_anims/sprites/ice_cube_3.png.4bpp \
	graphics/battle_anims/sprites/impact_2.png.4bpp \
	graphics/battle_anims/sprites/impact_2.png.gbapal \
	graphics/battle_anims/sprites/impact_3.png.4bpp \
	graphics/battle_anims/sprites/impact_3.png.gbapal \
	graphics/battle_anims/sprites/leaf.png.4bpp \
	graphics/battle_anims/sprites/leaf.png.gbapal \
	graphics/battle_anims/sprites/leer.png.4bpp \
	graphics/battle_anims/sprites/leer.png.gbapal \
	graphics/battle_anims/sprites/lightning.png.4bpp \
	graphics/battle_anims/sprites/lightning_2.png.4bpp \
	graphics/battle_anims/sprites/lightning_2.png.gbapal \
	graphics/battle_anims/sprites/metal_ball.png.4bpp \
	graphics/battle_anims/sprites/metal_ball.png.gbapal \
	graphics/battle_anims/sprites/monster_doll.png.4bpp \
	graphics/battle_anims/sprites/monster_doll.png.gbapal \
	graphics/battle_anims/sprites/monster_foot.png.4bpp \
	graphics/battle_anims/sprites/mud_unk.png.4bpp \
	graphics/battle_anims/sprites/mud_unk.png.gbapal \
	graphics/battle_anims/sprites/music_notes.png.4bpp \
	graphics/battle_anims/sprites/music_notes.png.gbapal \
	graphics/battle_anims/sprites/needle.png.4bpp \
	graphics/battle_anims/sprites/needle.png.gbapal \
	graphics/battle_anims/sprites/orange.png.4bpp \
	graphics/battle_anims/sprites/orange.png.gbapal \
	graphics/battle_anims/sprites/orb.png.4bpp \
	graphics/battle_anims/sprites/orb.png.gbapal \
	graphics/battle_anims/sprites/pencil_2.png.4bpp \
	graphics/battle_anims/sprites/pencil_2.png.gbapal \
	graphics/battle_anims/sprites/petal.png.4bpp \
	graphics/battle_anims/sprites/petal.png.gbapal \
	graphics/battle_anims/sprites/pink_glove.png.4bpp \
	graphics/battle_anims/sprites/pink_glove.png.gbapal \
	graphics/battle_anims/sprites/pink_heart_2.png.4bpp \
	graphics/battle_anims/sprites/pink_heart_2.png.gbapal \
	graphics/battle_anims/sprites/pink_orb.png.4bpp \
	graphics/battle_anims/sprites/pink_orb.png.gbapal \
	graphics/battle_anims/sprites/poison_powder.png.4bpp \
	graphics/battle_anims/sprites/poison_powder.png.gbapal \
	graphics/battle_anims/sprites/purple_coral.png.4bpp \
	graphics/battle_anims/sprites/purple_coral.png.gbapal \
	graphics/battle_anims/sprites/purple_droplet.png.4bpp \
	graphics/battle_anims/sprites/purple_green_unk.png.4bpp \
	graphics/battle_anims/sprites/purple_green_unk.png.gbapal \
	graphics/battle_anims/sprites/rain_drops.png.4bpp \
	graphics/battle_anims/sprites/rain_drops.png.gbapal \
	graphics/battle_anims/sprites/red_fist.png.4bpp \
	graphics/battle_anims/sprites/red_tube.png.4bpp \
	graphics/battle_anims/sprites/red_tube.png.gbapal \
	graphics/battle_anims/sprites/red_wand.png.4bpp \
	graphics/battle_anims/sprites/red_wand.png.gbapal \
	graphics/battle_anims/sprites/reticle.png.4bpp \
	graphics/battle_anims/sprites/reticle.png.gbapal \
	graphics/battle_anims/sprites/ring.png.4bpp \
	graphics/battle_anims/sprites/ring.png.gbapal \
	graphics/battle_anims/sprites/rocks.png.4bpp \
	graphics/battle_anims/sprites/rocks.png.gbapal \
	graphics/battle_anims/sprites/sap_drip.png.4bpp \
	graphics/battle_anims/sprites/sap_drip.png.gbapal \
	graphics/battle_anims/sprites/sap_drip_2.pal.gbapal \
	graphics/battle_anims/sprites/scratch_2.png.4bpp \
	graphics/battle_anims/sprites/scratch_3.png.4bpp \
	graphics/battle_anims/sprites/seed.png.4bpp \
	graphics/battle_anims/sprites/seed.png.gbapal \
	graphics/battle_anims/sprites/seed_2.png.4bpp \
	graphics/battle_anims/sprites/seed_2.png.gbapal \
	graphics/battle_anims/sprites/shock.png.4bpp \
	graphics/battle_anims/sprites/shock_2.png.4bpp \
	graphics/battle_anims/sprites/shock_2.png.gbapal \
	graphics/battle_anims/sprites/shock_4.png.4bpp \
	graphics/battle_anims/sprites/shock_4.png.gbapal \
	graphics/battle_anims/sprites/slam_hit.png.4bpp \
	graphics/battle_anims/sprites/slam_hit.png.gbapal \
	graphics/battle_anims/sprites/small_ember.png.4bpp \
	graphics/battle_anims/sprites/small_ember.png.gbapal \
	graphics/battle_anims/sprites/smoke.png.4bpp \
	graphics/battle_anims/sprites/smoke.png.gbapal \
	graphics/battle_anims/sprites/smoke_2.png.4bpp \
	graphics/battle_anims/sprites/snowball.png.4bpp \
	graphics/battle_anims/sprites/snowball.png.gbapal \
	graphics/battle_anims/sprites/spark_2.png.4bpp \
	graphics/battle_anims/sprites/spark_2.png.gbapal \
	graphics/battle_anims/sprites/sparkle_1.png.4bpp \
	graphics/battle_anims/sprites/sparkle_1.png.gbapal \
	graphics/battle_anims/sprites/sparkle_2.pal.gbapal \
	graphics/battle_anims/sprites/sparkle_3.png.4bpp \
	graphics/battle_anims/sprites/sparkle_3.png.gbapal \
	graphics/battle_anims/sprites/sparkle_4.png.4bpp \
	graphics/battle_anims/sprites/spikes.png.4bpp \
	graphics/battle_anims/sprites/spikes.png.gbapal \
	graphics/battle_anims/sprites/spinning_fire.png.4bpp \
	graphics/battle_anims/sprites/spinning_green_orbs.png.4bpp \
	graphics/battle_anims/sprites/spinning_green_orbs.png.gbapal \
	graphics/battle_anims/sprites/sprout.png.4bpp \
	graphics/battle_anims/sprites/string_2.png.4bpp \
	graphics/battle_anims/sprites/string_2.png.gbapal \
	graphics/battle_anims/sprites/sword.png.4bpp \
	graphics/battle_anims/sprites/sword.png.gbapal \
	graphics/battle_anims/sprites/sword_2.png.4bpp \
	graphics/battle_anims/sprites/sword_2.png.gbapal \
	graphics/battle_anims/sprites/teeth.png.4bpp \
	graphics/battle_anims/sprites/teeth.png.gbapal \
	graphics/battle_anims/sprites/tied_bag.png.4bpp \
	graphics/battle_anims/sprites/tied_bag.png.gbapal \
	graphics/battle_anims/sprites/tongue.png.4bpp \
	graphics/battle_anims/sprites/tongue.png.gbapal \
	graphics/battle_anims/sprites/unknown.png.4bpp \
	graphics/battle_anims/sprites/unknown.png.gbapal \
	graphics/battle_anims/sprites/vine.png.4bpp \
	graphics/battle_anims/sprites/vine.png.gbapal \
	graphics/battle_anims/sprites/vine_2.png.4bpp \
	graphics/battle_anims/sprites/vine_2.png.gbapal \
	graphics/battle_anims/sprites/water_column.png.4bpp \
	graphics/battle_anims/sprites/water_column.png.gbapal \
	graphics/battle_anims/sprites/water_droplet.png.4bpp \
	graphics/battle_anims/sprites/water_droplet.png.gbapal \
	graphics/battle_anims/sprites/water_droplet_2.png.4bpp \
	graphics/battle_anims/sprites/waving_hand.png.4bpp \
	graphics/battle_anims/sprites/waving_hand.png.gbapal \
	graphics/battle_anims/sprites/web.png.4bpp \
	graphics/battle_anims/sprites/whirlwind.png.4bpp \
	graphics/battle_anims/sprites/whirlwind.png.gbapal \
	graphics/battle_anims/sprites/whirlwind_2.png.4bpp \
	graphics/battle_anims/sprites/white_bag.png.4bpp \
	graphics/battle_anims/sprites/white_bag.png.gbapal \
	graphics/battle_anims/sprites/yellow_ball.png.4bpp \
	graphics/battle_anims/sprites/yellow_ball.png.gbapal \
	graphics/battle_anims/sprites/yellow_unk.png.4bpp \
	graphics/battle_anims/sprites/yellow_unk.png.gbapal \
	graphics/battle_anims/sprites/yellow_unk_2.png.4bpp \
	graphics/battle_anims/sprites/yellow_unk_2.png.gbapal \
	graphics/battle_anims/sprites/z.png.4bpp \
	graphics/battle_anims/sprites/z.png.gbapal \
	graphics/battle_anims/unused/line_sketch.png.4bpp \
	graphics/battle_anims/unused/line_sketch.png.gbapal \
	graphics/battle_anims/unused/line_sketch_2.pal.gbapal \
	graphics/battle_anims/unused/line_sketch_2.png.8bpp \
	graphics/battle_anims/unused/metronome_hand_small.png.4bpp \
	graphics/battle_anims/unused/music_notes.pal.gbapal \
	graphics/battle_anims/unused/music_notes.png.4bpp \
	graphics/battle_anims/unused/spinning_ball.png.4bpp \
	graphics/battle_anims/unused/spinning_ball.png.gbapal \
	graphics/battle_anims/unused/spinning_ball_2.pal.gbapal \
	graphics/battle_anims/unused/water_splash.png.8bpp \
	graphics/battle_anims/unused/water_splash.png.gbapal \
	graphics/interface/blank.png.4bpp \
	graphics/unused/basic_frame.png.4bpp \
	graphics/unused/basic_frame.png.gbapal \
	graphics/unused/color_frames.png.gbapal \
	graphics/unused/color_frames.png_num_tiles_353__Wnum_tiles.4bpp \
	graphics/unused/obi1.4bpp \
	graphics/unused/obi2.4bpp \
	graphics/unused/obi_palpak1.gbapal \
	graphics/unused/obi_palpak3.gbapal \
	graphics/unused/old_battle_interface_1.png.4bpp \
	graphics/unused/old_battle_interface_2.png.4bpp \
	graphics/unused/old_battle_interface_3.png.4bpp \
	graphics/unused/old_bulbasaur.png.4bpp \
	graphics/unused/old_bulbasaur2.png.4bpp \
	graphics/unused/old_charizard.png.4bpp \
	graphics/unused/old_pal1.pal.gbapal \
	graphics/unused/old_pal2.pal.gbapal \
	graphics/unused/old_pal3.pal.gbapal \
	graphics/unused/old_pal4.pal.gbapal \
	graphics/unused/old_pal5.pal.gbapal \
	graphics/unused/old_pal6.pal.gbapal \
	graphics/unused/old_pal7.pal.gbapal \
	graphics/unused/redyellowgreen_frame.bin

$(filter %.pal.gbapal,$(JP_BATTLE_ANIM_FAMILY_INTERMEDIATES)): %.pal.gbapal: %.pal Makefile | tools
	$(GFX) $< $@

$(filter %.png.4bpp,$(JP_BATTLE_ANIM_FAMILY_INTERMEDIATES)): %.png.4bpp: %.png Makefile | tools
	$(GFX) $< $@

$(filter %.png.8bpp,$(JP_BATTLE_ANIM_FAMILY_INTERMEDIATES)): %.png.8bpp: %.png Makefile | tools
	$(GFX) $< $@

$(filter %.png.gbapal,$(JP_BATTLE_ANIM_FAMILY_INTERMEDIATES)): %.png.gbapal: %.png Makefile | tools
	$(GFX) $< $@

graphics/unused/color_frames.png_num_tiles_353__Wnum_tiles.4bpp: graphics/unused/color_frames.png Makefile | tools
	$(GFX) $< $@ -num_tiles 353 -Wnum_tiles

$(JP_BATTLE_ANIM_FAMILY_ASSETS): %.lz: % Makefile | tools
	$(GFX) $< $@

$(C_BUILDDIR)/graphics.o: $(JP_BATTLE_ANIM_FAMILY_ASSETS)




JP_FRONTIER_UI_ASSETS := graphics/battle_frontier/arena_judgment_symbols.png.4bpp.lz \
	graphics/battle_frontier/arena_judgment_symbols.png.gbapal.lz \
	graphics/battle_frontier/dome_anim1.pal.gbapal \
	graphics/battle_frontier/dome_anim2.pal.gbapal \
	graphics/battle_frontier/dome_anim3.pal.gbapal \
	graphics/battle_frontier/dome_anim4.pal.gbapal \
	graphics/battle_frontier/multi_battle_intro_bg_opponent.bin.lz \
	graphics/battle_frontier/multi_battle_intro_bg_player.bin.lz \
	graphics/battle_frontier/pyramid_floor.pal.gbapal \
	graphics/battle_frontier/tourney_buttons.pal.gbapal.lz \
	graphics/battle_frontier/tourney_buttons.png.4bpp.lz \
	graphics/battle_frontier/tourney_info_card.png.4bpp.lz \
	graphics/battle_frontier/tourney_info_card_bg.bin.lz \
	graphics/battle_frontier/tourney_info_card_tilemap.bin.lz \
	graphics/battle_frontier/tourney_line.png.4bpp.lz \
	graphics/battle_frontier/tourney_line_down_map.bin.lz \
	graphics/battle_frontier/tourney_line_up_map.bin.lz \
	graphics/battle_frontier/tourney_match_card_bg.pal.gbapal.lz \
	graphics/battle_frontier/tourney_tree.bin.lz \
	graphics/battle_frontier/tourney_tree.png.4bpp.lz \
	graphics/battle_frontier/tourney_tree.png.gbapal.lz \
	graphics/battle_interface/text.pal.gbapal.lz \
	graphics/battle_interface/text_pp.pal.gbapal \
	 \


JP_FRONTIER_UI_INTERMEDIATES := graphics/battle_frontier/arena_judgment_symbols.png.4bpp \
	graphics/battle_frontier/arena_judgment_symbols.png.gbapal \
	graphics/battle_frontier/tourney_buttons.pal.gbapal \
	graphics/battle_frontier/tourney_buttons.png.4bpp \
	graphics/battle_frontier/tourney_info_card.png.4bpp \
	graphics/battle_frontier/tourney_line.png.4bpp \
	graphics/battle_frontier/tourney_match_card_bg.pal.gbapal \
	graphics/battle_frontier/tourney_tree.png.4bpp \
	graphics/battle_frontier/tourney_tree.png.gbapal \
	graphics/battle_interface/text.pal.gbapal

graphics/battle_frontier/arena_judgment_symbols.png.4bpp graphics/battle_frontier/tourney_buttons.png.4bpp graphics/battle_frontier/tourney_info_card.png.4bpp graphics/battle_frontier/tourney_line.png.4bpp graphics/battle_frontier/tourney_tree.png.4bpp: %.png.4bpp: %.png Makefile | tools
	$(GFX) $< $@

graphics/battle_frontier/arena_judgment_symbols.png.gbapal graphics/battle_frontier/tourney_tree.png.gbapal: %.png.gbapal: %.png Makefile | tools
	$(GFX) $< $@

graphics/battle_frontier/dome_anim1.pal.gbapal graphics/battle_frontier/dome_anim2.pal.gbapal graphics/battle_frontier/dome_anim3.pal.gbapal graphics/battle_frontier/dome_anim4.pal.gbapal graphics/battle_frontier/pyramid_floor.pal.gbapal graphics/battle_frontier/tourney_buttons.pal.gbapal graphics/battle_frontier/tourney_match_card_bg.pal.gbapal graphics/battle_interface/text.pal.gbapal graphics/battle_interface/text_pp.pal.gbapal  : %.pal.gbapal: %.pal Makefile | tools
	$(GFX) $< $@

$(filter %.lz,$(JP_FRONTIER_UI_ASSETS)): %.lz: % Makefile | tools
	$(GFX) $< $@

$(C_BUILDDIR)/graphics.o: $(JP_FRONTIER_UI_ASSETS)



JP_BATTLE_ENTRY_ASSETS := graphics/battle_environment/building/anim_map.bin.lz \
	graphics/battle_environment/building/anim_tiles.png.4bpp.lz \
	graphics/battle_environment/building/gym.pal.gbapal.lz \
	graphics/battle_environment/building/leader.pal.gbapal.lz \
	graphics/battle_environment/building/map.bin.lz \
	graphics/battle_environment/building/palette.pal.gbapal.lz \
	graphics/battle_environment/building/tiles.png.4bpp.lz \
	graphics/battle_environment/cave/anim_map.bin.lz \
	graphics/battle_environment/cave/anim_tiles.png.4bpp.lz \
	graphics/battle_environment/cave/groudon.pal.gbapal.lz \
	graphics/battle_environment/cave/map.bin.lz \
	graphics/battle_environment/cave/palette.pal.gbapal.lz \
	graphics/battle_environment/cave/tiles.png.4bpp.lz \
	graphics/battle_environment/long_grass/anim_map.bin.lz \
	graphics/battle_environment/long_grass/anim_tiles.png.4bpp.lz \
	graphics/battle_environment/long_grass/map.bin.lz \
	graphics/battle_environment/long_grass/palette.pal.gbapal.lz \
	graphics/battle_environment/long_grass/tiles.png.4bpp.lz \
	graphics/battle_environment/plain/palette.pal.gbapal.lz \
	graphics/battle_environment/pond_water/anim_map.bin.lz \
	graphics/battle_environment/pond_water/anim_tiles.png.4bpp.lz \
	graphics/battle_environment/pond_water/map.bin.lz \
	graphics/battle_environment/pond_water/palette.pal.gbapal.lz \
	graphics/battle_environment/pond_water/tiles.png.4bpp.lz \
	graphics/battle_environment/rock/anim_map.bin.lz \
	graphics/battle_environment/rock/anim_tiles.png.4bpp.lz \
	graphics/battle_environment/rock/map.bin.lz \
	graphics/battle_environment/rock/palette.pal.gbapal.lz \
	graphics/battle_environment/rock/tiles.png.4bpp.lz \
	graphics/battle_environment/sand/anim_map.bin.lz \
	graphics/battle_environment/sand/anim_tiles.png.4bpp.lz \
	graphics/battle_environment/sand/map.bin.lz \
	graphics/battle_environment/sand/palette.pal.gbapal.lz \
	graphics/battle_environment/sand/tiles.png.4bpp.lz \
	graphics/battle_environment/sky/anim_map.bin.lz \
	graphics/battle_environment/sky/anim_tiles.png.4bpp.lz \
	graphics/battle_environment/sky/map.bin.lz \
	graphics/battle_environment/sky/palette.pal.gbapal.lz \
	graphics/battle_environment/sky/tiles.png.4bpp.lz \
	graphics/battle_environment/stadium/aqua.pal.gbapal.lz \
	graphics/battle_environment/stadium/battle_frontier.pal.gbapal.lz \
	graphics/battle_environment/stadium/drake.pal.gbapal.lz \
	graphics/battle_environment/stadium/glacia.pal.gbapal.lz \
	graphics/battle_environment/stadium/magma.pal.gbapal.lz \
	graphics/battle_environment/stadium/map.bin.lz \
	graphics/battle_environment/stadium/phoebe.pal.gbapal.lz \
	graphics/battle_environment/stadium/sidney.pal.gbapal.lz \
	graphics/battle_environment/stadium/tiles.png.4bpp.lz \
	graphics/battle_environment/stadium/wallace.pal.gbapal.lz \
	graphics/battle_environment/tall_grass/anim_map.bin.lz \
	graphics/battle_environment/tall_grass/anim_tiles.png.4bpp.lz \
	graphics/battle_environment/tall_grass/map.bin.lz \
	graphics/battle_environment/tall_grass/palette.pal.gbapal.lz \
	graphics/battle_environment/tall_grass/tiles.png.4bpp.lz \
	graphics/battle_environment/underwater/anim_map.bin.lz \
	graphics/battle_environment/underwater/anim_tiles.png.4bpp.lz \
	graphics/battle_environment/underwater/map.bin.lz \
	graphics/battle_environment/underwater/palette.pal.gbapal.lz \
	graphics/battle_environment/underwater/tiles.png.4bpp.lz \
	graphics/battle_environment/water/anim_map.bin.lz \
	graphics/battle_environment/water/anim_tiles.png.4bpp.lz \
	graphics/battle_environment/water/kyogre.pal.gbapal.lz \
	graphics/battle_environment/water/map.bin.lz \
	graphics/battle_environment/water/palette.pal.gbapal.lz \
	graphics/battle_environment/water/tiles.png.4bpp.lz \
	graphics/battle_transitions/vs.png.4bpp.lz \
	graphics/battle_transitions/vs_frame.bin.lz \
	graphics/battle_transitions/vs_frame.png.gbapal.lz \
	graphics/battle_transitions/vs_frame.png_num_tiles_16__Wnum_tiles.4bpp.lz

JP_BATTLE_ENTRY_INTERMEDIATES := graphics/battle_environment/building/anim_tiles.png.4bpp \
	graphics/battle_environment/building/gym.pal.gbapal \
	graphics/battle_environment/building/leader.pal.gbapal \
	graphics/battle_environment/building/palette.pal.gbapal \
	graphics/battle_environment/building/tiles.png.4bpp \
	graphics/battle_environment/cave/anim_tiles.png.4bpp \
	graphics/battle_environment/cave/groudon.pal.gbapal \
	graphics/battle_environment/cave/palette.pal.gbapal \
	graphics/battle_environment/cave/tiles.png.4bpp \
	graphics/battle_environment/long_grass/anim_tiles.png.4bpp \
	graphics/battle_environment/long_grass/palette.pal.gbapal \
	graphics/battle_environment/long_grass/tiles.png.4bpp \
	graphics/battle_environment/plain/palette.pal.gbapal \
	graphics/battle_environment/pond_water/anim_tiles.png.4bpp \
	graphics/battle_environment/pond_water/palette.pal.gbapal \
	graphics/battle_environment/pond_water/tiles.png.4bpp \
	graphics/battle_environment/rock/anim_tiles.png.4bpp \
	graphics/battle_environment/rock/palette.pal.gbapal \
	graphics/battle_environment/rock/tiles.png.4bpp \
	graphics/battle_environment/sand/anim_tiles.png.4bpp \
	graphics/battle_environment/sand/palette.pal.gbapal \
	graphics/battle_environment/sand/tiles.png.4bpp \
	graphics/battle_environment/sky/anim_tiles.png.4bpp \
	graphics/battle_environment/sky/palette.pal.gbapal \
	graphics/battle_environment/sky/tiles.png.4bpp \
	graphics/battle_environment/stadium/aqua.pal.gbapal \
	graphics/battle_environment/stadium/battle_frontier.pal.gbapal \
	graphics/battle_environment/stadium/drake.pal.gbapal \
	graphics/battle_environment/stadium/glacia.pal.gbapal \
	graphics/battle_environment/stadium/magma.pal.gbapal \
	graphics/battle_environment/stadium/phoebe.pal.gbapal \
	graphics/battle_environment/stadium/sidney.pal.gbapal \
	graphics/battle_environment/stadium/tiles.png.4bpp \
	graphics/battle_environment/stadium/wallace.pal.gbapal \
	graphics/battle_environment/tall_grass/anim_tiles.png.4bpp \
	graphics/battle_environment/tall_grass/palette.pal.gbapal \
	graphics/battle_environment/tall_grass/tiles.png.4bpp \
	graphics/battle_environment/underwater/anim_tiles.png.4bpp \
	graphics/battle_environment/underwater/palette.pal.gbapal \
	graphics/battle_environment/underwater/tiles.png.4bpp \
	graphics/battle_environment/water/anim_tiles.png.4bpp \
	graphics/battle_environment/water/kyogre.pal.gbapal \
	graphics/battle_environment/water/palette.pal.gbapal \
	graphics/battle_environment/water/tiles.png.4bpp \
	graphics/battle_transitions/vs.png.4bpp \
	graphics/battle_transitions/vs_frame.png.gbapal \
	graphics/battle_transitions/vs_frame.png_num_tiles_16__Wnum_tiles.4bpp

graphics/battle_environment/building/anim_tiles.png.4bpp graphics/battle_environment/building/tiles.png.4bpp graphics/battle_environment/cave/anim_tiles.png.4bpp graphics/battle_environment/cave/tiles.png.4bpp graphics/battle_environment/long_grass/anim_tiles.png.4bpp graphics/battle_environment/long_grass/tiles.png.4bpp graphics/battle_environment/pond_water/anim_tiles.png.4bpp graphics/battle_environment/pond_water/tiles.png.4bpp graphics/battle_environment/rock/anim_tiles.png.4bpp graphics/battle_environment/rock/tiles.png.4bpp graphics/battle_environment/sand/anim_tiles.png.4bpp graphics/battle_environment/sand/tiles.png.4bpp graphics/battle_environment/sky/anim_tiles.png.4bpp graphics/battle_environment/sky/tiles.png.4bpp graphics/battle_environment/stadium/tiles.png.4bpp graphics/battle_environment/tall_grass/anim_tiles.png.4bpp graphics/battle_environment/tall_grass/tiles.png.4bpp graphics/battle_environment/underwater/anim_tiles.png.4bpp graphics/battle_environment/underwater/tiles.png.4bpp graphics/battle_environment/water/anim_tiles.png.4bpp graphics/battle_environment/water/tiles.png.4bpp graphics/battle_transitions/vs.png.4bpp: %.png.4bpp: %.png Makefile | tools
	$(GFX) $< $@

graphics/battle_transitions/vs_frame.png.gbapal: %.png.gbapal: %.png Makefile | tools
	$(GFX) $< $@

graphics/battle_environment/building/gym.pal.gbapal graphics/battle_environment/building/leader.pal.gbapal graphics/battle_environment/building/palette.pal.gbapal graphics/battle_environment/cave/groudon.pal.gbapal graphics/battle_environment/cave/palette.pal.gbapal graphics/battle_environment/long_grass/palette.pal.gbapal graphics/battle_environment/plain/palette.pal.gbapal graphics/battle_environment/pond_water/palette.pal.gbapal graphics/battle_environment/rock/palette.pal.gbapal graphics/battle_environment/sand/palette.pal.gbapal graphics/battle_environment/sky/palette.pal.gbapal graphics/battle_environment/stadium/aqua.pal.gbapal graphics/battle_environment/stadium/battle_frontier.pal.gbapal graphics/battle_environment/stadium/drake.pal.gbapal graphics/battle_environment/stadium/glacia.pal.gbapal graphics/battle_environment/stadium/magma.pal.gbapal graphics/battle_environment/stadium/phoebe.pal.gbapal graphics/battle_environment/stadium/sidney.pal.gbapal graphics/battle_environment/stadium/wallace.pal.gbapal graphics/battle_environment/tall_grass/palette.pal.gbapal graphics/battle_environment/underwater/palette.pal.gbapal graphics/battle_environment/water/kyogre.pal.gbapal graphics/battle_environment/water/palette.pal.gbapal: %.pal.gbapal: %.pal Makefile | tools
	$(GFX) $< $@

graphics/battle_transitions/vs_frame.png_num_tiles_16__Wnum_tiles.4bpp: graphics/battle_transitions/vs_frame.png Makefile | tools
	$(GFX) $< $@ -num_tiles 16 -Wnum_tiles

$(JP_BATTLE_ENTRY_ASSETS): %.lz: % Makefile | tools
	$(GFX) $< $@

$(C_BUILDDIR)/graphics.o: src/data/graphics/battle_environment.h $(JP_BATTLE_ENTRY_ASSETS)

JP_BATTLE_ANIM_REMAINING_ASSETS := graphics/battle_anims/backgrounds/attract.bin.lz \
	graphics/battle_anims/backgrounds/attract.png.4bpp.lz \
	graphics/battle_anims/backgrounds/attract.png.gbapal.lz \
	graphics/battle_anims/backgrounds/aurora.bin.lz \
	graphics/battle_anims/backgrounds/aurora.png.4bpp.lz \
	graphics/battle_anims/backgrounds/aurora.png.gbapal.lz \
	graphics/battle_anims/backgrounds/bug.pal.gbapal.lz \
	graphics/battle_anims/backgrounds/cosmic.bin.lz \
	graphics/battle_anims/backgrounds/cosmic.png.4bpp.lz \
	graphics/battle_anims/backgrounds/cosmic.png.gbapal.lz \
	graphics/battle_anims/backgrounds/dark.bin.lz \
	graphics/battle_anims/backgrounds/dark.png.4bpp.lz \
	graphics/battle_anims/backgrounds/dark.png.gbapal.lz \
	graphics/battle_anims/backgrounds/drill.bin.lz \
	graphics/battle_anims/backgrounds/drill.png.4bpp.lz \
	graphics/battle_anims/backgrounds/drill.png.gbapal.lz \
	graphics/battle_anims/backgrounds/drill_contests.bin.lz \
	graphics/battle_anims/backgrounds/fissure.bin.lz \
	graphics/battle_anims/backgrounds/fissure.png.4bpp.lz \
	graphics/battle_anims/backgrounds/fissure.png.gbapal.lz \
	graphics/battle_anims/backgrounds/fog.bin.lz \
	graphics/battle_anims/backgrounds/ghost.bin.lz \
	graphics/battle_anims/backgrounds/ghost.png.4bpp.lz \
	graphics/battle_anims/backgrounds/ghost.png.gbapal.lz \
	graphics/battle_anims/backgrounds/guillotine.png.4bpp.lz \
	graphics/battle_anims/backgrounds/guillotine.png.gbapal.lz \
	graphics/battle_anims/backgrounds/guillotine_contests.bin.lz \
	graphics/battle_anims/backgrounds/guillotine_opponent.bin.lz \
	graphics/battle_anims/backgrounds/guillotine_player.bin.lz \
	graphics/battle_anims/backgrounds/highspeed.png.4bpp.lz \
	graphics/battle_anims/backgrounds/highspeed.png.gbapal.lz \
	graphics/battle_anims/backgrounds/highspeed_opponent.bin.lz \
	graphics/battle_anims/backgrounds/highspeed_player.bin.lz \
	graphics/battle_anims/backgrounds/ice.bin.lz \
	graphics/battle_anims/backgrounds/ice.png.4bpp.lz \
	graphics/battle_anims/backgrounds/ice.png.gbapal.lz \
	graphics/battle_anims/backgrounds/impact.png.4bpp.lz \
	graphics/battle_anims/backgrounds/impact.png.gbapal.lz \
	graphics/battle_anims/backgrounds/impact_contests.bin.lz \
	graphics/battle_anims/backgrounds/impact_opponent.bin.lz \
	graphics/battle_anims/backgrounds/impact_player.bin.lz \
	graphics/battle_anims/backgrounds/in_air.bin.lz \
	graphics/battle_anims/backgrounds/in_air.png.4bpp.lz \
	graphics/battle_anims/backgrounds/in_air.png.gbapal.lz \
	graphics/battle_anims/backgrounds/psychic.bin.lz \
	graphics/battle_anims/backgrounds/psychic.png.4bpp.lz \
	graphics/battle_anims/backgrounds/psychic.png.gbapal.lz \
	graphics/battle_anims/backgrounds/sandstorm_brew.bin.lz \
	graphics/battle_anims/backgrounds/sandstorm_brew.png.4bpp.lz \
	graphics/battle_anims/backgrounds/scary_face.png.4bpp.lz \
	graphics/battle_anims/backgrounds/scary_face.png.gbapal.lz \
	graphics/battle_anims/backgrounds/scary_face_contest.bin.lz \
	graphics/battle_anims/backgrounds/scary_face_opponent.bin.lz \
	graphics/battle_anims/backgrounds/scary_face_player.bin.lz \
	graphics/battle_anims/backgrounds/sky.pal.gbapal.lz \
	graphics/battle_anims/backgrounds/solarbeam.bin.lz \
	graphics/battle_anims/backgrounds/solarbeam.pal.gbapal.lz \
	graphics/battle_anims/backgrounds/thunder.bin.lz \
	graphics/battle_anims/backgrounds/thunder.png.4bpp.lz \
	graphics/battle_anims/backgrounds/thunder.png.gbapal.lz \
	graphics/battle_anims/backgrounds/water.png.4bpp.lz \
	graphics/battle_anims/backgrounds/water.png.gbapal.lz \
	graphics/battle_anims/backgrounds/water_contest.bin.lz \
	graphics/battle_anims/backgrounds/water_muddy.pal.gbapal.lz \
	graphics/battle_anims/backgrounds/water_opponent.bin.lz \
	graphics/battle_anims/backgrounds/water_player.bin.lz \
	graphics/battle_anims/masks/cure_bubbles.bin.lz \
	graphics/battle_anims/masks/cure_bubbles.png.4bpp.lz \
	graphics/battle_anims/masks/cure_bubbles.png.gbapal.lz \
	graphics/battle_anims/masks/curse.bin.lz \
	graphics/battle_anims/masks/curse.png.4bpp.lz \
	graphics/battle_anims/masks/light_beam.bin.lz \
	graphics/battle_anims/masks/light_beam.png.4bpp.lz \
	graphics/battle_anims/masks/light_beam.png.gbapal.lz \
	graphics/battle_anims/masks/metal_shine.bin.lz \
	graphics/battle_anims/masks/metal_shine.png.4bpp.lz \
	graphics/battle_anims/masks/metal_shine.png.gbapal.lz \
	graphics/battle_anims/masks/unused_level_up.bin.lz \
	graphics/battle_anims/masks/unused_level_up.png_num_tiles_14__Wnum_tiles.4bpp.lz \
	graphics/battle_anims/sprites/air_wave_2.png.4bpp.lz \
	graphics/battle_anims/sprites/air_wave_2.png.gbapal.lz \
	graphics/battle_anims/sprites/angel.png.4bpp.lz \
	graphics/battle_anims/sprites/angel.png.gbapal.lz \
	graphics/battle_anims/sprites/anger.png.4bpp.lz \
	graphics/battle_anims/sprites/anger.png.gbapal.lz \
	graphics/battle_anims/sprites/bell.png.4bpp.lz \
	graphics/battle_anims/sprites/bell.png.gbapal.lz \
	graphics/battle_anims/sprites/bird.png.4bpp.lz \
	graphics/battle_anims/sprites/bird.png.gbapal.lz \
	graphics/battle_anims/sprites/black_ball_2.png.4bpp.lz \
	graphics/battle_anims/sprites/black_ball_2.png.gbapal.lz \
	graphics/battle_anims/sprites/blue_light_wall.pal.gbapal.lz \
	graphics/battle_anims/sprites/blue_orb.pal.gbapal.lz \
	graphics/battle_anims/sprites/blue_ring.pal.gbapal.lz \
	graphics/battle_anims/sprites/blue_ring_2.pal.gbapal.lz \
	graphics/battle_anims/sprites/bluegreen_orb.png.4bpp.lz \
	graphics/battle_anims/sprites/bluegreen_orb.png.gbapal.lz \
	graphics/battle_anims/sprites/breaking_egg.png.4bpp.lz \
	graphics/battle_anims/sprites/breaking_egg.png.gbapal.lz \
	graphics/battle_anims/sprites/brown_orb.pal.gbapal.lz \
	graphics/battle_anims/sprites/circle_impact.png.4bpp.lz \
	graphics/battle_anims/sprites/circle_impact.png.gbapal.lz \
	graphics/battle_anims/sprites/circle_of_light.png.4bpp.lz \
	graphics/battle_anims/sprites/clamp.png.4bpp.lz \
	graphics/battle_anims/sprites/confetti.png.4bpp.lz \
	graphics/battle_anims/sprites/confetti.png.gbapal.lz \
	graphics/battle_anims/sprites/conversion.png.4bpp.lz \
	graphics/battle_anims/sprites/conversion.png.gbapal.lz \
	graphics/battle_anims/sprites/cross_impact.png.4bpp.lz \
	graphics/battle_anims/sprites/cross_impact.png.gbapal.lz \
	graphics/battle_anims/sprites/cut.png.4bpp.lz \
	graphics/battle_anims/sprites/devil.png.4bpp.lz \
	graphics/battle_anims/sprites/devil.png.gbapal.lz \
	graphics/battle_anims/sprites/dirt_mound.png.4bpp.lz \
	graphics/battle_anims/sprites/dirt_mound.png.gbapal.lz \
	graphics/battle_anims/sprites/eclipsing_orb.png.4bpp.lz \
	graphics/battle_anims/sprites/eclipsing_orb.png.gbapal.lz \
	graphics/battle_anims/sprites/electric_orbs.png.4bpp.lz \
	graphics/battle_anims/sprites/electric_orbs.png.gbapal.lz \
	graphics/battle_anims/sprites/electricity.png.4bpp.lz \
	graphics/battle_anims/sprites/explosion.png.4bpp.lz \
	graphics/battle_anims/sprites/explosion.png.gbapal.lz \
	graphics/battle_anims/sprites/eye.png.4bpp.lz \
	graphics/battle_anims/sprites/eye.png.gbapal.lz \
	graphics/battle_anims/sprites/eye_sparkle.png.4bpp.lz \
	graphics/battle_anims/sprites/eye_sparkle.png.gbapal.lz \
	graphics/battle_anims/sprites/fang_attack.png.4bpp.lz \
	graphics/battle_anims/sprites/fang_attack.png.gbapal.lz \
	graphics/battle_anims/sprites/finger.png.4bpp.lz \
	graphics/battle_anims/sprites/finger.png.gbapal.lz \
	graphics/battle_anims/sprites/finger_2.png.4bpp.lz \
	graphics/battle_anims/sprites/flat_rock.png.4bpp.lz \
	graphics/battle_anims/sprites/flat_rock.png.gbapal.lz \
	graphics/battle_anims/sprites/flower.4bpp.lz \
	graphics/battle_anims/sprites/flower.pal.gbapal.lz \
	graphics/battle_anims/sprites/flying_dirt.png.4bpp.lz \
	graphics/battle_anims/sprites/flying_dirt.png.gbapal.lz \
	graphics/battle_anims/sprites/focus_energy.png.4bpp.lz \
	graphics/battle_anims/sprites/focus_energy.png.gbapal.lz \
	graphics/battle_anims/sprites/gem_1.png.4bpp.lz \
	graphics/battle_anims/sprites/gem_1.png.gbapal.lz \
	graphics/battle_anims/sprites/gem_2.png.4bpp.lz \
	graphics/battle_anims/sprites/gem_3.png.4bpp.lz \
	graphics/battle_anims/sprites/ghostly_spirit.png.4bpp.lz \
	graphics/battle_anims/sprites/ghostly_spirit.png.gbapal.lz \
	graphics/battle_anims/sprites/glowy_blue_orb.pal.gbapal.lz \
	graphics/battle_anims/sprites/glowy_green_orb.pal.gbapal.lz \
	graphics/battle_anims/sprites/glowy_red_orb.png.4bpp.lz \
	graphics/battle_anims/sprites/glowy_red_orb.png.gbapal.lz \
	graphics/battle_anims/sprites/gold_ring.png.4bpp.lz \
	graphics/battle_anims/sprites/gold_ring.png.gbapal.lz \
	graphics/battle_anims/sprites/gold_stars.png.4bpp.lz \
	graphics/battle_anims/sprites/gold_stars.png.gbapal.lz \
	graphics/battle_anims/sprites/gray_light_wall.pal.gbapal.lz \
	graphics/battle_anims/sprites/gray_orb.png.4bpp.lz \
	graphics/battle_anims/sprites/gray_orb.png.gbapal.lz \
	graphics/battle_anims/sprites/green_light_wall.png.4bpp.lz \
	graphics/battle_anims/sprites/green_light_wall.png.gbapal.lz \
	graphics/battle_anims/sprites/green_sparkle.png.4bpp.lz \
	graphics/battle_anims/sprites/green_sparkle.png.gbapal.lz \
	graphics/battle_anims/sprites/green_spike.png.4bpp.lz \
	graphics/battle_anims/sprites/green_spike.png.gbapal.lz \
	graphics/battle_anims/sprites/green_star.png.4bpp.lz \
	graphics/battle_anims/sprites/green_star.png.gbapal.lz \
	graphics/battle_anims/sprites/guard_ring.png.4bpp.lz \
	graphics/battle_anims/sprites/guard_ring.png.gbapal.lz \
	graphics/battle_anims/sprites/hail.png.4bpp.lz \
	graphics/battle_anims/sprites/hail.png.gbapal.lz \
	graphics/battle_anims/sprites/hands_and_feet.png.4bpp.lz \
	graphics/battle_anims/sprites/hands_and_feet.png.gbapal.lz \
	graphics/battle_anims/sprites/hollow_orb.png.4bpp.lz \
	graphics/battle_anims/sprites/hollow_orb.png.gbapal.lz \
	graphics/battle_anims/sprites/horn_hit_2.png.4bpp.lz \
	graphics/battle_anims/sprites/horn_hit_2.png.gbapal.lz \
	graphics/battle_anims/sprites/ice_crystals.4bpp.lz \
	graphics/battle_anims/sprites/ice_crystals.pal.gbapal.lz \
	graphics/battle_anims/sprites/ice_spikes.png.4bpp.lz \
	graphics/battle_anims/sprites/icicle_spear.png.4bpp.lz \
	graphics/battle_anims/sprites/icicle_spear.png.gbapal.lz \
	graphics/battle_anims/sprites/impact.png.4bpp.lz \
	graphics/battle_anims/sprites/impact.png.gbapal.lz \
	graphics/battle_anims/sprites/item_bag.png.4bpp.lz \
	graphics/battle_anims/sprites/item_bag.png.gbapal.lz \
	graphics/battle_anims/sprites/jagged_music_note.png.4bpp.lz \
	graphics/battle_anims/sprites/jagged_music_note.png.gbapal.lz \
	graphics/battle_anims/sprites/large_fresh_egg.png.4bpp.lz \
	graphics/battle_anims/sprites/large_fresh_egg.png.gbapal.lz \
	graphics/battle_anims/sprites/letter_z.png.4bpp.lz \
	graphics/battle_anims/sprites/letter_z.png.gbapal.lz \
	graphics/battle_anims/sprites/lick.png.4bpp.lz \
	graphics/battle_anims/sprites/lick.png.gbapal.lz \
	graphics/battle_anims/sprites/lightbulb.png.4bpp.lz \
	graphics/battle_anims/sprites/lightbulb.png.gbapal.lz \
	graphics/battle_anims/sprites/lock_on.png.4bpp.lz \
	graphics/battle_anims/sprites/lock_on.png.gbapal.lz \
	graphics/battle_anims/sprites/magenta_heart.png.4bpp.lz \
	graphics/battle_anims/sprites/magenta_heart.png.gbapal.lz \
	graphics/battle_anims/sprites/magnifying_glass.png.4bpp.lz \
	graphics/battle_anims/sprites/magnifying_glass.png.gbapal.lz \
	graphics/battle_anims/sprites/metal_sound_waves.png.4bpp.lz \
	graphics/battle_anims/sprites/metal_sound_waves.png.gbapal.lz \
	graphics/battle_anims/sprites/meteor.png.4bpp.lz \
	graphics/battle_anims/sprites/meteor.png.gbapal.lz \
	graphics/battle_anims/sprites/milk_bottle.png.4bpp.lz \
	graphics/battle_anims/sprites/milk_bottle.png.gbapal.lz \
	graphics/battle_anims/sprites/mist_cloud.png.4bpp.lz \
	graphics/battle_anims/sprites/mist_cloud.png.gbapal.lz \
	graphics/battle_anims/sprites/moon.png.4bpp.lz \
	graphics/battle_anims/sprites/moon.png.gbapal.lz \
	graphics/battle_anims/sprites/movement_waves.png.4bpp.lz \
	graphics/battle_anims/sprites/movement_waves.png.gbapal.lz \
	graphics/battle_anims/sprites/mud_sand.4bpp.lz \
	graphics/battle_anims/sprites/mud_sand.pal.gbapal.lz \
	graphics/battle_anims/sprites/music_notes_2.pal.gbapal.lz \
	graphics/battle_anims/sprites/music_notes_2.png.4bpp.lz \
	graphics/battle_anims/sprites/nail.png.4bpp.lz \
	graphics/battle_anims/sprites/nail.png.gbapal.lz \
	graphics/battle_anims/sprites/noise_line.png.4bpp.lz \
	graphics/battle_anims/sprites/opening_eye.png.4bpp.lz \
	graphics/battle_anims/sprites/opening_eye.png.gbapal.lz \
	graphics/battle_anims/sprites/orange_light_wall.pal.gbapal.lz \
	graphics/battle_anims/sprites/orbs.png.4bpp.lz \
	graphics/battle_anims/sprites/orbs.png.gbapal.lz \
	graphics/battle_anims/sprites/pain_split.png.4bpp.lz \
	graphics/battle_anims/sprites/pain_split.png.gbapal.lz \
	graphics/battle_anims/sprites/particles.png.4bpp.lz \
	graphics/battle_anims/sprites/paw_print.png.4bpp.lz \
	graphics/battle_anims/sprites/paw_print.png.gbapal.lz \
	graphics/battle_anims/sprites/pencil.png.4bpp.lz \
	graphics/battle_anims/sprites/pencil.png.gbapal.lz \
	graphics/battle_anims/sprites/pink_cloud.png.4bpp.lz \
	graphics/battle_anims/sprites/pink_cloud.png.gbapal.lz \
	graphics/battle_anims/sprites/pink_heart.pal.gbapal.lz \
	graphics/battle_anims/sprites/pink_petal.png.4bpp.lz \
	graphics/battle_anims/sprites/pink_petal.png.gbapal.lz \
	graphics/battle_anims/sprites/poison_bubble.png.4bpp.lz \
	graphics/battle_anims/sprites/poison_bubble.png.gbapal.lz \
	graphics/battle_anims/sprites/pokeball.png.4bpp.lz \
	graphics/battle_anims/sprites/pokeball.png.gbapal.lz \
	graphics/battle_anims/sprites/pokeblock.png.4bpp.lz \
	graphics/battle_anims/sprites/pokeblock.png.gbapal.lz \
	graphics/battle_anims/sprites/protect.png.4bpp.lz \
	graphics/battle_anims/sprites/protect.png.gbapal.lz \
	graphics/battle_anims/sprites/punch_impact.png.4bpp.lz \
	graphics/battle_anims/sprites/punch_impact.png.gbapal.lz \
	graphics/battle_anims/sprites/purple_flame.png.4bpp.lz \
	graphics/battle_anims/sprites/purple_flame.png.gbapal.lz \
	graphics/battle_anims/sprites/purple_gas_cloud.pal.gbapal.lz \
	graphics/battle_anims/sprites/purple_hand_outline.png.4bpp.lz \
	graphics/battle_anims/sprites/purple_hand_outline.png.gbapal.lz \
	graphics/battle_anims/sprites/purple_ring.pal.gbapal.lz \
	graphics/battle_anims/sprites/purple_scratch.png.4bpp.lz \
	graphics/battle_anims/sprites/purple_scratch.png.gbapal.lz \
	graphics/battle_anims/sprites/purple_swipe.png.4bpp.lz \
	graphics/battle_anims/sprites/rainbow_rings.png.4bpp.lz \
	graphics/battle_anims/sprites/rainbow_rings.png.gbapal.lz \
	graphics/battle_anims/sprites/rapid_spin.png.4bpp.lz \
	graphics/battle_anims/sprites/rapid_spin.png.gbapal.lz \
	graphics/battle_anims/sprites/razor_leaf.png.4bpp.lz \
	graphics/battle_anims/sprites/razor_leaf.png.gbapal.lz \
	graphics/battle_anims/sprites/recycle.png.4bpp.lz \
	graphics/battle_anims/sprites/recycle.png.gbapal.lz \
	graphics/battle_anims/sprites/red_ball.png.4bpp.lz \
	graphics/battle_anims/sprites/red_ball.png.gbapal.lz \
	graphics/battle_anims/sprites/red_heart.pal.gbapal.lz \
	graphics/battle_anims/sprites/red_light_wall.pal.gbapal.lz \
	graphics/battle_anims/sprites/red_orb.png.4bpp.lz \
	graphics/battle_anims/sprites/red_orb.png.gbapal.lz \
	graphics/battle_anims/sprites/red_orb_2.pal.gbapal.lz \
	graphics/battle_anims/sprites/red_particles.png.4bpp.lz \
	graphics/battle_anims/sprites/red_particles.png.gbapal.lz \
	graphics/battle_anims/sprites/roots.png.4bpp.lz \
	graphics/battle_anims/sprites/roots.png.gbapal.lz \
	graphics/battle_anims/sprites/round_shadow.png.4bpp.lz \
	graphics/battle_anims/sprites/round_shadow.png.gbapal.lz \
	graphics/battle_anims/sprites/round_white_halo.png.4bpp.lz \
	graphics/battle_anims/sprites/round_white_halo.png.gbapal.lz \
	graphics/battle_anims/sprites/scratch.png.4bpp.lz \
	graphics/battle_anims/sprites/shadow_ball.png.4bpp.lz \
	graphics/battle_anims/sprites/shadow_ball.png.gbapal.lz \
	graphics/battle_anims/sprites/sharp_teeth.png.4bpp.lz \
	graphics/battle_anims/sprites/sharp_teeth.png.gbapal.lz \
	graphics/battle_anims/sprites/shock_3.png.4bpp.lz \
	graphics/battle_anims/sprites/shock_3.png.gbapal.lz \
	graphics/battle_anims/sprites/slam_hit_2.png.4bpp.lz \
	graphics/battle_anims/sprites/slam_hit_2.png.gbapal.lz \
	graphics/battle_anims/sprites/slash.png.4bpp.lz \
	graphics/battle_anims/sprites/slash.png.gbapal.lz \
	graphics/battle_anims/sprites/slash_2.pal.gbapal.lz \
	graphics/battle_anims/sprites/sleep_powder.pal.gbapal.lz \
	graphics/battle_anims/sprites/small_bubbles.png.4bpp.lz \
	graphics/battle_anims/sprites/small_bubbles.png.gbapal.lz \
	graphics/battle_anims/sprites/small_red_eye.png.4bpp.lz \
	graphics/battle_anims/sprites/small_red_eye.png.gbapal.lz \
	graphics/battle_anims/sprites/smellingsalt_effect.png.4bpp.lz \
	graphics/battle_anims/sprites/smellingsalt_effect.png.gbapal.lz \
	graphics/battle_anims/sprites/smokescreen_impact.png.4bpp.lz \
	graphics/battle_anims/sprites/smokescreen_impact.png.gbapal.lz \
	graphics/battle_anims/sprites/snore_z.png.4bpp.lz \
	graphics/battle_anims/sprites/snore_z.png.gbapal.lz \
	graphics/battle_anims/sprites/spark.4bpp.lz \
	graphics/battle_anims/sprites/spark.pal.gbapal.lz \
	graphics/battle_anims/sprites/spark_h.png.4bpp.lz \
	graphics/battle_anims/sprites/sparkle_6.png.4bpp.lz \
	graphics/battle_anims/sprites/sparkle_6.png.gbapal.lz \
	graphics/battle_anims/sprites/speed_dust.png.4bpp.lz \
	graphics/battle_anims/sprites/speed_dust.png.gbapal.lz \
	graphics/battle_anims/sprites/sphere_to_cube.png.4bpp.lz \
	graphics/battle_anims/sprites/sphere_to_cube.png.gbapal.lz \
	graphics/battle_anims/sprites/spider_web.png.4bpp.lz \
	graphics/battle_anims/sprites/spiral.png.4bpp.lz \
	graphics/battle_anims/sprites/spiral.png.gbapal.lz \
	graphics/battle_anims/sprites/splash.png.4bpp.lz \
	graphics/battle_anims/sprites/splash.png.gbapal.lz \
	graphics/battle_anims/sprites/spore.png.4bpp.lz \
	graphics/battle_anims/sprites/spore.png.gbapal.lz \
	graphics/battle_anims/sprites/spotlight.png.4bpp.lz \
	graphics/battle_anims/sprites/string.png.4bpp.lz \
	graphics/battle_anims/sprites/string.png.gbapal.lz \
	graphics/battle_anims/sprites/stun_spore.pal.gbapal.lz \
	graphics/battle_anims/sprites/substitute.png.4bpp.lz \
	graphics/battle_anims/sprites/substitute.png.gbapal.lz \
	graphics/battle_anims/sprites/substitute_back.png.4bpp.lz \
	graphics/battle_anims/sprites/sunlight.png.4bpp.lz \
	graphics/battle_anims/sprites/sunlight.png.gbapal.lz \
	graphics/battle_anims/sprites/sweat_bead.png.4bpp.lz \
	graphics/battle_anims/sprites/sweat_drop.png.4bpp.lz \
	graphics/battle_anims/sprites/sweat_drop.png.gbapal.lz \
	graphics/battle_anims/sprites/swipe.png.4bpp.lz \
	graphics/battle_anims/sprites/swipe.png.gbapal.lz \
	graphics/battle_anims/sprites/tag_hand.png.4bpp.lz \
	graphics/battle_anims/sprites/teal_alert.png.4bpp.lz \
	graphics/battle_anims/sprites/teal_alert.png.gbapal.lz \
	graphics/battle_anims/sprites/tendrils.png.4bpp.lz \
	graphics/battle_anims/sprites/tendrils.png.gbapal.lz \
	graphics/battle_anims/sprites/thin_ring.png.4bpp.lz \
	graphics/battle_anims/sprites/thin_ring.png.gbapal.lz \
	graphics/battle_anims/sprites/thought_bubble.png.4bpp.lz \
	graphics/battle_anims/sprites/thought_bubble.png.gbapal.lz \
	graphics/battle_anims/sprites/torn_metal.png.4bpp.lz \
	graphics/battle_anims/sprites/toxic_bubble.png.4bpp.lz \
	graphics/battle_anims/sprites/tri_attack_triangle.png.4bpp.lz \
	graphics/battle_anims/sprites/tri_attack_triangle.png.gbapal.lz \
	graphics/battle_anims/sprites/void_lines.png.4bpp.lz \
	graphics/battle_anims/sprites/void_lines.png.gbapal.lz \
	graphics/battle_anims/sprites/warm_rock.png.4bpp.lz \
	graphics/battle_anims/sprites/warm_rock.png.gbapal.lz \
	graphics/battle_anims/sprites/water_impact.png.4bpp.lz \
	graphics/battle_anims/sprites/water_impact.png.gbapal.lz \
	graphics/battle_anims/sprites/water_orb.png.4bpp.lz \
	graphics/battle_anims/sprites/weather_ball.png.4bpp.lz \
	graphics/battle_anims/sprites/weather_ball.png.gbapal.lz \
	graphics/battle_anims/sprites/web_thread.png.4bpp.lz \
	graphics/battle_anims/sprites/whip_hit.pal.gbapal.lz \
	graphics/battle_anims/sprites/whirlwind_lines.png.4bpp.lz \
	graphics/battle_anims/sprites/whirlwind_lines.png.gbapal.lz \
	graphics/battle_anims/sprites/white_circle_of_light.pal.gbapal.lz \
	graphics/battle_anims/sprites/white_feather.png.4bpp.lz \
	graphics/battle_anims/sprites/white_feather.png.gbapal.lz \
	graphics/battle_anims/sprites/white_shadow.png.4bpp.lz \
	graphics/battle_anims/sprites/white_shadow.png.gbapal.lz \
	graphics/battle_anims/sprites/wisp_fire.png.4bpp.lz \
	graphics/battle_anims/sprites/wisp_orb.png.4bpp.lz \
	graphics/battle_anims/sprites/wisp_orb.png.gbapal.lz \
	graphics/battle_anims/sprites/x_sign.png.4bpp.lz \
	graphics/battle_anims/sprites/yellow_star.png.4bpp.lz \
	graphics/battle_anims/sprites/yellow_star.png.gbapal.lz \
	graphics/battle_anims/stat_change/accuracy.pal.gbapal.lz \
	graphics/battle_anims/stat_change/attack.pal.gbapal.lz \
	graphics/battle_anims/stat_change/decrease.bin.lz \
	graphics/battle_anims/stat_change/defense.pal.gbapal.lz \
	graphics/battle_anims/stat_change/evasion.pal.gbapal.lz \
	graphics/battle_anims/stat_change/increase.bin.lz \
	graphics/battle_anims/stat_change/multiple.pal.gbapal.lz \
	graphics/battle_anims/stat_change/sp_attack.pal.gbapal.lz \
	graphics/battle_anims/stat_change/sp_defense.pal.gbapal.lz \
	graphics/battle_anims/stat_change/speed.pal.gbapal.lz \
	graphics/battle_anims/stat_change/tiles.png.4bpp.lz \
	graphics/battle_anims/unused/goosuto.bin.lz \
	graphics/battle_anims/unused/goosuto.png.4bpp.lz \
	graphics/battle_anims/unused/goosuto.png.gbapal.lz \
	graphics/battle_anims/unused/lights.bin.lz \
	graphics/battle_anims/unused/lights.png.4bpp.lz \
	graphics/battle_anims/unused/lights.png.gbapal.lz \
	graphics/battle_anims/unused/old_beatup.png.4bpp.lz \
	graphics/battle_anims/unused/old_beatup.png.gbapal.lz \
	graphics/battle_anims/unused/unknown_2.pal.gbapal.lz

JP_BATTLE_ANIM_REMAINING_INTERMEDIATES := graphics/battle_anims/backgrounds/attract.png.4bpp \
	graphics/battle_anims/backgrounds/attract.png.gbapal \
	graphics/battle_anims/backgrounds/aurora.png.4bpp \
	graphics/battle_anims/backgrounds/aurora.png.gbapal \
	graphics/battle_anims/backgrounds/bug.pal.gbapal \
	graphics/battle_anims/backgrounds/cosmic.png.4bpp \
	graphics/battle_anims/backgrounds/cosmic.png.gbapal \
	graphics/battle_anims/backgrounds/dark.png.4bpp \
	graphics/battle_anims/backgrounds/dark.png.gbapal \
	graphics/battle_anims/backgrounds/drill.png.4bpp \
	graphics/battle_anims/backgrounds/drill.png.gbapal \
	graphics/battle_anims/backgrounds/fissure.png.4bpp \
	graphics/battle_anims/backgrounds/fissure.png.gbapal \
	graphics/battle_anims/backgrounds/ghost.png.4bpp \
	graphics/battle_anims/backgrounds/ghost.png.gbapal \
	graphics/battle_anims/backgrounds/guillotine.png.4bpp \
	graphics/battle_anims/backgrounds/guillotine.png.gbapal \
	graphics/battle_anims/backgrounds/highspeed.png.4bpp \
	graphics/battle_anims/backgrounds/highspeed.png.gbapal \
	graphics/battle_anims/backgrounds/ice.png.4bpp \
	graphics/battle_anims/backgrounds/ice.png.gbapal \
	graphics/battle_anims/backgrounds/impact.png.4bpp \
	graphics/battle_anims/backgrounds/impact.png.gbapal \
	graphics/battle_anims/backgrounds/in_air.png.4bpp \
	graphics/battle_anims/backgrounds/in_air.png.gbapal \
	graphics/battle_anims/backgrounds/psychic.png.4bpp \
	graphics/battle_anims/backgrounds/psychic.png.gbapal \
	graphics/battle_anims/backgrounds/sandstorm_brew.png.4bpp \
	graphics/battle_anims/backgrounds/scary_face.png.4bpp \
	graphics/battle_anims/backgrounds/scary_face.png.gbapal \
	graphics/battle_anims/backgrounds/sky.pal.gbapal \
	graphics/battle_anims/backgrounds/solarbeam.pal.gbapal \
	graphics/battle_anims/backgrounds/thunder.png.4bpp \
	graphics/battle_anims/backgrounds/thunder.png.gbapal \
	graphics/battle_anims/backgrounds/water.png.4bpp \
	graphics/battle_anims/backgrounds/water.png.gbapal \
	graphics/battle_anims/backgrounds/water_muddy.pal.gbapal \
	graphics/battle_anims/masks/cure_bubbles.png.4bpp \
	graphics/battle_anims/masks/cure_bubbles.png.gbapal \
	graphics/battle_anims/masks/curse.png.4bpp \
	graphics/battle_anims/masks/light_beam.png.4bpp \
	graphics/battle_anims/masks/light_beam.png.gbapal \
	graphics/battle_anims/masks/metal_shine.png.4bpp \
	graphics/battle_anims/masks/metal_shine.png.gbapal \
	graphics/battle_anims/masks/unused_level_up.png_num_tiles_14__Wnum_tiles.4bpp \
	graphics/battle_anims/sprites/air_wave_2.png.4bpp \
	graphics/battle_anims/sprites/air_wave_2.png.gbapal \
	graphics/battle_anims/sprites/angel.png.4bpp \
	graphics/battle_anims/sprites/angel.png.gbapal \
	graphics/battle_anims/sprites/anger.png.4bpp \
	graphics/battle_anims/sprites/anger.png.gbapal \
	graphics/battle_anims/sprites/bell.png.4bpp \
	graphics/battle_anims/sprites/bell.png.gbapal \
	graphics/battle_anims/sprites/bird.png.4bpp \
	graphics/battle_anims/sprites/bird.png.gbapal \
	graphics/battle_anims/sprites/black_ball_2.png.4bpp \
	graphics/battle_anims/sprites/black_ball_2.png.gbapal \
	graphics/battle_anims/sprites/blue_light_wall.pal.gbapal \
	graphics/battle_anims/sprites/blue_orb.pal.gbapal \
	graphics/battle_anims/sprites/blue_ring.pal.gbapal \
	graphics/battle_anims/sprites/blue_ring_2.pal.gbapal \
	graphics/battle_anims/sprites/bluegreen_orb.png.4bpp \
	graphics/battle_anims/sprites/bluegreen_orb.png.gbapal \
	graphics/battle_anims/sprites/breaking_egg.png.4bpp \
	graphics/battle_anims/sprites/breaking_egg.png.gbapal \
	graphics/battle_anims/sprites/brown_orb.pal.gbapal \
	graphics/battle_anims/sprites/circle_impact.png.4bpp \
	graphics/battle_anims/sprites/circle_impact.png.gbapal \
	graphics/battle_anims/sprites/circle_of_light.png.4bpp \
	graphics/battle_anims/sprites/clamp.png.4bpp \
	graphics/battle_anims/sprites/confetti.png.4bpp \
	graphics/battle_anims/sprites/confetti.png.gbapal \
	graphics/battle_anims/sprites/conversion.png.4bpp \
	graphics/battle_anims/sprites/conversion.png.gbapal \
	graphics/battle_anims/sprites/cross_impact.png.4bpp \
	graphics/battle_anims/sprites/cross_impact.png.gbapal \
	graphics/battle_anims/sprites/cut.png.4bpp \
	graphics/battle_anims/sprites/devil.png.4bpp \
	graphics/battle_anims/sprites/devil.png.gbapal \
	graphics/battle_anims/sprites/dirt_mound.png.4bpp \
	graphics/battle_anims/sprites/dirt_mound.png.gbapal \
	graphics/battle_anims/sprites/eclipsing_orb.png.4bpp \
	graphics/battle_anims/sprites/eclipsing_orb.png.gbapal \
	graphics/battle_anims/sprites/electric_orbs.png.4bpp \
	graphics/battle_anims/sprites/electric_orbs.png.gbapal \
	graphics/battle_anims/sprites/electricity.png.4bpp \
	graphics/battle_anims/sprites/explosion.png.4bpp \
	graphics/battle_anims/sprites/explosion.png.gbapal \
	graphics/battle_anims/sprites/eye.png.4bpp \
	graphics/battle_anims/sprites/eye.png.gbapal \
	graphics/battle_anims/sprites/eye_sparkle.png.4bpp \
	graphics/battle_anims/sprites/eye_sparkle.png.gbapal \
	graphics/battle_anims/sprites/fang_attack.png.4bpp \
	graphics/battle_anims/sprites/fang_attack.png.gbapal \
	graphics/battle_anims/sprites/finger.png.4bpp \
	graphics/battle_anims/sprites/finger.png.gbapal \
	graphics/battle_anims/sprites/finger_2.png.4bpp \
	graphics/battle_anims/sprites/flat_rock.png.4bpp \
	graphics/battle_anims/sprites/flat_rock.png.gbapal \
	graphics/battle_anims/sprites/flower.4bpp \
	graphics/battle_anims/sprites/flower.pal.gbapal \
	graphics/battle_anims/sprites/flower_0.png.4bpp \
	graphics/battle_anims/sprites/flower_1.png.4bpp \
	graphics/battle_anims/sprites/flying_dirt.png.4bpp \
	graphics/battle_anims/sprites/flying_dirt.png.gbapal \
	graphics/battle_anims/sprites/focus_energy.png.4bpp \
	graphics/battle_anims/sprites/focus_energy.png.gbapal \
	graphics/battle_anims/sprites/gem_1.png.4bpp \
	graphics/battle_anims/sprites/gem_1.png.gbapal \
	graphics/battle_anims/sprites/gem_2.png.4bpp \
	graphics/battle_anims/sprites/gem_3.png.4bpp \
	graphics/battle_anims/sprites/ghostly_spirit.png.4bpp \
	graphics/battle_anims/sprites/ghostly_spirit.png.gbapal \
	graphics/battle_anims/sprites/glowy_blue_orb.pal.gbapal \
	graphics/battle_anims/sprites/glowy_green_orb.pal.gbapal \
	graphics/battle_anims/sprites/glowy_red_orb.png.4bpp \
	graphics/battle_anims/sprites/glowy_red_orb.png.gbapal \
	graphics/battle_anims/sprites/gold_ring.png.4bpp \
	graphics/battle_anims/sprites/gold_ring.png.gbapal \
	graphics/battle_anims/sprites/gold_stars.png.4bpp \
	graphics/battle_anims/sprites/gold_stars.png.gbapal \
	graphics/battle_anims/sprites/gray_light_wall.pal.gbapal \
	graphics/battle_anims/sprites/gray_orb.png.4bpp \
	graphics/battle_anims/sprites/gray_orb.png.gbapal \
	graphics/battle_anims/sprites/green_light_wall.png.4bpp \
	graphics/battle_anims/sprites/green_light_wall.png.gbapal \
	graphics/battle_anims/sprites/green_sparkle.png.4bpp \
	graphics/battle_anims/sprites/green_sparkle.png.gbapal \
	graphics/battle_anims/sprites/green_spike.png.4bpp \
	graphics/battle_anims/sprites/green_spike.png.gbapal \
	graphics/battle_anims/sprites/green_star.png.4bpp \
	graphics/battle_anims/sprites/green_star.png.gbapal \
	graphics/battle_anims/sprites/guard_ring.png.4bpp \
	graphics/battle_anims/sprites/guard_ring.png.gbapal \
	graphics/battle_anims/sprites/hail.png.4bpp \
	graphics/battle_anims/sprites/hail.png.gbapal \
	graphics/battle_anims/sprites/hands_and_feet.png.4bpp \
	graphics/battle_anims/sprites/hands_and_feet.png.gbapal \
	graphics/battle_anims/sprites/hollow_orb.png.4bpp \
	graphics/battle_anims/sprites/hollow_orb.png.gbapal \
	graphics/battle_anims/sprites/horn_hit_2.png.4bpp \
	graphics/battle_anims/sprites/horn_hit_2.png.gbapal \
	graphics/battle_anims/sprites/ice_crystals.4bpp \
	graphics/battle_anims/sprites/ice_crystals.pal.gbapal \
	graphics/battle_anims/sprites/ice_crystals_0.png.4bpp \
	graphics/battle_anims/sprites/ice_crystals_1.png.4bpp \
	graphics/battle_anims/sprites/ice_crystals_2.png.4bpp \
	graphics/battle_anims/sprites/ice_crystals_3.png.4bpp \
	graphics/battle_anims/sprites/ice_crystals_4.png.4bpp \
	graphics/battle_anims/sprites/ice_spikes.png.4bpp \
	graphics/battle_anims/sprites/icicle_spear.png.4bpp \
	graphics/battle_anims/sprites/icicle_spear.png.gbapal \
	graphics/battle_anims/sprites/impact.png.4bpp \
	graphics/battle_anims/sprites/impact.png.gbapal \
	graphics/battle_anims/sprites/item_bag.png.4bpp \
	graphics/battle_anims/sprites/item_bag.png.gbapal \
	graphics/battle_anims/sprites/jagged_music_note.png.4bpp \
	graphics/battle_anims/sprites/jagged_music_note.png.gbapal \
	graphics/battle_anims/sprites/large_fresh_egg.png.4bpp \
	graphics/battle_anims/sprites/large_fresh_egg.png.gbapal \
	graphics/battle_anims/sprites/letter_z.png.4bpp \
	graphics/battle_anims/sprites/letter_z.png.gbapal \
	graphics/battle_anims/sprites/lick.png.4bpp \
	graphics/battle_anims/sprites/lick.png.gbapal \
	graphics/battle_anims/sprites/lightbulb.png.4bpp \
	graphics/battle_anims/sprites/lightbulb.png.gbapal \
	graphics/battle_anims/sprites/lock_on.png.4bpp \
	graphics/battle_anims/sprites/lock_on.png.gbapal \
	graphics/battle_anims/sprites/magenta_heart.png.4bpp \
	graphics/battle_anims/sprites/magenta_heart.png.gbapal \
	graphics/battle_anims/sprites/magnifying_glass.png.4bpp \
	graphics/battle_anims/sprites/magnifying_glass.png.gbapal \
	graphics/battle_anims/sprites/metal_sound_waves.png.4bpp \
	graphics/battle_anims/sprites/metal_sound_waves.png.gbapal \
	graphics/battle_anims/sprites/meteor.png.4bpp \
	graphics/battle_anims/sprites/meteor.png.gbapal \
	graphics/battle_anims/sprites/milk_bottle.png.4bpp \
	graphics/battle_anims/sprites/milk_bottle.png.gbapal \
	graphics/battle_anims/sprites/mist_cloud.png.4bpp \
	graphics/battle_anims/sprites/mist_cloud.png.gbapal \
	graphics/battle_anims/sprites/moon.png.4bpp \
	graphics/battle_anims/sprites/moon.png.gbapal \
	graphics/battle_anims/sprites/movement_waves.png.4bpp \
	graphics/battle_anims/sprites/movement_waves.png.gbapal \
	graphics/battle_anims/sprites/mud_sand.4bpp \
	graphics/battle_anims/sprites/mud_sand.pal.gbapal \
	graphics/battle_anims/sprites/mud_sand_0.png.4bpp \
	graphics/battle_anims/sprites/mud_sand_1.png.4bpp \
	graphics/battle_anims/sprites/music_notes_2.pal.gbapal \
	graphics/battle_anims/sprites/music_notes_2.png.4bpp \
	graphics/battle_anims/sprites/nail.png.4bpp \
	graphics/battle_anims/sprites/nail.png.gbapal \
	graphics/battle_anims/sprites/noise_line.png.4bpp \
	graphics/battle_anims/sprites/opening_eye.png.4bpp \
	graphics/battle_anims/sprites/opening_eye.png.gbapal \
	graphics/battle_anims/sprites/orange_light_wall.pal.gbapal \
	graphics/battle_anims/sprites/orbs.png.4bpp \
	graphics/battle_anims/sprites/orbs.png.gbapal \
	graphics/battle_anims/sprites/pain_split.png.4bpp \
	graphics/battle_anims/sprites/pain_split.png.gbapal \
	graphics/battle_anims/sprites/particles.png.4bpp \
	graphics/battle_anims/sprites/paw_print.png.4bpp \
	graphics/battle_anims/sprites/paw_print.png.gbapal \
	graphics/battle_anims/sprites/pencil.png.4bpp \
	graphics/battle_anims/sprites/pencil.png.gbapal \
	graphics/battle_anims/sprites/pink_cloud.png.4bpp \
	graphics/battle_anims/sprites/pink_cloud.png.gbapal \
	graphics/battle_anims/sprites/pink_heart.pal.gbapal \
	graphics/battle_anims/sprites/pink_petal.png.4bpp \
	graphics/battle_anims/sprites/pink_petal.png.gbapal \
	graphics/battle_anims/sprites/poison_bubble.png.4bpp \
	graphics/battle_anims/sprites/poison_bubble.png.gbapal \
	graphics/battle_anims/sprites/pokeball.png.4bpp \
	graphics/battle_anims/sprites/pokeball.png.gbapal \
	graphics/battle_anims/sprites/pokeblock.png.4bpp \
	graphics/battle_anims/sprites/pokeblock.png.gbapal \
	graphics/battle_anims/sprites/protect.png.4bpp \
	graphics/battle_anims/sprites/protect.png.gbapal \
	graphics/battle_anims/sprites/punch_impact.png.4bpp \
	graphics/battle_anims/sprites/punch_impact.png.gbapal \
	graphics/battle_anims/sprites/purple_flame.png.4bpp \
	graphics/battle_anims/sprites/purple_flame.png.gbapal \
	graphics/battle_anims/sprites/purple_gas_cloud.pal.gbapal \
	graphics/battle_anims/sprites/purple_hand_outline.png.4bpp \
	graphics/battle_anims/sprites/purple_hand_outline.png.gbapal \
	graphics/battle_anims/sprites/purple_ring.pal.gbapal \
	graphics/battle_anims/sprites/purple_scratch.png.4bpp \
	graphics/battle_anims/sprites/purple_scratch.png.gbapal \
	graphics/battle_anims/sprites/purple_swipe.png.4bpp \
	graphics/battle_anims/sprites/rainbow_rings.png.4bpp \
	graphics/battle_anims/sprites/rainbow_rings.png.gbapal \
	graphics/battle_anims/sprites/rapid_spin.png.4bpp \
	graphics/battle_anims/sprites/rapid_spin.png.gbapal \
	graphics/battle_anims/sprites/razor_leaf.png.4bpp \
	graphics/battle_anims/sprites/razor_leaf.png.gbapal \
	graphics/battle_anims/sprites/recycle.png.4bpp \
	graphics/battle_anims/sprites/recycle.png.gbapal \
	graphics/battle_anims/sprites/red_ball.png.4bpp \
	graphics/battle_anims/sprites/red_ball.png.gbapal \
	graphics/battle_anims/sprites/red_heart.pal.gbapal \
	graphics/battle_anims/sprites/red_light_wall.pal.gbapal \
	graphics/battle_anims/sprites/red_orb.png.4bpp \
	graphics/battle_anims/sprites/red_orb.png.gbapal \
	graphics/battle_anims/sprites/red_orb_2.pal.gbapal \
	graphics/battle_anims/sprites/red_particles.png.4bpp \
	graphics/battle_anims/sprites/red_particles.png.gbapal \
	graphics/battle_anims/sprites/roots.png.4bpp \
	graphics/battle_anims/sprites/roots.png.gbapal \
	graphics/battle_anims/sprites/round_shadow.png.4bpp \
	graphics/battle_anims/sprites/round_shadow.png.gbapal \
	graphics/battle_anims/sprites/round_white_halo.png.4bpp \
	graphics/battle_anims/sprites/round_white_halo.png.gbapal \
	graphics/battle_anims/sprites/scratch.png.4bpp \
	graphics/battle_anims/sprites/shadow_ball.png.4bpp \
	graphics/battle_anims/sprites/shadow_ball.png.gbapal \
	graphics/battle_anims/sprites/sharp_teeth.png.4bpp \
	graphics/battle_anims/sprites/sharp_teeth.png.gbapal \
	graphics/battle_anims/sprites/shock_3.png.4bpp \
	graphics/battle_anims/sprites/shock_3.png.gbapal \
	graphics/battle_anims/sprites/slam_hit_2.png.4bpp \
	graphics/battle_anims/sprites/slam_hit_2.png.gbapal \
	graphics/battle_anims/sprites/slash.png.4bpp \
	graphics/battle_anims/sprites/slash.png.gbapal \
	graphics/battle_anims/sprites/slash_2.pal.gbapal \
	graphics/battle_anims/sprites/sleep_powder.pal.gbapal \
	graphics/battle_anims/sprites/small_bubbles.png.4bpp \
	graphics/battle_anims/sprites/small_bubbles.png.gbapal \
	graphics/battle_anims/sprites/small_red_eye.png.4bpp \
	graphics/battle_anims/sprites/small_red_eye.png.gbapal \
	graphics/battle_anims/sprites/smellingsalt_effect.png.4bpp \
	graphics/battle_anims/sprites/smellingsalt_effect.png.gbapal \
	graphics/battle_anims/sprites/smokescreen_impact.png.4bpp \
	graphics/battle_anims/sprites/smokescreen_impact.png.gbapal \
	graphics/battle_anims/sprites/snore_z.png.4bpp \
	graphics/battle_anims/sprites/snore_z.png.gbapal \
	graphics/battle_anims/sprites/spark.4bpp \
	graphics/battle_anims/sprites/spark.pal.gbapal \
	graphics/battle_anims/sprites/spark_0.png.4bpp \
	graphics/battle_anims/sprites/spark_1.png.4bpp \
	graphics/battle_anims/sprites/spark_h.png.4bpp \
	graphics/battle_anims/sprites/sparkle_6.png.4bpp \
	graphics/battle_anims/sprites/sparkle_6.png.gbapal \
	graphics/battle_anims/sprites/speed_dust.png.4bpp \
	graphics/battle_anims/sprites/speed_dust.png.gbapal \
	graphics/battle_anims/sprites/sphere_to_cube.png.4bpp \
	graphics/battle_anims/sprites/sphere_to_cube.png.gbapal \
	graphics/battle_anims/sprites/spider_web.png.4bpp \
	graphics/battle_anims/sprites/spiral.png.4bpp \
	graphics/battle_anims/sprites/spiral.png.gbapal \
	graphics/battle_anims/sprites/splash.png.4bpp \
	graphics/battle_anims/sprites/splash.png.gbapal \
	graphics/battle_anims/sprites/spore.png.4bpp \
	graphics/battle_anims/sprites/spore.png.gbapal \
	graphics/battle_anims/sprites/spotlight.png.4bpp \
	graphics/battle_anims/sprites/string.png.4bpp \
	graphics/battle_anims/sprites/string.png.gbapal \
	graphics/battle_anims/sprites/stun_spore.pal.gbapal \
	graphics/battle_anims/sprites/substitute.png.4bpp \
	graphics/battle_anims/sprites/substitute.png.gbapal \
	graphics/battle_anims/sprites/substitute_back.png.4bpp \
	graphics/battle_anims/sprites/sunlight.png.4bpp \
	graphics/battle_anims/sprites/sunlight.png.gbapal \
	graphics/battle_anims/sprites/sweat_bead.png.4bpp \
	graphics/battle_anims/sprites/sweat_drop.png.4bpp \
	graphics/battle_anims/sprites/sweat_drop.png.gbapal \
	graphics/battle_anims/sprites/swipe.png.4bpp \
	graphics/battle_anims/sprites/swipe.png.gbapal \
	graphics/battle_anims/sprites/tag_hand.png.4bpp \
	graphics/battle_anims/sprites/teal_alert.png.4bpp \
	graphics/battle_anims/sprites/teal_alert.png.gbapal \
	graphics/battle_anims/sprites/tendrils.png.4bpp \
	graphics/battle_anims/sprites/tendrils.png.gbapal \
	graphics/battle_anims/sprites/thin_ring.png.4bpp \
	graphics/battle_anims/sprites/thin_ring.png.gbapal \
	graphics/battle_anims/sprites/thought_bubble.png.4bpp \
	graphics/battle_anims/sprites/thought_bubble.png.gbapal \
	graphics/battle_anims/sprites/torn_metal.png.4bpp \
	graphics/battle_anims/sprites/toxic_bubble.png.4bpp \
	graphics/battle_anims/sprites/tri_attack_triangle.png.4bpp \
	graphics/battle_anims/sprites/tri_attack_triangle.png.gbapal \
	graphics/battle_anims/sprites/void_lines.png.4bpp \
	graphics/battle_anims/sprites/void_lines.png.gbapal \
	graphics/battle_anims/sprites/warm_rock.png.4bpp \
	graphics/battle_anims/sprites/warm_rock.png.gbapal \
	graphics/battle_anims/sprites/water_impact.png.4bpp \
	graphics/battle_anims/sprites/water_impact.png.gbapal \
	graphics/battle_anims/sprites/water_orb.png.4bpp \
	graphics/battle_anims/sprites/weather_ball.png.4bpp \
	graphics/battle_anims/sprites/weather_ball.png.gbapal \
	graphics/battle_anims/sprites/web_thread.png.4bpp \
	graphics/battle_anims/sprites/whip_hit.pal.gbapal \
	graphics/battle_anims/sprites/whirlwind_lines.png.4bpp \
	graphics/battle_anims/sprites/whirlwind_lines.png.gbapal \
	graphics/battle_anims/sprites/white_circle_of_light.pal.gbapal \
	graphics/battle_anims/sprites/white_feather.png.4bpp \
	graphics/battle_anims/sprites/white_feather.png.gbapal \
	graphics/battle_anims/sprites/white_shadow.png.4bpp \
	graphics/battle_anims/sprites/white_shadow.png.gbapal \
	graphics/battle_anims/sprites/wisp_fire.png.4bpp \
	graphics/battle_anims/sprites/wisp_orb.png.4bpp \
	graphics/battle_anims/sprites/wisp_orb.png.gbapal \
	graphics/battle_anims/sprites/x_sign.png.4bpp \
	graphics/battle_anims/sprites/yellow_star.png.4bpp \
	graphics/battle_anims/sprites/yellow_star.png.gbapal \
	graphics/battle_anims/stat_change/accuracy.pal.gbapal \
	graphics/battle_anims/stat_change/attack.pal.gbapal \
	graphics/battle_anims/stat_change/defense.pal.gbapal \
	graphics/battle_anims/stat_change/evasion.pal.gbapal \
	graphics/battle_anims/stat_change/multiple.pal.gbapal \
	graphics/battle_anims/stat_change/sp_attack.pal.gbapal \
	graphics/battle_anims/stat_change/sp_defense.pal.gbapal \
	graphics/battle_anims/stat_change/speed.pal.gbapal \
	graphics/battle_anims/stat_change/tiles.png.4bpp \
	graphics/battle_anims/unused/goosuto.png.4bpp \
	graphics/battle_anims/unused/goosuto.png.gbapal \
	graphics/battle_anims/unused/lights.png.4bpp \
	graphics/battle_anims/unused/lights.png.gbapal \
	graphics/battle_anims/unused/old_beatup.png.4bpp \
	graphics/battle_anims/unused/old_beatup.png.gbapal \
	graphics/battle_anims/unused/unknown_2.pal.gbapal

$(filter %.png.4bpp,$(JP_BATTLE_ANIM_REMAINING_INTERMEDIATES)): %.png.4bpp: %.png Makefile | tools
	$(GFX) $< $@

$(filter %.png.gbapal,$(JP_BATTLE_ANIM_REMAINING_INTERMEDIATES)): %.png.gbapal: %.png Makefile | tools
	$(GFX) $< $@

$(filter %.pal.gbapal,$(JP_BATTLE_ANIM_REMAINING_INTERMEDIATES)): %.pal.gbapal: %.pal Makefile | tools
	$(GFX) $< $@

graphics/battle_anims/masks/unused_level_up.png_num_tiles_14__Wnum_tiles.4bpp: graphics/battle_anims/masks/unused_level_up.png Makefile | tools
	$(GFX) $< $@ -num_tiles 14 -Wnum_tiles

graphics/battle_anims/sprites/ice_crystals.4bpp: graphics/battle_anims/sprites/ice_crystals_0.png.4bpp graphics/battle_anims/sprites/ice_crystals_1.png.4bpp graphics/battle_anims/sprites/ice_crystals_2.png.4bpp graphics/battle_anims/sprites/ice_crystals_3.png.4bpp graphics/battle_anims/sprites/ice_crystals_4.png.4bpp Makefile
	cat $(filter %.4bpp,$^) >$@

graphics/battle_anims/sprites/mud_sand.4bpp: graphics/battle_anims/sprites/mud_sand_0.png.4bpp graphics/battle_anims/sprites/mud_sand_1.png.4bpp Makefile
	cat $(filter %.4bpp,$^) >$@

graphics/battle_anims/sprites/flower.4bpp: graphics/battle_anims/sprites/flower_0.png.4bpp graphics/battle_anims/sprites/flower_1.png.4bpp Makefile
	cat $(filter %.4bpp,$^) >$@

graphics/battle_anims/sprites/spark.4bpp: graphics/battle_anims/sprites/spark_0.png.4bpp graphics/battle_anims/sprites/spark_1.png.4bpp Makefile
	cat $(filter %.4bpp,$^) >$@

$(JP_BATTLE_ANIM_REMAINING_ASSETS): %.lz: % Makefile | tools
	$(GFX) $< $@

$(C_BUILDDIR)/graphics.o: $(JP_BATTLE_ANIM_REMAINING_ASSETS)

JP_CONTEST_ASSETS := graphics/contest/applause.png.4bpp.lz \
	graphics/contest/applause_meter.png.4bpp \
	graphics/contest/audience.bin.lz \
	graphics/contest/audience.png.4bpp.lz \
	graphics/contest/curtain.bin.lz \
	graphics/contest/faces.png.4bpp.lz \
	graphics/contest/interface.bin.lz \
	graphics/contest/interface.png.4bpp.lz \
	graphics/contest/interface.png.gbapal.lz \
	graphics/contest/japanese/audience.bin.lz \
	graphics/contest/japanese/bg.bin.lz \
	graphics/contest/japanese/composite_1.4bpp.lz \
	graphics/contest/japanese/composite_2.4bpp.lz \
	graphics/contest/japanese/interface.bin.lz \
	graphics/contest/japanese/palette.pal.gbapal.lz \
	graphics/contest/japanese/voltage.png.gbapal.lz \
	graphics/contest/japanese/voltage.png_num_tiles_36__Wnum_tiles.4bpp.lz \
	graphics/contest/japanese/windows.bin.lz \
	graphics/contest/judge.png.4bpp.lz \
	graphics/contest/judge.png.gbapal.lz \
	graphics/contest/judge_symbols.png.4bpp.lz \
	graphics/contest/judge_symbols.png.gbapal.lz \
	graphics/contest/nextturn.png.4bpp.lz \
	graphics/contest/nextturn.png.gbapal \
	graphics/contest/nextturn_numbers.png.4bpp \
	graphics/contest/nextturn_random.png.4bpp \
	graphics/contest/results_screen/bg.bin.lz \
	graphics/contest/results_screen/interface.bin.lz \
	graphics/contest/results_screen/tiles.png.4bpp.lz \
	graphics/contest/results_screen/tiles.png.gbapal.lz \
	graphics/contest/results_screen/winner_banner.bin.lz \
	graphics/contest/slider_heart.png.4bpp

JP_CONTEST_INTERMEDIATES := graphics/contest/applause.png.4bpp \
	graphics/contest/audience.png.4bpp \
	graphics/contest/faces.png.4bpp \
	graphics/contest/interface.png.4bpp \
	graphics/contest/interface.png.gbapal \
	graphics/contest/japanese/audience.png.4bpp \
	graphics/contest/japanese/composite_1.4bpp \
	graphics/contest/japanese/composite_2.4bpp \
	graphics/contest/japanese/floor.png.4bpp \
	graphics/contest/japanese/frame_1.png.4bpp \
	graphics/contest/japanese/frame_2.png.4bpp \
	graphics/contest/japanese/interface.png.4bpp \
	graphics/contest/japanese/letters.png.4bpp \
	graphics/contest/japanese/meter.png.4bpp \
	graphics/contest/japanese/numbers.png.4bpp \
	graphics/contest/japanese/palette.pal.gbapal \
	graphics/contest/japanese/symbols.png.4bpp \
	graphics/contest/japanese/voltage.png.gbapal \
	graphics/contest/japanese/voltage.png_num_tiles_36__Wnum_tiles.4bpp \
	graphics/contest/judge.png.4bpp \
	graphics/contest/judge.png.gbapal \
	graphics/contest/judge_symbols.png.4bpp \
	graphics/contest/judge_symbols.png.gbapal \
	graphics/contest/nextturn.png.4bpp \
	graphics/contest/results_screen/tiles.png.4bpp \
	graphics/contest/results_screen/tiles.png.gbapal

graphics/contest/applause.png.4bpp graphics/contest/applause_meter.png.4bpp graphics/contest/audience.png.4bpp graphics/contest/faces.png.4bpp graphics/contest/interface.png.4bpp graphics/contest/japanese/audience.png.4bpp graphics/contest/japanese/floor.png.4bpp graphics/contest/japanese/frame_1.png.4bpp graphics/contest/japanese/frame_2.png.4bpp graphics/contest/japanese/interface.png.4bpp graphics/contest/japanese/letters.png.4bpp graphics/contest/japanese/meter.png.4bpp graphics/contest/japanese/numbers.png.4bpp graphics/contest/japanese/symbols.png.4bpp graphics/contest/judge.png.4bpp graphics/contest/judge_symbols.png.4bpp graphics/contest/nextturn.png.4bpp graphics/contest/nextturn_numbers.png.4bpp graphics/contest/nextturn_random.png.4bpp graphics/contest/results_screen/tiles.png.4bpp graphics/contest/slider_heart.png.4bpp: %.png.4bpp: %.png Makefile | tools
	$(GFX) $< $@

graphics/contest/interface.png.gbapal graphics/contest/japanese/voltage.png.gbapal graphics/contest/judge.png.gbapal graphics/contest/judge_symbols.png.gbapal graphics/contest/nextturn.png.gbapal graphics/contest/results_screen/tiles.png.gbapal: %.png.gbapal: %.png Makefile | tools
	$(GFX) $< $@

graphics/contest/japanese/palette.pal.gbapal: %.pal.gbapal: %.pal Makefile | tools
	$(GFX) $< $@

graphics/contest/japanese/voltage.png_num_tiles_36__Wnum_tiles.4bpp: graphics/contest/japanese/voltage.png Makefile | tools
	$(GFX) $< $@ -num_tiles 36 -Wnum_tiles

graphics/contest/japanese/composite_1.4bpp: graphics/contest/japanese/frame_1.png.4bpp graphics/contest/japanese/floor.png.4bpp graphics/contest/japanese/frame_2.png.4bpp graphics/contest/japanese/symbols.png.4bpp graphics/contest/japanese/meter.png.4bpp graphics/contest/japanese/letters.png.4bpp graphics/contest/japanese/numbers.png.4bpp Makefile
	cat $(filter %.4bpp,$^) >$@

graphics/contest/japanese/composite_2.4bpp: graphics/contest/japanese/interface.png.4bpp graphics/contest/japanese/audience.png.4bpp Makefile
	cat $(filter %.4bpp,$^) >$@

$(filter %.lz,$(JP_CONTEST_ASSETS)): %.lz: % Makefile | tools
	$(GFX) $< $@

$(C_BUILDDIR)/graphics.o: $(JP_CONTEST_ASSETS)

JP_CONTEST_RESULTS_ASSETS := graphics/contest/results_screen/text_window.pal.gbapal graphics/contest/results_screen/text_window.png.4bpp graphics/interface/blank.pal.gbapal

graphics/contest/results_screen/text_window.png.4bpp: %.png.4bpp: %.png Makefile | tools
	$(GFX) $< $@

graphics/contest/results_screen/text_window.pal.gbapal graphics/interface/blank.pal.gbapal: %.pal.gbapal: %.pal Makefile | tools
	$(GFX) $< $@

$(C_BUILDDIR)/contest_util.o: include/graphics.h include/sprite.h include/bg.h include/window.h include/util.h $(JP_CONTEST_RESULTS_ASSETS)

JP_ITEM_ICON_ASSETS := graphics/items/icon_palettes/acro_bike.pal.gbapal.lz \
	graphics/items/icon_palettes/aguav_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/amulet_coin.pal.gbapal.lz \
	graphics/items/icon_palettes/antidote.pal.gbapal.lz \
	graphics/items/icon_palettes/apicot_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/aspear_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/aurora_ticket.pal.gbapal.lz \
	graphics/items/icon_palettes/awakening.pal.gbapal.lz \
	graphics/items/icon_palettes/bead_mail.pal.gbapal.lz \
	graphics/items/icon_palettes/belue_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/berry_juice.pal.gbapal.lz \
	graphics/items/icon_palettes/berry_pouch.pal.gbapal.lz \
	graphics/items/icon_palettes/bicycle.pal.gbapal.lz \
	graphics/items/icon_palettes/bike_voucher.pal.gbapal.lz \
	graphics/items/icon_palettes/black_flute.pal.gbapal.lz \
	graphics/items/icon_palettes/black_type_enhancing_item.pal.gbapal.lz \
	graphics/items/icon_palettes/blue_flute.pal.gbapal.lz \
	graphics/items/icon_palettes/blue_orb.pal.gbapal.lz \
	graphics/items/icon_palettes/blue_scarf.pal.gbapal.lz \
	graphics/items/icon_palettes/blue_shard.pal.gbapal.lz \
	graphics/items/icon_palettes/bluk_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/bright_powder.pal.gbapal.lz \
	graphics/items/icon_palettes/burn_heal.pal.gbapal.lz \
	graphics/items/icon_palettes/calcium.pal.gbapal.lz \
	graphics/items/icon_palettes/carbos.pal.gbapal.lz \
	graphics/items/icon_palettes/card_key.pal.gbapal.lz \
	graphics/items/icon_palettes/charcoal.pal.gbapal.lz \
	graphics/items/icon_palettes/cheri_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/chesto_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/choice_band.pal.gbapal.lz \
	graphics/items/icon_palettes/cleanse_tag.pal.gbapal.lz \
	graphics/items/icon_palettes/coin_case.pal.gbapal.lz \
	graphics/items/icon_palettes/contest_pass.pal.gbapal.lz \
	graphics/items/icon_palettes/cornn_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/dark_tm_hm.pal.gbapal.lz \
	graphics/items/icon_palettes/deep_sea_scale.pal.gbapal.lz \
	graphics/items/icon_palettes/deep_sea_tooth.pal.gbapal.lz \
	graphics/items/icon_palettes/devon_goods.pal.gbapal.lz \
	graphics/items/icon_palettes/devon_scope.pal.gbapal.lz \
	graphics/items/icon_palettes/dire_hit.pal.gbapal.lz \
	graphics/items/icon_palettes/dive_ball.pal.gbapal.lz \
	graphics/items/icon_palettes/dragon_fang.pal.gbapal.lz \
	graphics/items/icon_palettes/dragon_scale.pal.gbapal.lz \
	graphics/items/icon_palettes/dragon_tm_hm.pal.gbapal.lz \
	graphics/items/icon_palettes/dream_mail.pal.gbapal.lz \
	graphics/items/icon_palettes/durin_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/electric_tm_hm.pal.gbapal.lz \
	graphics/items/icon_palettes/elixir.pal.gbapal.lz \
	graphics/items/icon_palettes/energy_powder.pal.gbapal.lz \
	graphics/items/icon_palettes/energy_root.pal.gbapal.lz \
	graphics/items/icon_palettes/enigma_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/eon_ticket.pal.gbapal.lz \
	graphics/items/icon_palettes/escape_rope.pal.gbapal.lz \
	graphics/items/icon_palettes/ether.pal.gbapal.lz \
	graphics/items/icon_palettes/everstone.pal.gbapal.lz \
	graphics/items/icon_palettes/exp_share.pal.gbapal.lz \
	graphics/items/icon_palettes/fab_mail.pal.gbapal.lz \
	graphics/items/icon_palettes/fame_checker.pal.gbapal.lz \
	graphics/items/icon_palettes/fighting_tm_hm.pal.gbapal.lz \
	graphics/items/icon_palettes/figy_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/fire_stone.pal.gbapal.lz \
	graphics/items/icon_palettes/fire_tm_hm.pal.gbapal.lz \
	graphics/items/icon_palettes/fluffy_tail.pal.gbapal.lz \
	graphics/items/icon_palettes/flying_tm_hm.pal.gbapal.lz \
	graphics/items/icon_palettes/focus_band.pal.gbapal.lz \
	graphics/items/icon_palettes/fresh_water.pal.gbapal.lz \
	graphics/items/icon_palettes/full_heal.pal.gbapal.lz \
	graphics/items/icon_palettes/full_restore.pal.gbapal.lz \
	graphics/items/icon_palettes/ganlon_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/ghost_tm_hm.pal.gbapal.lz \
	graphics/items/icon_palettes/glitter_mail.pal.gbapal.lz \
	graphics/items/icon_palettes/go_goggles.pal.gbapal.lz \
	graphics/items/icon_palettes/gold_teeth.pal.gbapal.lz \
	graphics/items/icon_palettes/good_rod.pal.gbapal.lz \
	graphics/items/icon_palettes/grass_tm_hm.pal.gbapal.lz \
	graphics/items/icon_palettes/great_ball.pal.gbapal.lz \
	graphics/items/icon_palettes/green_scarf.pal.gbapal.lz \
	graphics/items/icon_palettes/green_shard.pal.gbapal.lz \
	graphics/items/icon_palettes/grepa_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/ground_tm_hm.pal.gbapal.lz \
	graphics/items/icon_palettes/guard_spec.pal.gbapal.lz \
	graphics/items/icon_palettes/harbor_mail.pal.gbapal.lz \
	graphics/items/icon_palettes/hard_stone.pal.gbapal.lz \
	graphics/items/icon_palettes/heal_powder.pal.gbapal.lz \
	graphics/items/icon_palettes/heart_scale.pal.gbapal.lz \
	graphics/items/icon_palettes/hoenn_fossil.pal.gbapal.lz \
	graphics/items/icon_palettes/hondew_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/hp_up.pal.gbapal.lz \
	graphics/items/icon_palettes/hyper_potion.pal.gbapal.lz \
	graphics/items/icon_palettes/iapapa_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/ice_heal.pal.gbapal.lz \
	graphics/items/icon_palettes/ice_tm_hm.pal.gbapal.lz \
	graphics/items/icon_palettes/iron.pal.gbapal.lz \
	graphics/items/icon_palettes/itemfinder.pal.gbapal.lz \
	graphics/items/icon_palettes/kanto_fossil.pal.gbapal.lz \
	graphics/items/icon_palettes/kelpsy_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/key.pal.gbapal.lz \
	graphics/items/icon_palettes/kings_rock.pal.gbapal.lz \
	graphics/items/icon_palettes/lansat_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/lava_cookie_and_letter.pal.gbapal.lz \
	graphics/items/icon_palettes/lax_incense.pal.gbapal.lz \
	graphics/items/icon_palettes/leaf_stone.pal.gbapal.lz \
	graphics/items/icon_palettes/leftovers.pal.gbapal.lz \
	graphics/items/icon_palettes/lemonade.pal.gbapal.lz \
	graphics/items/icon_palettes/leppa_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/liechi_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/light_ball.pal.gbapal.lz \
	graphics/items/icon_palettes/lucky_egg.pal.gbapal.lz \
	graphics/items/icon_palettes/lucky_punch.pal.gbapal.lz \
	graphics/items/icon_palettes/lum_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/luxury_ball.pal.gbapal.lz \
	graphics/items/icon_palettes/mach_bike.pal.gbapal.lz \
	graphics/items/icon_palettes/macho_brace.pal.gbapal.lz \
	graphics/items/icon_palettes/magma_emblem.pal.gbapal.lz \
	graphics/items/icon_palettes/magnet.pal.gbapal.lz \
	graphics/items/icon_palettes/mago_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/magost_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/master_ball.pal.gbapal.lz \
	graphics/items/icon_palettes/max_elixir.pal.gbapal.lz \
	graphics/items/icon_palettes/max_ether.pal.gbapal.lz \
	graphics/items/icon_palettes/max_potion.pal.gbapal.lz \
	graphics/items/icon_palettes/max_repel.pal.gbapal.lz \
	graphics/items/icon_palettes/mech_mail.pal.gbapal.lz \
	graphics/items/icon_palettes/mental_herb.pal.gbapal.lz \
	graphics/items/icon_palettes/metal_coat.pal.gbapal.lz \
	graphics/items/icon_palettes/metal_powder.pal.gbapal.lz \
	graphics/items/icon_palettes/meteorite.pal.gbapal.lz \
	graphics/items/icon_palettes/miracle_seed.pal.gbapal.lz \
	graphics/items/icon_palettes/moomoo_milk.pal.gbapal.lz \
	graphics/items/icon_palettes/moon_stone.pal.gbapal.lz \
	graphics/items/icon_palettes/mushroom.pal.gbapal.lz \
	graphics/items/icon_palettes/mystic_ticket.pal.gbapal.lz \
	graphics/items/icon_palettes/mystic_water.pal.gbapal.lz \
	graphics/items/icon_palettes/nanab_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/nest_ball.pal.gbapal.lz \
	graphics/items/icon_palettes/net_ball.pal.gbapal.lz \
	graphics/items/icon_palettes/never_melt_ice.pal.gbapal.lz \
	graphics/items/icon_palettes/nomel_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/normal_tm_hm.pal.gbapal.lz \
	graphics/items/icon_palettes/nugget.pal.gbapal.lz \
	graphics/items/icon_palettes/oaks_parcel.pal.gbapal.lz \
	graphics/items/icon_palettes/old_amber.pal.gbapal.lz \
	graphics/items/icon_palettes/old_key.pal.gbapal.lz \
	graphics/items/icon_palettes/old_rod.pal.gbapal.lz \
	graphics/items/icon_palettes/old_sea_map.pal.gbapal.lz \
	graphics/items/icon_palettes/oran_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/orange_mail.pal.gbapal.lz \
	graphics/items/icon_palettes/pamtre_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/paralyze_heal.pal.gbapal.lz \
	graphics/items/icon_palettes/pearl.pal.gbapal.lz \
	graphics/items/icon_palettes/pecha_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/persim_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/petaya_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/pinap_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/pink_scarf.pal.gbapal.lz \
	graphics/items/icon_palettes/poison_barb.pal.gbapal.lz \
	graphics/items/icon_palettes/poison_tm_hm.pal.gbapal.lz \
	graphics/items/icon_palettes/poke_ball.pal.gbapal.lz \
	graphics/items/icon_palettes/poke_doll.pal.gbapal.lz \
	graphics/items/icon_palettes/poke_flute.pal.gbapal.lz \
	graphics/items/icon_palettes/pokeblock_case.pal.gbapal.lz \
	graphics/items/icon_palettes/pomeg_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/potion.pal.gbapal.lz \
	graphics/items/icon_palettes/powder_jar.pal.gbapal.lz \
	graphics/items/icon_palettes/pp_max.pal.gbapal.lz \
	graphics/items/icon_palettes/pp_up.pal.gbapal.lz \
	graphics/items/icon_palettes/protein.pal.gbapal.lz \
	graphics/items/icon_palettes/psychic_tm_hm.pal.gbapal.lz \
	graphics/items/icon_palettes/qualot_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/question_mark.pal.gbapal.lz \
	graphics/items/icon_palettes/quick_claw.pal.gbapal.lz \
	graphics/items/icon_palettes/rabuta_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/rainbow_pass.pal.gbapal.lz \
	graphics/items/icon_palettes/rare_candy.pal.gbapal.lz \
	graphics/items/icon_palettes/rawst_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/razz_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/red_flute.pal.gbapal.lz \
	graphics/items/icon_palettes/red_orb.pal.gbapal.lz \
	graphics/items/icon_palettes/red_scarf.pal.gbapal.lz \
	graphics/items/icon_palettes/red_shard.pal.gbapal.lz \
	graphics/items/icon_palettes/repeat_ball.pal.gbapal.lz \
	graphics/items/icon_palettes/repel.pal.gbapal.lz \
	graphics/items/icon_palettes/retro_mail.pal.gbapal.lz \
	graphics/items/icon_palettes/return_to_field_arrow.pal.gbapal.lz \
	graphics/items/icon_palettes/revival_herb.pal.gbapal.lz \
	graphics/items/icon_palettes/revive.pal.gbapal.lz \
	graphics/items/icon_palettes/rock_tm_hm.pal.gbapal.lz \
	graphics/items/icon_palettes/ruby.pal.gbapal.lz \
	graphics/items/icon_palettes/sacred_ash.pal.gbapal.lz \
	graphics/items/icon_palettes/safari_ball.pal.gbapal.lz \
	graphics/items/icon_palettes/salac_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/sapphire.pal.gbapal.lz \
	graphics/items/icon_palettes/scanner.pal.gbapal.lz \
	graphics/items/icon_palettes/scope_lens.pal.gbapal.lz \
	graphics/items/icon_palettes/sea_incense.pal.gbapal.lz \
	graphics/items/icon_palettes/secret_key.pal.gbapal.lz \
	graphics/items/icon_palettes/shadow_mail.pal.gbapal.lz \
	graphics/items/icon_palettes/sharp_beak.pal.gbapal.lz \
	graphics/items/icon_palettes/shell.pal.gbapal.lz \
	graphics/items/icon_palettes/shoal_salt.pal.gbapal.lz \
	graphics/items/icon_palettes/silk_scarf.pal.gbapal.lz \
	graphics/items/icon_palettes/silph_scope.pal.gbapal.lz \
	graphics/items/icon_palettes/silver_powder.pal.gbapal.lz \
	graphics/items/icon_palettes/sitrus_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/smoke_ball.pal.gbapal.lz \
	graphics/items/icon_palettes/soda_pop.pal.gbapal.lz \
	graphics/items/icon_palettes/soft_sand.pal.gbapal.lz \
	graphics/items/icon_palettes/soot_sack.pal.gbapal.lz \
	graphics/items/icon_palettes/soothe_bell.pal.gbapal.lz \
	graphics/items/icon_palettes/soul_dew.pal.gbapal.lz \
	graphics/items/icon_palettes/spell_tag.pal.gbapal.lz \
	graphics/items/icon_palettes/spelon_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/ss_ticket.pal.gbapal.lz \
	graphics/items/icon_palettes/star.pal.gbapal.lz \
	graphics/items/icon_palettes/starf_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/steel_tm_hm.pal.gbapal.lz \
	graphics/items/icon_palettes/stick.pal.gbapal.lz \
	graphics/items/icon_palettes/sun_stone.pal.gbapal.lz \
	graphics/items/icon_palettes/super_potion.pal.gbapal.lz \
	graphics/items/icon_palettes/super_repel.pal.gbapal.lz \
	graphics/items/icon_palettes/super_rod.pal.gbapal.lz \
	graphics/items/icon_palettes/tamato_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/tea.pal.gbapal.lz \
	graphics/items/icon_palettes/teachy_tv.pal.gbapal.lz \
	graphics/items/icon_palettes/thick_club.pal.gbapal.lz \
	graphics/items/icon_palettes/thunder_stone.pal.gbapal.lz \
	graphics/items/icon_palettes/tm_case.pal.gbapal.lz \
	graphics/items/icon_palettes/town_map.pal.gbapal.lz \
	graphics/items/icon_palettes/tri_pass.pal.gbapal.lz \
	graphics/items/icon_palettes/tropic_mail.pal.gbapal.lz \
	graphics/items/icon_palettes/twisted_spoon.pal.gbapal.lz \
	graphics/items/icon_palettes/ultra_ball.pal.gbapal.lz \
	graphics/items/icon_palettes/up_grade.pal.gbapal.lz \
	graphics/items/icon_palettes/vs_seeker.pal.gbapal.lz \
	graphics/items/icon_palettes/wailmer_pail.pal.gbapal.lz \
	graphics/items/icon_palettes/water_stone.pal.gbapal.lz \
	graphics/items/icon_palettes/water_tm_hm.pal.gbapal.lz \
	graphics/items/icon_palettes/watmel_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/wave_mail.pal.gbapal.lz \
	graphics/items/icon_palettes/wepear_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/white_flute.pal.gbapal.lz \
	graphics/items/icon_palettes/white_herb.pal.gbapal.lz \
	graphics/items/icon_palettes/wiki_berry.pal.gbapal.lz \
	graphics/items/icon_palettes/wood_mail.pal.gbapal.lz \
	graphics/items/icon_palettes/x_accuracy.pal.gbapal.lz \
	graphics/items/icon_palettes/x_attack.pal.gbapal.lz \
	graphics/items/icon_palettes/x_defend.pal.gbapal.lz \
	graphics/items/icon_palettes/x_special.pal.gbapal.lz \
	graphics/items/icon_palettes/x_speed.pal.gbapal.lz \
	graphics/items/icon_palettes/yellow_flute.pal.gbapal.lz \
	graphics/items/icon_palettes/yellow_scarf.pal.gbapal.lz \
	graphics/items/icon_palettes/yellow_shard.pal.gbapal.lz \
	graphics/items/icon_palettes/zinc.pal.gbapal.lz \
	graphics/items/icons/acro_bike.png.4bpp.lz \
	graphics/items/icons/aguav_berry.png.4bpp.lz \
	graphics/items/icons/amulet_coin.png.4bpp.lz \
	graphics/items/icons/antidote.png.4bpp.lz \
	graphics/items/icons/apicot_berry.png.4bpp.lz \
	graphics/items/icons/aspear_berry.png.4bpp.lz \
	graphics/items/icons/aurora_ticket.png.4bpp.lz \
	graphics/items/icons/basement_key.png.4bpp.lz \
	graphics/items/icons/battle_stat_item.png.4bpp.lz \
	graphics/items/icons/bead_mail.png.4bpp.lz \
	graphics/items/icons/belue_berry.png.4bpp.lz \
	graphics/items/icons/berry_juice.png.4bpp.lz \
	graphics/items/icons/berry_pouch.png.4bpp.lz \
	graphics/items/icons/bicycle.png.4bpp.lz \
	graphics/items/icons/big_mushroom.png.4bpp.lz \
	graphics/items/icons/big_pearl.png.4bpp.lz \
	graphics/items/icons/bike_voucher.png.4bpp.lz \
	graphics/items/icons/black_belt.png.4bpp.lz \
	graphics/items/icons/black_glasses.png.4bpp.lz \
	graphics/items/icons/bluk_berry.png.4bpp.lz \
	graphics/items/icons/bright_powder.png.4bpp.lz \
	graphics/items/icons/card_key.png.4bpp.lz \
	graphics/items/icons/charcoal.png.4bpp.lz \
	graphics/items/icons/cheri_berry.png.4bpp.lz \
	graphics/items/icons/chesto_berry.png.4bpp.lz \
	graphics/items/icons/choice_band.png.4bpp.lz \
	graphics/items/icons/claw_fossil.png.4bpp.lz \
	graphics/items/icons/cleanse_tag.png.4bpp.lz \
	graphics/items/icons/coin_case.png.4bpp.lz \
	graphics/items/icons/contest_pass.png.4bpp.lz \
	graphics/items/icons/cornn_berry.png.4bpp.lz \
	graphics/items/icons/deep_sea_scale.png.4bpp.lz \
	graphics/items/icons/deep_sea_tooth.png.4bpp.lz \
	graphics/items/icons/devon_goods.png.4bpp.lz \
	graphics/items/icons/devon_scope.png.4bpp.lz \
	graphics/items/icons/dive_ball.png.4bpp.lz \
	graphics/items/icons/dome_fossil.png.4bpp.lz \
	graphics/items/icons/dragon_fang.png.4bpp.lz \
	graphics/items/icons/dragon_scale.png.4bpp.lz \
	graphics/items/icons/dream_mail.png.4bpp.lz \
	graphics/items/icons/durin_berry.png.4bpp.lz \
	graphics/items/icons/energy_root.png.4bpp.lz \
	graphics/items/icons/enigma_berry.png.4bpp.lz \
	graphics/items/icons/eon_ticket.png.4bpp.lz \
	graphics/items/icons/escape_rope.png.4bpp.lz \
	graphics/items/icons/ether.png.4bpp.lz \
	graphics/items/icons/everstone.png.4bpp.lz \
	graphics/items/icons/exp_share.png.4bpp.lz \
	graphics/items/icons/fab_mail.png.4bpp.lz \
	graphics/items/icons/fame_checker.png.4bpp.lz \
	graphics/items/icons/figy_berry.png.4bpp.lz \
	graphics/items/icons/fire_stone.png.4bpp.lz \
	graphics/items/icons/fluffy_tail.png.4bpp.lz \
	graphics/items/icons/flute.png.4bpp.lz \
	graphics/items/icons/focus_band.png.4bpp.lz \
	graphics/items/icons/fresh_water.png.4bpp.lz \
	graphics/items/icons/full_heal.png.4bpp.lz \
	graphics/items/icons/ganlon_berry.png.4bpp.lz \
	graphics/items/icons/gem.png.4bpp.lz \
	graphics/items/icons/glitter_mail.png.4bpp.lz \
	graphics/items/icons/go_goggles.png.4bpp.lz \
	graphics/items/icons/gold_teeth.png.4bpp.lz \
	graphics/items/icons/good_rod.png.4bpp.lz \
	graphics/items/icons/great_ball.png.4bpp.lz \
	graphics/items/icons/grepa_berry.png.4bpp.lz \
	graphics/items/icons/harbor_mail.png.4bpp.lz \
	graphics/items/icons/hard_stone.png.4bpp.lz \
	graphics/items/icons/heart_scale.png.4bpp.lz \
	graphics/items/icons/helix_fossil.png.4bpp.lz \
	graphics/items/icons/hm.png.4bpp.lz \
	graphics/items/icons/hondew_berry.png.4bpp.lz \
	graphics/items/icons/hp_up.png.4bpp.lz \
	graphics/items/icons/iapapa_berry.png.4bpp.lz \
	graphics/items/icons/in_battle_herb.png.4bpp.lz \
	graphics/items/icons/itemfinder.png.4bpp.lz \
	graphics/items/icons/kelpsy_berry.png.4bpp.lz \
	graphics/items/icons/kings_rock.png.4bpp.lz \
	graphics/items/icons/lansat_berry.png.4bpp.lz \
	graphics/items/icons/large_potion.png.4bpp.lz \
	graphics/items/icons/lava_cookie.png.4bpp.lz \
	graphics/items/icons/lax_incense.png.4bpp.lz \
	graphics/items/icons/leaf_stone.png.4bpp.lz \
	graphics/items/icons/leftovers.png.4bpp.lz \
	graphics/items/icons/lemonade.png.4bpp.lz \
	graphics/items/icons/leppa_berry.png.4bpp.lz \
	graphics/items/icons/letter.png.4bpp.lz \
	graphics/items/icons/liechi_berry.png.4bpp.lz \
	graphics/items/icons/lift_key.png.4bpp.lz \
	graphics/items/icons/light_ball.png.4bpp.lz \
	graphics/items/icons/lucky_egg.png.4bpp.lz \
	graphics/items/icons/lucky_punch.png.4bpp.lz \
	graphics/items/icons/lum_berry.png.4bpp.lz \
	graphics/items/icons/luxury_ball.png.4bpp.lz \
	graphics/items/icons/mach_bike.png.4bpp.lz \
	graphics/items/icons/macho_brace.png.4bpp.lz \
	graphics/items/icons/magma_emblem.png.4bpp.lz \
	graphics/items/icons/magnet.png.4bpp.lz \
	graphics/items/icons/mago_berry.png.4bpp.lz \
	graphics/items/icons/magost_berry.png.4bpp.lz \
	graphics/items/icons/master_ball.png.4bpp.lz \
	graphics/items/icons/max_revive.png.4bpp.lz \
	graphics/items/icons/mech_mail.png.4bpp.lz \
	graphics/items/icons/metal_coat.png.4bpp.lz \
	graphics/items/icons/metal_powder.png.4bpp.lz \
	graphics/items/icons/meteorite.png.4bpp.lz \
	graphics/items/icons/miracle_seed.png.4bpp.lz \
	graphics/items/icons/moomoo_milk.png.4bpp.lz \
	graphics/items/icons/moon_stone.png.4bpp.lz \
	graphics/items/icons/mystic_ticket.png.4bpp.lz \
	graphics/items/icons/mystic_water.png.4bpp.lz \
	graphics/items/icons/nanab_berry.png.4bpp.lz \
	graphics/items/icons/nest_ball.png.4bpp.lz \
	graphics/items/icons/net_ball.png.4bpp.lz \
	graphics/items/icons/never_melt_ice.png.4bpp.lz \
	graphics/items/icons/nomel_berry.png.4bpp.lz \
	graphics/items/icons/nugget.png.4bpp.lz \
	graphics/items/icons/oaks_parcel.png.4bpp.lz \
	graphics/items/icons/old_amber.png.4bpp.lz \
	graphics/items/icons/old_rod.png.4bpp.lz \
	graphics/items/icons/old_sea_map.png.4bpp.lz \
	graphics/items/icons/oran_berry.png.4bpp.lz \
	graphics/items/icons/orange_mail.png.4bpp.lz \
	graphics/items/icons/orb.png.4bpp.lz \
	graphics/items/icons/pamtre_berry.png.4bpp.lz \
	graphics/items/icons/pearl.png.4bpp.lz \
	graphics/items/icons/pecha_berry.png.4bpp.lz \
	graphics/items/icons/persim_berry.png.4bpp.lz \
	graphics/items/icons/petaya_berry.png.4bpp.lz \
	graphics/items/icons/pinap_berry.png.4bpp.lz \
	graphics/items/icons/poison_barb.png.4bpp.lz \
	graphics/items/icons/poke_ball.png.4bpp.lz \
	graphics/items/icons/poke_doll.png.4bpp.lz \
	graphics/items/icons/poke_flute.png.4bpp.lz \
	graphics/items/icons/pokeblock_case.png.4bpp.lz \
	graphics/items/icons/pomeg_berry.png.4bpp.lz \
	graphics/items/icons/potion.png.4bpp.lz \
	graphics/items/icons/powder.png.4bpp.lz \
	graphics/items/icons/powder_jar.png.4bpp.lz \
	graphics/items/icons/pp_max.png.4bpp.lz \
	graphics/items/icons/pp_up.png.4bpp.lz \
	graphics/items/icons/premier_ball.png.4bpp.lz \
	graphics/items/icons/qualot_berry.png.4bpp.lz \
	graphics/items/icons/question_mark.png.4bpp.lz \
	graphics/items/icons/quick_claw.png.4bpp.lz \
	graphics/items/icons/rabuta_berry.png.4bpp.lz \
	graphics/items/icons/rainbow_pass.png.4bpp.lz \
	graphics/items/icons/rare_candy.png.4bpp.lz \
	graphics/items/icons/rawst_berry.png.4bpp.lz \
	graphics/items/icons/razz_berry.png.4bpp.lz \
	graphics/items/icons/repeat_ball.png.4bpp.lz \
	graphics/items/icons/repel.png.4bpp.lz \
	graphics/items/icons/retro_mail.png.4bpp.lz \
	graphics/items/icons/return_to_field_arrow.png.4bpp.lz \
	graphics/items/icons/revival_herb.png.4bpp.lz \
	graphics/items/icons/revive.png.4bpp.lz \
	graphics/items/icons/room1_key.png.4bpp.lz \
	graphics/items/icons/room2_key.png.4bpp.lz \
	graphics/items/icons/room4_key.png.4bpp.lz \
	graphics/items/icons/room6_key.png.4bpp.lz \
	graphics/items/icons/root_fossil.png.4bpp.lz \
	graphics/items/icons/sacred_ash.png.4bpp.lz \
	graphics/items/icons/safari_ball.png.4bpp.lz \
	graphics/items/icons/salac_berry.png.4bpp.lz \
	graphics/items/icons/scanner.png.4bpp.lz \
	graphics/items/icons/scarf.png.4bpp.lz \
	graphics/items/icons/scope_lens.png.4bpp.lz \
	graphics/items/icons/sea_incense.png.4bpp.lz \
	graphics/items/icons/secret_key.png.4bpp.lz \
	graphics/items/icons/shadow_mail.png.4bpp.lz \
	graphics/items/icons/shard.png.4bpp.lz \
	graphics/items/icons/sharp_beak.png.4bpp.lz \
	graphics/items/icons/shell_bell.png.4bpp.lz \
	graphics/items/icons/shoal_shell.png.4bpp.lz \
	graphics/items/icons/silk_scarf.png.4bpp.lz \
	graphics/items/icons/silph_scope.png.4bpp.lz \
	graphics/items/icons/silver_powder.png.4bpp.lz \
	graphics/items/icons/sitrus_berry.png.4bpp.lz \
	graphics/items/icons/smoke_ball.png.4bpp.lz \
	graphics/items/icons/soda_pop.png.4bpp.lz \
	graphics/items/icons/soft_sand.png.4bpp.lz \
	graphics/items/icons/soot_sack.png.4bpp.lz \
	graphics/items/icons/soothe_bell.png.4bpp.lz \
	graphics/items/icons/soul_dew.png.4bpp.lz \
	graphics/items/icons/spell_tag.png.4bpp.lz \
	graphics/items/icons/spelon_berry.png.4bpp.lz \
	graphics/items/icons/ss_ticket.png.4bpp.lz \
	graphics/items/icons/star_piece.png.4bpp.lz \
	graphics/items/icons/stardust.png.4bpp.lz \
	graphics/items/icons/starf_berry.png.4bpp.lz \
	graphics/items/icons/status_heal.png.4bpp.lz \
	graphics/items/icons/stick.png.4bpp.lz \
	graphics/items/icons/storage_key.png.4bpp.lz \
	graphics/items/icons/sun_stone.png.4bpp.lz \
	graphics/items/icons/super_rod.png.4bpp.lz \
	graphics/items/icons/tamato_berry.png.4bpp.lz \
	graphics/items/icons/tea.png.4bpp.lz \
	graphics/items/icons/teachy_tv.png.4bpp.lz \
	graphics/items/icons/thick_club.png.4bpp.lz \
	graphics/items/icons/thunder_stone.png.4bpp.lz \
	graphics/items/icons/timer_ball.png.4bpp.lz \
	graphics/items/icons/tiny_mushroom.png.4bpp.lz \
	graphics/items/icons/tm.png.4bpp.lz \
	graphics/items/icons/tm_case.png.4bpp.lz \
	graphics/items/icons/town_map.png.4bpp.lz \
	graphics/items/icons/tri_pass.png.4bpp.lz \
	graphics/items/icons/tropic_mail.png.4bpp.lz \
	graphics/items/icons/twisted_spoon.png.4bpp.lz \
	graphics/items/icons/ultra_ball.png.4bpp.lz \
	graphics/items/icons/up_grade.png.4bpp.lz \
	graphics/items/icons/vitamin.png.4bpp.lz \
	graphics/items/icons/vs_seeker.png.4bpp.lz \
	graphics/items/icons/wailmer_pail.png.4bpp.lz \
	graphics/items/icons/water_stone.png.4bpp.lz \
	graphics/items/icons/watmel_berry.png.4bpp.lz \
	graphics/items/icons/wave_mail.png.4bpp.lz \
	graphics/items/icons/wepear_berry.png.4bpp.lz \
	graphics/items/icons/wiki_berry.png.4bpp.lz \
	graphics/items/icons/wood_mail.png.4bpp.lz

JP_ITEM_ICON_INTERMEDIATES := $(patsubst %.lz,%,$(JP_ITEM_ICON_ASSETS))

$(filter %.png.4bpp,$(JP_ITEM_ICON_INTERMEDIATES)): %.png.4bpp: %.png Makefile | tools
	$(GFX) $< $@

$(filter %.pal.gbapal,$(JP_ITEM_ICON_INTERMEDIATES)): %.pal.gbapal: %.pal Makefile | tools
	$(GFX) $< $@

$(JP_ITEM_ICON_ASSETS): %.lz: % Makefile | tools
	$(GFX) $< $@

$(C_BUILDDIR)/graphics.o: src/data/graphics/items.h $(JP_ITEM_ICON_ASSETS)

JP_ROULETTE_ASSETS := graphics/roulette/azurill.png.gbapal \
	graphics/roulette/ball.png.4bpp.lz \
	graphics/roulette/ball.png.gbapal \
	graphics/roulette/ball_counter.png.4bpp.lz \
	graphics/roulette/ball_counter.png.gbapal \
	graphics/roulette/center.png.4bpp.lz \
	graphics/roulette/credit.png.4bpp.lz \
	graphics/roulette/credit.png.gbapal \
	graphics/roulette/cursor.png.4bpp.lz \
	graphics/roulette/cursor.png.gbapal \
	graphics/roulette/grid.bin.lz \
	graphics/roulette/grid_icons.png.4bpp.lz \
	graphics/roulette/grid_icons.png.gbapal \
	graphics/roulette/headers.png.4bpp.lz \
	graphics/roulette/makuhita.png.gbapal \
	graphics/roulette/multiplier.png.4bpp.lz \
	graphics/roulette/numbers.png.4bpp.lz \
	graphics/roulette/roulette_tilt.4bpp.lz \
	graphics/roulette/shadow.png.4bpp.lz \
	graphics/roulette/shadow.png.gbapal \
	graphics/roulette/shroomish.png.gbapal \
	graphics/roulette/skitty.png.gbapal \
	graphics/roulette/tailow.png.gbapal \
	graphics/roulette/unused_1.pal.gbapal \
	graphics/roulette/unused_2.pal.gbapal \
	graphics/roulette/unused_3.pal.gbapal \
	graphics/roulette/unused_4.pal.gbapal \
	graphics/roulette/wheel.bin.lz \
	graphics/roulette/wheel.png.8bpp.lz \
	graphics/roulette/wheel.png.gbapal \
	graphics/roulette/wheel_icons.4bpp.lz \
	graphics/roulette/window.png.4bpp.lz \
	graphics/roulette/wynaut.png.gbapal

JP_ROULETTE_INTERMEDIATES := graphics/roulette/azurill.png.4bpp \
	graphics/roulette/ball.png.4bpp \
	graphics/roulette/ball_counter.png.4bpp \
	graphics/roulette/center.png.4bpp \
	graphics/roulette/credit.png.4bpp \
	graphics/roulette/cursor.png.4bpp \
	graphics/roulette/grid_icons.png.4bpp \
	graphics/roulette/headers.png.4bpp \
	graphics/roulette/makuhita.png.4bpp \
	graphics/roulette/multiplier.png.4bpp \
	graphics/roulette/numbers.png.4bpp \
	graphics/roulette/roulette_tilt.4bpp \
	graphics/roulette/shadow.png.4bpp \
	graphics/roulette/shroomish.png.4bpp \
	graphics/roulette/skitty.png.4bpp \
	graphics/roulette/tailow.png.4bpp \
	graphics/roulette/wheel.png.8bpp \
	graphics/roulette/wheel_icons.4bpp \
	graphics/roulette/window.png.4bpp \
	graphics/roulette/wynaut.png.4bpp

graphics/roulette/azurill.png.4bpp graphics/roulette/ball.png.4bpp graphics/roulette/ball_counter.png.4bpp graphics/roulette/center.png.4bpp graphics/roulette/credit.png.4bpp graphics/roulette/cursor.png.4bpp graphics/roulette/grid_icons.png.4bpp graphics/roulette/headers.png.4bpp graphics/roulette/makuhita.png.4bpp graphics/roulette/multiplier.png.4bpp graphics/roulette/numbers.png.4bpp graphics/roulette/shadow.png.4bpp graphics/roulette/shroomish.png.4bpp graphics/roulette/skitty.png.4bpp graphics/roulette/tailow.png.4bpp graphics/roulette/window.png.4bpp graphics/roulette/wynaut.png.4bpp: %.png.4bpp: %.png Makefile | tools
	$(GFX) $< $@

graphics/roulette/wheel.png.8bpp: %.png.8bpp: %.png Makefile | tools
	$(GFX) $< $@

graphics/roulette/azurill.png.gbapal graphics/roulette/ball.png.gbapal graphics/roulette/ball_counter.png.gbapal graphics/roulette/credit.png.gbapal graphics/roulette/cursor.png.gbapal graphics/roulette/grid_icons.png.gbapal graphics/roulette/makuhita.png.gbapal graphics/roulette/shadow.png.gbapal graphics/roulette/shroomish.png.gbapal graphics/roulette/skitty.png.gbapal graphics/roulette/tailow.png.gbapal graphics/roulette/wheel.png.gbapal graphics/roulette/wynaut.png.gbapal: %.png.gbapal: %.png Makefile | tools
	$(GFX) $< $@

graphics/roulette/unused_1.pal.gbapal graphics/roulette/unused_2.pal.gbapal graphics/roulette/unused_3.pal.gbapal graphics/roulette/unused_4.pal.gbapal: %.pal.gbapal: %.pal Makefile | tools
	$(GFX) $< $@

graphics/roulette/roulette_tilt.4bpp: graphics/roulette/shroomish.png.4bpp graphics/roulette/tailow.png.4bpp Makefile
	cat $(filter %.4bpp,$^) >$@

graphics/roulette/wheel_icons.4bpp: graphics/roulette/wynaut.png.4bpp graphics/roulette/azurill.png.4bpp graphics/roulette/skitty.png.4bpp graphics/roulette/makuhita.png.4bpp Makefile
	cat $(filter %.4bpp,$^) >$@

$(filter %.lz,$(JP_ROULETTE_ASSETS)): %.lz: % Makefile | tools
	$(GFX) $< $@

$(C_BUILDDIR)/graphics.o: $(JP_ROULETTE_ASSETS)


$(C_BUILDDIR)/roulette.o: $(JP_ROULETTE_ASSETS) include/global.h include/malloc.h include/bg.h include/coins.h include/decompress.h include/event_data.h include/field_screen_effect.h include/gpu_regs.h include/graphics.h include/m4a.h include/main.h include/menu.h include/menu_helpers.h include/overworld.h include/palette.h include/palette_util.h include/random.h include/roulette.h include/rtc.h include/scanline_effect.h include/script.h include/sound.h include/sprite.h include/string_util.h include/strings.h include/task.h include/trig.h include/tv.h include/window.h include/constants/coins.h include/constants/rgb.h include/constants/roulette.h include/constants/songs.h

JP_MAIL_ASSETS := graphics/mail/bead/map.bin.lz \
	graphics/mail/bead/palette.pal.gbapal \
	graphics/mail/bead/tiles.png.4bpp.lz \
	graphics/mail/dream/map.bin.lz \
	graphics/mail/dream/palette.pal.gbapal \
	graphics/mail/dream/tiles.png.4bpp.lz \
	graphics/mail/fab/map.bin.lz \
	graphics/mail/fab/palette.pal.gbapal \
	graphics/mail/fab/tiles.png.4bpp.lz \
	graphics/mail/glitter/map.bin.lz \
	graphics/mail/glitter/palette.pal.gbapal \
	graphics/mail/glitter/tiles.png.4bpp.lz \
	graphics/mail/harbor/map.bin.lz \
	graphics/mail/harbor/palette.pal.gbapal \
	graphics/mail/harbor/tiles.png.4bpp.lz \
	graphics/mail/mech/map.bin.lz \
	graphics/mail/mech/palette.pal.gbapal \
	graphics/mail/mech/tiles.png.4bpp.lz \
	graphics/mail/orange/map.bin.lz \
	graphics/mail/orange/palette.pal.gbapal \
	graphics/mail/orange/tiles.png.4bpp.lz \
	graphics/mail/retro/map.bin.lz \
	graphics/mail/retro/palette.pal.gbapal \
	graphics/mail/retro/tiles.png.4bpp.lz \
	graphics/mail/shadow/map.bin.lz \
	graphics/mail/shadow/palette.pal.gbapal \
	graphics/mail/shadow/tiles.png.4bpp.lz \
	graphics/mail/tropic/map.bin.lz \
	graphics/mail/tropic/palette.pal.gbapal \
	graphics/mail/tropic/tiles.png.4bpp.lz \
	graphics/mail/wave/map.bin.lz \
	graphics/mail/wave/palette.pal.gbapal \
	graphics/mail/wave/tiles.png.4bpp.lz \
	graphics/mail/wood/map.bin.lz \
	graphics/mail/wood/palette.pal.gbapal \
	graphics/mail/wood/tiles.png.4bpp.lz

JP_MAIL_INTERMEDIATES := graphics/mail/bead/tiles.png.4bpp \
	graphics/mail/dream/tiles.png.4bpp \
	graphics/mail/fab/tiles.png.4bpp \
	graphics/mail/glitter/tiles.png.4bpp \
	graphics/mail/harbor/tiles.png.4bpp \
	graphics/mail/mech/tiles.png.4bpp \
	graphics/mail/orange/tiles.png.4bpp \
	graphics/mail/retro/tiles.png.4bpp \
	graphics/mail/shadow/tiles.png.4bpp \
	graphics/mail/tropic/tiles.png.4bpp \
	graphics/mail/wave/tiles.png.4bpp \
	graphics/mail/wood/tiles.png.4bpp

graphics/mail/bead/tiles.png.4bpp graphics/mail/dream/tiles.png.4bpp graphics/mail/fab/tiles.png.4bpp graphics/mail/glitter/tiles.png.4bpp graphics/mail/harbor/tiles.png.4bpp graphics/mail/mech/tiles.png.4bpp graphics/mail/orange/tiles.png.4bpp graphics/mail/retro/tiles.png.4bpp graphics/mail/shadow/tiles.png.4bpp graphics/mail/tropic/tiles.png.4bpp graphics/mail/wave/tiles.png.4bpp graphics/mail/wood/tiles.png.4bpp: %.png.4bpp: %.png Makefile | tools
	$(GFX) $< $@

graphics/mail/bead/palette.pal.gbapal graphics/mail/dream/palette.pal.gbapal graphics/mail/fab/palette.pal.gbapal graphics/mail/glitter/palette.pal.gbapal graphics/mail/harbor/palette.pal.gbapal graphics/mail/mech/palette.pal.gbapal graphics/mail/orange/palette.pal.gbapal graphics/mail/retro/palette.pal.gbapal graphics/mail/shadow/palette.pal.gbapal graphics/mail/tropic/palette.pal.gbapal graphics/mail/wave/palette.pal.gbapal graphics/mail/wood/palette.pal.gbapal: %.pal.gbapal: %.pal Makefile | tools
	$(GFX) $< $@

$(filter %.lz,$(JP_MAIL_ASSETS)): %.lz: % Makefile | tools
	$(GFX) $< $@

$(C_BUILDDIR)/graphics.o: src/data/graphics/mail.h $(JP_MAIL_ASSETS)









JP_TILESET_GFX_ROOT := $(OBJ_DIR)/incgfx/


# Match the US two-bank textbox palette source chain. Only the aggregate
# keeps its canonical source pathname; encoded banks live in the build cache.



# Animated Pokemon front pictures use the same image inputs as pokeemerald.
JP_ANIM_MON_FRONT_PIC_PNGS := $(wildcard graphics/pokemon/*/anim_front.png graphics/pokemon/*/*/anim_front.png)
JP_ANIM_MON_FRONT_PIC_ASSETS := $(addsuffix .4bpp.lz,$(filter-out graphics/pokemon/castform/%,$(JP_ANIM_MON_FRONT_PIC_PNGS))) \
	graphics/pokemon/castform/anim_front.4bpp.lz
JP_ANIM_MON_FRONT_PIC_INTERMEDIATES := $(patsubst %.lz,%,$(JP_ANIM_MON_FRONT_PIC_ASSETS)) \
	$(patsubst %.png,%.4bpp,$(filter graphics/pokemon/castform/%,$(JP_ANIM_MON_FRONT_PIC_PNGS)))

graphics/pokemon/%.png.4bpp: graphics/pokemon/%.png | tools
	$(GFX) $< $@

$(C_BUILDDIR)/anim_mon_front_pics.o: $(JP_ANIM_MON_FRONT_PIC_ASSETS)

# Trainer pictures and palettes are generated from their editable inputs.
JP_TRAINER_GRAPHICS_ASSETS := \
	graphics/trainers/back_pics/brendan.png.4bpp \
	graphics/trainers/back_pics/brendan_rs.png.4bpp \
	graphics/trainers/back_pics/leaf.png.4bpp \
	graphics/trainers/back_pics/leaf.png.gbapal.lz \
	graphics/trainers/back_pics/may.png.4bpp \
	graphics/trainers/back_pics/may_rs.png.4bpp \
	graphics/trainers/back_pics/red.png.4bpp \
	graphics/trainers/back_pics/red.png.gbapal.lz \
	graphics/trainers/back_pics/steven.png.4bpp \
	graphics/trainers/back_pics/wally.png.4bpp \
	graphics/trainers/front_pics/aqua_admin_f.png.4bpp.lz \
	graphics/trainers/front_pics/aqua_admin_f.png.gbapal.lz \
	graphics/trainers/front_pics/aqua_admin_m.png.4bpp.lz \
	graphics/trainers/front_pics/aqua_admin_m.png.gbapal.lz \
	graphics/trainers/front_pics/aqua_grunt_f.png.4bpp.lz \
	graphics/trainers/front_pics/aqua_grunt_f.png.gbapal.lz \
	graphics/trainers/front_pics/aqua_grunt_m.png.4bpp.lz \
	graphics/trainers/front_pics/aqua_grunt_m.png.gbapal.lz \
	graphics/trainers/front_pics/aqua_leader_archie.png.4bpp.lz \
	graphics/trainers/front_pics/aqua_leader_archie.png.gbapal.lz \
	graphics/trainers/front_pics/arena_tycoon_greta.png.4bpp.lz \
	graphics/trainers/front_pics/arena_tycoon_greta.png.gbapal.lz \
	graphics/trainers/front_pics/aroma_lady.png.4bpp.lz \
	graphics/trainers/front_pics/aroma_lady.png.gbapal.lz \
	graphics/trainers/front_pics/battle_girl.png.4bpp.lz \
	graphics/trainers/front_pics/battle_girl.png.gbapal.lz \
	graphics/trainers/front_pics/beauty.png.4bpp.lz \
	graphics/trainers/front_pics/beauty.png.gbapal.lz \
	graphics/trainers/front_pics/bird_keeper.png.4bpp.lz \
	graphics/trainers/front_pics/bird_keeper.png.gbapal.lz \
	graphics/trainers/front_pics/black_belt.png.4bpp.lz \
	graphics/trainers/front_pics/black_belt.png.gbapal.lz \
	graphics/trainers/front_pics/brendan.png.4bpp.lz \
	graphics/trainers/front_pics/brendan_rs.png.4bpp.lz \
	graphics/trainers/front_pics/bug_catcher.png.4bpp.lz \
	graphics/trainers/front_pics/bug_catcher.png.gbapal.lz \
	graphics/trainers/front_pics/bug_maniac.png.4bpp.lz \
	graphics/trainers/front_pics/bug_maniac.png.gbapal.lz \
	graphics/trainers/front_pics/camper.png.4bpp.lz \
	graphics/trainers/front_pics/camper.png.gbapal.lz \
	graphics/trainers/front_pics/champion_wallace.png.4bpp.lz \
	graphics/trainers/front_pics/champion_wallace.png.gbapal.lz \
	graphics/trainers/front_pics/collector.png.4bpp.lz \
	graphics/trainers/front_pics/collector.png.gbapal.lz \
	graphics/trainers/front_pics/cooltrainer_f.png.4bpp.lz \
	graphics/trainers/front_pics/cooltrainer_f.png.gbapal.lz \
	graphics/trainers/front_pics/cooltrainer_m.png.4bpp.lz \
	graphics/trainers/front_pics/cooltrainer_m.png.gbapal.lz \
	graphics/trainers/front_pics/cycling_triathlete_f.png.4bpp.lz \
	graphics/trainers/front_pics/cycling_triathlete_f.png.gbapal.lz \
	graphics/trainers/front_pics/cycling_triathlete_m.png.4bpp.lz \
	graphics/trainers/front_pics/cycling_triathlete_m.png.gbapal.lz \
	graphics/trainers/front_pics/dome_ace_tucker.png.4bpp.lz \
	graphics/trainers/front_pics/dome_ace_tucker.png.gbapal.lz \
	graphics/trainers/front_pics/dragon_tamer.png.4bpp.lz \
	graphics/trainers/front_pics/dragon_tamer.png.gbapal.lz \
	graphics/trainers/front_pics/elite_four_drake.png.4bpp.lz \
	graphics/trainers/front_pics/elite_four_drake.png.gbapal.lz \
	graphics/trainers/front_pics/elite_four_glacia.png.4bpp.lz \
	graphics/trainers/front_pics/elite_four_glacia.png.gbapal.lz \
	graphics/trainers/front_pics/elite_four_phoebe.png.4bpp.lz \
	graphics/trainers/front_pics/elite_four_phoebe.png.gbapal.lz \
	graphics/trainers/front_pics/elite_four_sidney.png.4bpp.lz \
	graphics/trainers/front_pics/elite_four_sidney.png.gbapal.lz \
	graphics/trainers/front_pics/expert_f.png.4bpp.lz \
	graphics/trainers/front_pics/expert_f.png.gbapal.lz \
	graphics/trainers/front_pics/expert_m.png.4bpp.lz \
	graphics/trainers/front_pics/expert_m.png.gbapal.lz \
	graphics/trainers/front_pics/factory_head_noland.png.4bpp.lz \
	graphics/trainers/front_pics/factory_head_noland.png.gbapal.lz \
	graphics/trainers/front_pics/fisherman.png.4bpp.lz \
	graphics/trainers/front_pics/fisherman.png.gbapal.lz \
	graphics/trainers/front_pics/gentleman.png.4bpp.lz \
	graphics/trainers/front_pics/gentleman.png.gbapal.lz \
	graphics/trainers/front_pics/guitarist.png.4bpp.lz \
	graphics/trainers/front_pics/guitarist.png.gbapal.lz \
	graphics/trainers/front_pics/hex_maniac.png.4bpp.lz \
	graphics/trainers/front_pics/hex_maniac.png.gbapal.lz \
	graphics/trainers/front_pics/hiker.png.4bpp.lz \
	graphics/trainers/front_pics/hiker.png.gbapal.lz \
	graphics/trainers/front_pics/interviewer.png.4bpp.lz \
	graphics/trainers/front_pics/interviewer.png.gbapal.lz \
	graphics/trainers/front_pics/kindler.png.4bpp.lz \
	graphics/trainers/front_pics/kindler.png.gbapal.lz \
	graphics/trainers/front_pics/lady.png.4bpp.lz \
	graphics/trainers/front_pics/lady.png.gbapal.lz \
	graphics/trainers/front_pics/lass.png.4bpp.lz \
	graphics/trainers/front_pics/lass.png.gbapal.lz \
	graphics/trainers/front_pics/leader_brawly.png.4bpp.lz \
	graphics/trainers/front_pics/leader_brawly.png.gbapal.lz \
	graphics/trainers/front_pics/leader_flannery.png.4bpp.lz \
	graphics/trainers/front_pics/leader_flannery.png.gbapal.lz \
	graphics/trainers/front_pics/leader_juan.png.4bpp.lz \
	graphics/trainers/front_pics/leader_juan.png.gbapal.lz \
	graphics/trainers/front_pics/leader_norman.png.4bpp.lz \
	graphics/trainers/front_pics/leader_norman.png.gbapal.lz \
	graphics/trainers/front_pics/leader_roxanne.png.4bpp.lz \
	graphics/trainers/front_pics/leader_roxanne.png.gbapal.lz \
	graphics/trainers/front_pics/leader_tate_and_liza.png.4bpp.lz \
	graphics/trainers/front_pics/leader_tate_and_liza.png.gbapal.lz \
	graphics/trainers/front_pics/leader_wattson.png.4bpp.lz \
	graphics/trainers/front_pics/leader_wattson.png.gbapal.lz \
	graphics/trainers/front_pics/leader_winona.png.4bpp.lz \
	graphics/trainers/front_pics/leader_winona.png.gbapal.lz \
	graphics/trainers/front_pics/leaf.png.4bpp.lz \
	graphics/trainers/front_pics/leaf.png.gbapal.lz \
	graphics/trainers/front_pics/magma_admin.png.4bpp.lz \
	graphics/trainers/front_pics/magma_admin.png.gbapal.lz \
	graphics/trainers/front_pics/magma_grunt_f.png.4bpp.lz \
	graphics/trainers/front_pics/magma_grunt_f.png.gbapal.lz \
	graphics/trainers/front_pics/magma_grunt_m.png.4bpp.lz \
	graphics/trainers/front_pics/magma_grunt_m.png.gbapal.lz \
	graphics/trainers/front_pics/magma_leader_maxie.png.4bpp.lz \
	graphics/trainers/front_pics/magma_leader_maxie.png.gbapal.lz \
	graphics/trainers/front_pics/may.png.4bpp.lz \
	graphics/trainers/front_pics/may_rs.png.4bpp.lz \
	graphics/trainers/front_pics/ninja_boy.png.4bpp.lz \
	graphics/trainers/front_pics/ninja_boy.png.gbapal.lz \
	graphics/trainers/front_pics/old_couple.png.4bpp.lz \
	graphics/trainers/front_pics/old_couple.png.gbapal.lz \
	graphics/trainers/front_pics/palace_maven_spenser.png.4bpp.lz \
	graphics/trainers/front_pics/palace_maven_spenser.png.gbapal.lz \
	graphics/trainers/front_pics/parasol_lady.png.4bpp.lz \
	graphics/trainers/front_pics/parasol_lady.png.gbapal.lz \
	graphics/trainers/front_pics/picnicker.png.4bpp.lz \
	graphics/trainers/front_pics/picnicker.png.gbapal.lz \
	graphics/trainers/front_pics/pike_queen_lucy.png.4bpp.lz \
	graphics/trainers/front_pics/pike_queen_lucy.png.gbapal.lz \
	graphics/trainers/front_pics/pokefan_f.png.4bpp.lz \
	graphics/trainers/front_pics/pokefan_f.png.gbapal.lz \
	graphics/trainers/front_pics/pokefan_m.png.4bpp.lz \
	graphics/trainers/front_pics/pokefan_m.png.gbapal.lz \
	graphics/trainers/front_pics/pokemaniac.png.4bpp.lz \
	graphics/trainers/front_pics/pokemaniac.png.gbapal.lz \
	graphics/trainers/front_pics/pokemon_breeder_f.png.4bpp.lz \
	graphics/trainers/front_pics/pokemon_breeder_f.png.gbapal.lz \
	graphics/trainers/front_pics/pokemon_breeder_m.png.4bpp.lz \
	graphics/trainers/front_pics/pokemon_breeder_m.png.gbapal.lz \
	graphics/trainers/front_pics/pokemon_ranger_f.png.4bpp.lz \
	graphics/trainers/front_pics/pokemon_ranger_f.png.gbapal.lz \
	graphics/trainers/front_pics/pokemon_ranger_m.png.4bpp.lz \
	graphics/trainers/front_pics/pokemon_ranger_m.png.gbapal.lz \
	graphics/trainers/front_pics/psychic_f.png.4bpp.lz \
	graphics/trainers/front_pics/psychic_f.png.gbapal.lz \
	graphics/trainers/front_pics/psychic_m.png.4bpp.lz \
	graphics/trainers/front_pics/psychic_m.png.gbapal.lz \
	graphics/trainers/front_pics/pyramid_king_brandon.png.4bpp.lz \
	graphics/trainers/front_pics/pyramid_king_brandon.png.gbapal.lz \
	graphics/trainers/front_pics/red.png.4bpp.lz \
	graphics/trainers/front_pics/red.png.gbapal.lz \
	graphics/trainers/front_pics/rich_boy.png.4bpp.lz \
	graphics/trainers/front_pics/rich_boy.png.gbapal.lz \
	graphics/trainers/front_pics/ruin_maniac.png.4bpp.lz \
	graphics/trainers/front_pics/ruin_maniac.png.gbapal.lz \
	graphics/trainers/front_pics/running_triathlete_f.png.4bpp.lz \
	graphics/trainers/front_pics/running_triathlete_f.png.gbapal.lz \
	graphics/trainers/front_pics/running_triathlete_m.png.4bpp.lz \
	graphics/trainers/front_pics/running_triathlete_m.png.gbapal.lz \
	graphics/trainers/front_pics/sailor.png.4bpp.lz \
	graphics/trainers/front_pics/sailor.png.gbapal.lz \
	graphics/trainers/front_pics/salon_maiden_anabel.png.4bpp.lz \
	graphics/trainers/front_pics/salon_maiden_anabel.png.gbapal.lz \
	graphics/trainers/front_pics/school_kid_f.png.4bpp.lz \
	graphics/trainers/front_pics/school_kid_f.png.gbapal.lz \
	graphics/trainers/front_pics/school_kid_m.png.4bpp.lz \
	graphics/trainers/front_pics/school_kid_m.png.gbapal.lz \
	graphics/trainers/front_pics/sis_and_bro.png.4bpp.lz \
	graphics/trainers/front_pics/sis_and_bro.png.gbapal.lz \
	graphics/trainers/front_pics/sr_and_jr.png.4bpp.lz \
	graphics/trainers/front_pics/sr_and_jr.png.gbapal.lz \
	graphics/trainers/front_pics/steven.png.4bpp.lz \
	graphics/trainers/front_pics/steven.png.gbapal.lz \
	graphics/trainers/front_pics/swimmer_f.png.4bpp.lz \
	graphics/trainers/front_pics/swimmer_f.png.gbapal.lz \
	graphics/trainers/front_pics/swimmer_m.png.4bpp.lz \
	graphics/trainers/front_pics/swimmer_m.png.gbapal.lz \
	graphics/trainers/front_pics/swimming_triathlete_f.png.4bpp.lz \
	graphics/trainers/front_pics/swimming_triathlete_f.png.gbapal.lz \
	graphics/trainers/front_pics/swimming_triathlete_m.png.4bpp.lz \
	graphics/trainers/front_pics/swimming_triathlete_m.png.gbapal.lz \
	graphics/trainers/front_pics/tuber_f.png.4bpp.lz \
	graphics/trainers/front_pics/tuber_f.png.gbapal.lz \
	graphics/trainers/front_pics/tuber_m.png.4bpp.lz \
	graphics/trainers/front_pics/tuber_m.png.gbapal.lz \
	graphics/trainers/front_pics/twins.png.4bpp.lz \
	graphics/trainers/front_pics/twins.png.gbapal.lz \
	graphics/trainers/front_pics/wally.png.4bpp.lz \
	graphics/trainers/front_pics/young_couple.png.4bpp.lz \
	graphics/trainers/front_pics/young_couple.png.gbapal.lz \
	graphics/trainers/front_pics/youngster.png.4bpp.lz \
	graphics/trainers/front_pics/youngster.png.gbapal.lz \
	graphics/trainers/palettes/brendan.pal.gbapal.lz \
	graphics/trainers/palettes/brendan_rs.pal.gbapal.lz \
	graphics/trainers/palettes/may.pal.gbapal.lz \
	graphics/trainers/palettes/may_rs.pal.gbapal.lz \
	graphics/trainers/palettes/wally.pal.gbapal.lz
JP_TRAINER_GRAPHICS_INTERMEDIATES := $(patsubst %.lz,%,$(filter %.lz,$(JP_TRAINER_GRAPHICS_ASSETS)))

graphics/trainers/%.png.4bpp: graphics/trainers/%.png | tools
	$(GFX) $< $@

graphics/trainers/%.png.gbapal: graphics/trainers/%.png | tools
	$(GFX) $< $@

graphics/trainers/%.pal.gbapal: graphics/trainers/%.pal | tools
	$(GFX) $< $@

$(C_BUILDDIR)/graphics.o: src/data/graphics/trainers.h $(JP_TRAINER_GRAPHICS_ASSETS)

# Complete question-mark pictures and the adjacent unused character-map resources.
JP_QUESTION_MARK_AND_OLD_CHARMAP_ASSETS := \
	graphics/pokemon/question_mark/circled/back.png.4bpp.lz \
	graphics/pokemon/question_mark/circled/front.png.4bpp.lz \
	graphics/pokemon/question_mark/circled/normal.pal.gbapal.lz \
	graphics/pokemon/question_mark/circled/shiny.pal.gbapal.lz \
	graphics/pokemon/question_mark/double/back.png.4bpp.lz \
	graphics/pokemon/question_mark/double/front.png.4bpp.lz \
	graphics/pokemon/question_mark/double/normal.pal.gbapal.lz \
	graphics/pokemon/question_mark/double/shiny.pal.gbapal.lz \
	graphics/unused/old_charmap.bin.lz \
	graphics/unused/old_charmap.png.4bpp.lz \
	graphics/unused/old_charmap.png.gbapal.lz
JP_QUESTION_MARK_AND_OLD_CHARMAP_INTERMEDIATES := $(filter %.4bpp %.gbapal,$(patsubst %.lz,%,$(JP_QUESTION_MARK_AND_OLD_CHARMAP_ASSETS)))

graphics/pokemon/question_mark/%.pal.gbapal: graphics/pokemon/question_mark/%.pal | tools
	$(GFX) $< $@

graphics/unused/old_charmap.png.4bpp: graphics/unused/old_charmap.png | tools
	$(GFX) $< $@

graphics/unused/old_charmap.png.gbapal: graphics/unused/old_charmap.png | tools
	$(GFX) $< $@

$(C_BUILDDIR)/graphics.o: src/data/graphics/pokemon.h $(JP_QUESTION_MARK_AND_OLD_CHARMAP_ASSETS)

# Still pictures, palettes and footprints use the same editable inputs as pokeemerald.
JP_POKEMON_STILL_PNGS := $(wildcard graphics/pokemon/*/front.png graphics/pokemon/*/back.png graphics/pokemon/*/*/front.png graphics/pokemon/*/*/back.png)
JP_POKEMON_PALETTE_INPUTS := $(wildcard graphics/pokemon/*/normal.pal graphics/pokemon/*/shiny.pal graphics/pokemon/*/*/normal.pal graphics/pokemon/*/*/shiny.pal)
JP_POKEMON_FOOTPRINT_PNGS := $(filter-out graphics/pokemon/question_mark/footprint.png,$(wildcard graphics/pokemon/*/footprint.png))
JP_POKEMON_STILL_ASSETS := $(addsuffix .4bpp.lz,$(filter-out graphics/pokemon/castform/% graphics/pokemon/question_mark/%,$(JP_POKEMON_STILL_PNGS))) \
	$(addsuffix .gbapal.lz,$(filter-out graphics/pokemon/castform/% graphics/pokemon/question_mark/%,$(JP_POKEMON_PALETTE_INPUTS))) \
	$(addsuffix .1bpp,$(JP_POKEMON_FOOTPRINT_PNGS)) \
	graphics/pokemon/castform/front.4bpp.lz graphics/pokemon/castform/back.4bpp.lz \
	graphics/pokemon/castform/normal.gbapal.lz graphics/pokemon/castform/shiny.gbapal.lz
JP_CASTFORM_STILL_COMPONENTS := $(foreach form,normal sunny rainy snowy,$(addprefix graphics/pokemon/castform/$(form)/,front.4bpp back.4bpp normal.gbapal shiny.gbapal))
JP_POKEMON_STILL_INTERMEDIATES := $(patsubst %.lz,%,$(filter %.lz,$(JP_POKEMON_STILL_ASSETS))) $(JP_CASTFORM_STILL_COMPONENTS)

graphics/pokemon/%.pal.gbapal: graphics/pokemon/%.pal | tools
	$(GFX) $< $@

graphics/pokemon/%.png.1bpp: graphics/pokemon/%.png | tools
	$(GFX) $< $@

$(C_BUILDDIR)/graphics.o: $(JP_POKEMON_STILL_ASSETS) graphics_file_rules.mk

# PokeNav option labels follow the US thirteen-image order.
$(JP_POKENAV_OPTIONS_TILES): $(JP_POKENAV_OPTIONS_DIR)/%.4bpp: graphics/pokenav/options/%.png Makefile | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_POKENAV_OPTIONS_DIR)/options.4bpp: $(JP_POKENAV_OPTIONS_TILES) Makefile
	@mkdir -p $(dir $@)
	@cat $(filter %.4bpp,$^) >$@

$(JP_POKENAV_OPTIONS_GFX): $(JP_POKENAV_OPTIONS_DIR)/options.4bpp Makefile | tools
	$(GFX) $< $@




$(C_BUILDDIR)/pokemon_storage_system.d: src/data/wallpapers.h graphics_file_rules.mk


$(JP_GRAPHICS_GFX_ROOT)graphics/title_screen/pokemon_logo.pal.gbapal: graphics/title_screen/pokemon_logo.pal Makefile | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/title_screen/rayquaza_and_clouds.pal.gbapal: graphics/title_screen/rayquaza_and_clouds.pal Makefile | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/dodrio_berry_picking/tree_border.png.gbapal: graphics/dodrio_berry_picking/tree_border.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/dodrio_berry_picking/bg.png.gbapal: graphics/dodrio_berry_picking/bg.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/dodrio_berry_picking/berries.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/dodrio_berry_picking/berries.png.4bpp $(GFX)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/dodrio_berry_picking/bg.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/dodrio_berry_picking/bg.png.4bpp $(GFX)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/dodrio_berry_picking/tree_border.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/dodrio_berry_picking/tree_border.png.4bpp $(GFX)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/dodrio_berry_picking/status.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/dodrio_berry_picking/status.png.4bpp $(GFX)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/dodrio_berry_picking/cloud.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/dodrio_berry_picking/cloud.png.4bpp $(GFX)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/dodrio_berry_picking/dodrio.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/dodrio_berry_picking/dodrio.png.4bpp $(GFX)
	$(GFX) $< $@




$(JP_GRAPHICS_GFX_ROOT)graphics/picture_frame/cool.png.4bpp.rl: $(JP_GRAPHICS_GFX_ROOT)graphics/picture_frame/cool.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/picture_frame/beauty.png.4bpp.rl: $(JP_GRAPHICS_GFX_ROOT)graphics/picture_frame/beauty.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/picture_frame/cute.png.4bpp.rl: $(JP_GRAPHICS_GFX_ROOT)graphics/picture_frame/cute.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/picture_frame/smart.png.4bpp.rl: $(JP_GRAPHICS_GFX_ROOT)graphics/picture_frame/smart.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/picture_frame/tough.png.4bpp.rl: $(JP_GRAPHICS_GFX_ROOT)graphics/picture_frame/tough.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/picture_frame/lobby.png_num_tiles_86__Wnum_tiles.4bpp.rl: $(JP_GRAPHICS_GFX_ROOT)graphics/picture_frame/lobby.png_num_tiles_86__Wnum_tiles.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/starter_choose/tiles.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/starter_choose/tiles.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/starter_choose/pokeball_selection.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/starter_choose/pokeball_selection.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/starter_choose/starter_circle.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/starter_choose/starter_circle.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/wallclock/clock.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/wallclock/clock.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/wallclock/hand.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/wallclock/hand.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_squares_blanktiles.png.4bpp: graphics/battle_transitions/frontier_squares_blanktiles.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_squares_1.png.4bpp: graphics/battle_transitions/frontier_squares_1.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_square_1.4bpp: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_squares_blanktiles.png.4bpp $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_squares_1.png.4bpp
	@mkdir -p $(dir $@)
	@cat $^ > $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_squares_2.png.4bpp: graphics/battle_transitions/frontier_squares_2.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_square_2.4bpp: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_squares_blanktiles.png.4bpp $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_squares_2.png.4bpp
	@mkdir -p $(dir $@)
	@cat $^ > $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_squares_3.png.4bpp: graphics/battle_transitions/frontier_squares_3.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_square_3.4bpp: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_squares_blanktiles.png.4bpp $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_squares_3.png.4bpp
	@mkdir -p $(dir $@)
	@cat $^ > $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_squares_4.png.4bpp: graphics/battle_transitions/frontier_squares_4.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_square_4.4bpp: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_squares_blanktiles.png.4bpp $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_squares_4.png.4bpp
	@mkdir -p $(dir $@)
	@cat $^ > $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_logo.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_logo.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_square_1.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_square_1.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_square_2.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_square_2.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_square_3.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_square_3.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_square_4.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_square_4.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/kyogre.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/kyogre.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/groudon.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/groudon.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/team_aqua.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/team_aqua.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/team_magma.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/team_magma.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_logo_center.png_num_tiles_43__Wnum_tiles.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_logo_center.png_num_tiles_43__Wnum_tiles.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_logo_circles.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_transitions/frontier_logo_circles.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/textbox_0.pal.gbapal: graphics/battle_interface/textbox_0.pal $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/textbox_1.pal.gbapal: graphics/battle_interface/textbox_1.pal $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/textbox.gbapal: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/textbox_0.pal.gbapal $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/textbox_1.pal.gbapal
	@mkdir -p $(dir $@)
	@cat $^ > $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/hpbar_anim_unused.png.4bpp: graphics/battle_interface/hpbar_anim_unused.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/numbers1.png.4bpp: graphics/battle_interface/numbers1.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/numbers2.png.4bpp: graphics/battle_interface/numbers2.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/battle_bar.4bpp: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/hpbar_anim_unused.png.4bpp $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/numbers1.png.4bpp $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/numbers2.png.4bpp
	@mkdir -p $(dir $@)
	@cat $^ > $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/level_up_banner.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/level_up_banner.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/textbox.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/textbox.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/textbox.gbapal.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/textbox.gbapal $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/hpbar_unused.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/hpbar_unused.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/unused_window.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/unused_window.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/unused_window.png.gbapal.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/unused_window.png.gbapal $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/battle_bar.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/battle_bar.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/unused_window2.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/unused_window2.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/unused_window2bar.png_num_tiles_5__Wnum_tiles.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/unused_window2bar.png_num_tiles_5__Wnum_tiles.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/hpbar.png.4bpp: graphics/battle_interface/hpbar.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/expbar.png.4bpp: graphics/battle_interface/expbar.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/status.png.4bpp: graphics/battle_interface/status.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/misc.png.4bpp: graphics/battle_interface/misc.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/hpbar_anim.png.4bpp: graphics/battle_interface/hpbar_anim.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/misc_frameend.png.4bpp: graphics/battle_interface/misc_frameend.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/ball_display.png.4bpp: graphics/battle_interface/ball_display.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/ball_caught_indicator.png.4bpp: graphics/battle_interface/ball_caught_indicator.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/status2.png.4bpp: graphics/battle_interface/status2.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/status3.png.4bpp: graphics/battle_interface/status3.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/status4.png.4bpp: graphics/battle_interface/status4.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/healthbox_doubles_frameend.png.4bpp: graphics/battle_interface/healthbox_doubles_frameend.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/healthbox_doubles_frameend_bar.png.4bpp: graphics/battle_interface/healthbox_doubles_frameend_bar.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/unused_window3.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/unused_window3.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/unused_window4.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/unused_window4.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/text.pal.gbapal.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/text.pal.gbapal $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/ball_status_bar.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/ball_status_bar.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/enemy_mon_shadow.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/enemy_mon_shadow.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/healthbox_singles_player.png_mwidth_8__mheight_8.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/healthbox_singles_player.png_mwidth_8__mheight_8.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/healthbox_singles_opponent.png_mwidth_8__mheight_4.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/healthbox_singles_opponent.png_mwidth_8__mheight_4.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/healthbox_doubles_player.png_mwidth_8__mheight_4.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/healthbox_doubles_player.png_mwidth_8__mheight_4.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/healthbox_doubles_opponent.png_mwidth_8__mheight_4.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/healthbox_doubles_opponent.png_mwidth_8__mheight_4.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/healthbox_safari.png_mwidth_8__mheight_8.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/battle_interface/healthbox_safari.png_mwidth_8__mheight_8.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/easy_chat/interview_frame.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/easy_chat/interview_frame.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/easy_chat/text_input_frame.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/easy_chat/text_input_frame.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/easy_chat/rectangle_cursor.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/easy_chat/rectangle_cursor.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/easy_chat/mode.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/easy_chat/mode.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/easy_chat/window.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/easy_chat/window.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/easy_chat/button_window.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/easy_chat/button_window.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/cable_car/bg.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/cable_car/bg.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/cable_car/cable_car.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/cable_car/cable_car.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/cable_car/door.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/cable_car/door.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/cable_car/cable.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/cable_car/cable.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_pikachu.png.4bpp: graphics/slot_machine/reel_time_pikachu.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_machine.png.4bpp: graphics/slot_machine/reel_time_machine.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_gfx.4bpp: $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_pikachu.png.4bpp $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_machine.png.4bpp
	@mkdir -p $(dir $@)
	@cat $^ >$@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_gfx.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_gfx.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/menu.png.gbapal: graphics/slot_machine/menu.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/menu.png.4bpp: graphics/slot_machine/menu.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/menu.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/menu.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_symbols/1.png.gbapal: graphics/slot_machine/reel_symbols/1.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_pikachu.png.gbapal: graphics/slot_machine/reel_time_pikachu.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/shadow.png.gbapal: graphics/slot_machine/shadow.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_machine.png.gbapal: graphics/slot_machine/reel_time_machine.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/smoke.png.gbapal: graphics/slot_machine/smoke.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_explosion/0.png.gbapal: graphics/slot_machine/reel_time_explosion/0.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/digital_display.png.gbapal: graphics/slot_machine/digital_display.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_symbols/1.png.4bpp: graphics/slot_machine/reel_symbols/1.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_symbols/2.png.4bpp: graphics/slot_machine/reel_symbols/2.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_symbols/3.png.4bpp: graphics/slot_machine/reel_symbols/3.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_symbols/4.png.4bpp: graphics/slot_machine/reel_symbols/4.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_symbols/5.png.4bpp: graphics/slot_machine/reel_symbols/5.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_symbols/6.png.4bpp: graphics/slot_machine/reel_symbols/6.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_symbols/7.png.4bpp: graphics/slot_machine/reel_symbols/7.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/digital_display.png.4bpp: graphics/slot_machine/digital_display.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/digital_display.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/digital_display.png.4bpp $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/numbers/0.png.4bpp: graphics/slot_machine/numbers/0.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/numbers/1.png.4bpp: graphics/slot_machine/numbers/1.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/numbers/2.png.4bpp: graphics/slot_machine/numbers/2.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/numbers/3.png.4bpp: graphics/slot_machine/numbers/3.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/numbers/4.png.4bpp: graphics/slot_machine/numbers/4.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/numbers/5.png.4bpp: graphics/slot_machine/numbers/5.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/numbers/6.png.4bpp: graphics/slot_machine/numbers/6.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/numbers/7.png.4bpp: graphics/slot_machine/numbers/7.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/numbers/8.png.4bpp: graphics/slot_machine/numbers/8.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/numbers/9.png.4bpp: graphics/slot_machine/numbers/9.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/bolt.png.4bpp: graphics/slot_machine/bolt.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/duck.png.4bpp: graphics/slot_machine/duck.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/smoke.png.4bpp: graphics/slot_machine/smoke.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_numbers/0.png.4bpp: graphics/slot_machine/reel_time_numbers/0.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_numbers/1.png.4bpp: graphics/slot_machine/reel_time_numbers/1.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_numbers/2.png.4bpp: graphics/slot_machine/reel_time_numbers/2.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_numbers/3.png.4bpp: graphics/slot_machine/reel_time_numbers/3.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_numbers/4.png.4bpp: graphics/slot_machine/reel_time_numbers/4.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_numbers/5.png.4bpp: graphics/slot_machine/reel_time_numbers/5.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/large_bolt/0.png.4bpp: graphics/slot_machine/large_bolt/0.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/large_bolt/1.png.4bpp: graphics/slot_machine/large_bolt/1.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_explosion/0.png.4bpp: graphics/slot_machine/reel_time_explosion/0.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_explosion/1.png.4bpp: graphics/slot_machine/reel_time_explosion/1.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/shadow.png.4bpp: graphics/slot_machine/shadow.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/pika_aura.png.4bpp: graphics/slot_machine/pika_aura.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/reel_time_number_gap.png.4bpp: graphics/slot_machine/reel_time_number_gap.png $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/flashing_lights_inside.pal.gbapal: graphics/slot_machine/flashing_lights_inside.pal $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/flashing_lights_middle.pal.gbapal: graphics/slot_machine/flashing_lights_middle.pal $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/flashing_lights_outside.pal.gbapal: graphics/slot_machine/flashing_lights_outside.pal $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/pokeball_shining_0.pal.gbapal: graphics/slot_machine/pokeball_shining_0.pal $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/pokeball_shining_1.pal.gbapal: graphics/slot_machine/pokeball_shining_1.pal $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/slot_machine/pokeball_shining_2.pal.gbapal: graphics/slot_machine/pokeball_shining_2.pal $(GFX)
	@mkdir -p $(dir $@)
	$(GFX) $< $@

# Generate the complete Trade source family in the build cache.

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/text.pal.gbapal: graphics/trade/text.pal | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/pokeball.png.gbapal: graphics/trade/pokeball.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/pokeball.png.4bpp: graphics/trade/pokeball.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/pokeball_symbol.png.8bpp: graphics/trade/pokeball_symbol.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/unused1.pal.gbapal: graphics/trade/unused1.pal | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/gba.pal.gbapal: graphics/trade/gba.pal | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/unused2.pal.gbapal: graphics/trade/unused2.pal | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/wireless_signal_none.pal.gbapal: graphics/trade/wireless_signal_none.pal | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/link_mon.pal.gbapal: graphics/trade/link_mon.pal | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/link_mon_glow.png.4bpp: graphics/trade/link_mon_glow.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/link_mon_shadow.png.4bpp: graphics/trade/link_mon_shadow.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/cable_end.png.4bpp: graphics/trade/cable_end.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/gba_screen.png.4bpp: graphics/trade/gba_screen.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/gba_affine.png.8bpp: graphics/trade/gba_affine.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/crossing_highlight_wireless.bin.lz: graphics/trade/crossing_highlight_wireless.bin | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/wireless_signal_send.pal.gbapal: graphics/trade/wireless_signal_send.pal | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/wireless_signal_receive.pal.gbapal: graphics/trade/wireless_signal_receive.pal | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/wireless_signal.png.4bpp: graphics/trade/wireless_signal.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/wireless_signal.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/trade/wireless_signal.png.4bpp | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/wireless_signal.bin.lz: graphics/trade/wireless_signal.bin | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/link_mon_shadow.pal.gbapal: graphics/trade/link_mon_shadow.pal | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/gba_pal2.pal.gbapal: graphics/trade/gba_pal2.pal | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/gba.png.4bpp: graphics/trade/gba.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/menu.pal.gbapal: graphics/trade/menu.pal | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/cursor.pal.gbapal: graphics/trade/cursor.pal | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/menu.png.4bpp: graphics/trade/menu.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/trade/cursor.png.4bpp: graphics/trade/cursor.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

# Evolution scene and sparkle outputs remain in the build cache.

$(JP_GRAPHICS_GFX_ROOT)graphics/evolution_scene/unused_1.pal.gbapal: graphics/evolution_scene/unused_1.pal | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/evolution_scene/bg.png.4bpp: graphics/evolution_scene/bg.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/evolution_scene/bg.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/evolution_scene/bg.png.4bpp | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/evolution_scene/bg_inner.bin.lz: graphics/evolution_scene/bg_inner.bin | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/evolution_scene/bg_outer.bin.lz: graphics/evolution_scene/bg_outer.bin | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/evolution_scene/bg_anim_intro.pal.gbapal: graphics/evolution_scene/bg_anim_intro.pal | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/evolution_scene/unused_2.pal.gbapal: graphics/evolution_scene/unused_2.pal | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/evolution_scene/unused_3.pal.gbapal: graphics/evolution_scene/unused_3.pal | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/evolution_scene/unused_4.pal.gbapal: graphics/evolution_scene/unused_4.pal | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/evolution_scene/bg_anim.pal.gbapal: graphics/evolution_scene/bg_anim.pal | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/misc/evo_sparkle.png.gbapal: graphics/misc/evo_sparkle.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/misc/evo_sparkle.png.4bpp: graphics/misc/evo_sparkle.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/misc/evo_sparkle.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/misc/evo_sparkle.png.4bpp | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

# Generate the complete Berry Blender source family in the build cache.

$(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/center.png.gbapal: graphics/berry_blender/center.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/outer.png.gbapal: graphics/berry_blender/outer.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/unused.pal.gbapal: graphics/berry_blender/unused.pal | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/center.png.8bpp: graphics/berry_blender/center.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/center.png.8bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/center.png.8bpp | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/outer.png.4bpp: graphics/berry_blender/outer.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/outer.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/outer.png.4bpp | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/outer_map.bin.lz: graphics/berry_blender/outer_map.bin | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/misc.pal.gbapal: graphics/berry_blender/misc.pal | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/arrow.png.gbapal: graphics/berry_blender/arrow.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/arrow_old.png.4bpp: graphics/berry_blender/arrow_old.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/score_symbols.png.4bpp: graphics/berry_blender/score_symbols.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/particles.png.4bpp: graphics/berry_blender/particles.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/countdown_numbers.png.4bpp: graphics/berry_blender/countdown_numbers.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/start.png.4bpp: graphics/berry_blender/start.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@

$(JP_GRAPHICS_GFX_ROOT)graphics/berry_blender/arrow.png.4bpp: graphics/berry_blender/arrow.png | tools
	@mkdir -p $(dir $@)
	$(GFX) $< $@














$(JP_GRAPHICS_GFX_ROOT)graphics/interface/scroll_indicator.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/interface/scroll_indicator.png.4bpp $(GFX) | tools
	@mkdir -p $(dir $@)
	@$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/interface/outline_cursor.png_num_tiles_8__Wnum_tiles.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/interface/outline_cursor.png_num_tiles_8__Wnum_tiles.4bpp $(GFX) | tools
	@mkdir -p $(dir $@)
	@$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/interface/arrow_cursor.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/interface/arrow_cursor.png.4bpp $(GFX) | tools
	@mkdir -p $(dir $@)
	@$(GFX) $< $@


$(JP_GRAPHICS_GFX_ROOT)graphics/birch_speech/shadow.png.4bpp.lz: $(JP_GRAPHICS_GFX_ROOT)graphics/birch_speech/shadow.png.4bpp $(GFX) | tools
	@mkdir -p $(dir $@)
	@$(GFX) $< $@













$(C_BUILDDIR)/libc/reent/impure.o: src/libc/reent/impure.c Makefile src/libc/rom_init.h tools/agbcc-src/libc/include/reent.h tools/agbcc-src/libc/include/sys/reent.h tools/agbcc-src/libc/include/malloc.h tools/agbcc-src/libc/include/_ansi.h


$(C_BUILDDIR)/libc/locale/locale.o: src/libc/locale/locale.c Makefile src/libc/rom_init.h tools/agbcc-src/libc/include/reent.h tools/agbcc-src/libc/include/sys/reent.h tools/agbcc-src/libc/include/malloc.h tools/agbcc-src/libc/include/_ansi.h


$(C_BUILDDIR)/libc/stdlib/mallocr.o: src/libc/stdlib/mallocr.c Makefile src/libc/rom_init.h tools/agbcc-src/libc/include/reent.h tools/agbcc-src/libc/include/sys/reent.h tools/agbcc-src/libc/include/malloc.h tools/agbcc-src/libc/include/_ansi.h
































# Complete Battle Arena header and signed-rating table dependencies.


# Shared C text owner and full header/source dependency chains.














# Rebuild editable native graphic sources through the actual resource cache.




















# These translation units emit their native function order directly.


# Ordinary C compilation and dependency scanning, as in pokeemerald.
# Only actual compiler/ABI options and temporary multi-output source bindings differ.
# Transitional padding for remaining function-section inputs: GNU as pads
# executable input sections with Thumb NOPs, while JP stores zero alignment.
# Ordinary units pass through unchanged; remove this with the remaining
# compiler/source function sections as native source units are restored.
# Inspect actual section directives so explicit section attributes in existing
# source variants receive the same compatibility treatment without a file list.
C_INPUT_ALIGNMENT = awk '/^[ \t]*\.section[ \t]+/{qualified = ($$2 ~ /^\.text\./)} /^[ \t]*\.text([ \t]|$$)/{qualified = 0} /^\.Lfe[0-9]+:/ && qualified {print "\t.align\t2, 0"} {print}'

define compile_c
@mkdir -p $(dir $@)
@set -o pipefail; $(CPP) $(CPPFLAGS) -P -x c $< | $(PREPROC) -i -g $(JP_GRAPHICS_GFX_ROOT) $< charmap.txt | $(or $(CC1),$(CC)) $(CFLAGS) -o - - | $(C_INPUT_ALIGNMENT) | cat - <(printf '.text\n\t.align\t2, 0\n') | $(AS) $(ASFLAGS) -o $@ -
endef

define scan_c
@mkdir -p $(dir $@)
$(SCANINC) -M $@ -g $(JP_GRAPHICS_GFX_ROOT) -I include -I tools/agbcc/include -I "" $<
endef

$(C_BUILDDIR)/%.o: $(C_SUBDIR)/%.c Makefile charmap.txt $(PREPROC)
	$(compile_c)

$(C_BUILDDIR)/%.d: $(C_SUBDIR)/%.c Makefile | tools
	$(scan_c)

# The bundled newlib has its own historical compiler and public headers.
$(C_BUILDDIR)/libc/%.o: CC1 := tools/agbcc/bin/old_agbcc
$(C_BUILDDIR)/libc/%.o: CFLAGS := -O2 -fno-builtin -ffunction-sections
$(C_BUILDDIR)/libc/%.o $(C_BUILDDIR)/libc/%.d: CPPFLAGS := -I tools/agbcc-src/libc/include -I tools/agbcc-src/ginclude -nostdinc -undef
$(C_BUILDDIR)/libc/mprec.o $(C_BUILDDIR)/libc/mprec.d: CPPFLAGS += -I tools/agbcc-src/libc/stdlib -D__IEEE_LITTLE_ENDIAN

$(C_BUILDDIR)/libc/%.d: $(C_SUBDIR)/libc/%.c Makefile | tools
	@mkdir -p $(dir $@)
	$(CPP) -M -MT $(patsubst %.d,%.o,$@) -MT $@ $(CPPFLAGS) -x c $< > $@

# These are existing independently compiled source variants, not native-unit whitelists.
$(C_BUILDDIR)/libisagbprn_%.o: $(C_SUBDIR)/libisagbprn.c Makefile charmap.txt $(PREPROC)
	$(compile_c)

$(C_BUILDDIR)/libisagbprn_%.d: $(C_SUBDIR)/libisagbprn.c Makefile | tools
	$(scan_c)



$(C_BUILDDIR)/pokenav_conditions_gfx_tail.o: $(C_SUBDIR)/pokenav_conditions_gfx.c Makefile charmap.txt $(PREPROC)
	$(compile_c)

$(C_BUILDDIR)/pokenav_conditions_gfx_tail.d: $(C_SUBDIR)/pokenav_conditions_gfx.c Makefile | tools
	$(scan_c)

-include $(filter-out $(MAKEFILE_LIST),$(C_DEPFILES))
