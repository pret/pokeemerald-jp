CRY_SUBDIR := sound/direct_sound_samples/cries
CRY_BIN_DIR := $(CRY_SUBDIR)
SOUND_BIN_DIR := sound
MID_ASM_DIR := $(MID_BUILDDIR)

# Keep the JP-only versions of sound effects as editable M4A assembly.
$(SONG_BUILDDIR)/%.o: $(SONG_SUBDIR)/%.s sound/MPlayDef.s audio_rules.mk Makefile
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -I sound --MD $(@:.o=.d) -o $@ $<

$(MID_BUILDDIR)/%.o: $(MID_ASM_DIR)/%.s sound/MPlayDef.s audio_rules.mk Makefile
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -I sound --MD $(@:.o=.d) -o $@ $<

JP_DIRECT_SOUND_WAVS := $(wildcard sound/direct_sound_samples/*.wav sound/direct_sound_samples/cries/*.wav)
JP_DIRECT_SOUND_ASSETS := $(patsubst %.wav,%.bin,$(JP_DIRECT_SOUND_WAVS))

# Compressed cries retain the original DPCM lookahead and tail length.
$(CRY_BIN_DIR)/%.bin: $(CRY_SUBDIR)/%.wav $(WAV2AGB) audio_rules.mk | tools
	$(WAV2AGB) -b -c -l 1 --no-pad $< $@

# Instruments and the Japanese Bard vowels are uncompressed PCM.
$(SOUND_BIN_DIR)/%.bin: sound/%.wav $(WAV2AGB) audio_rules.mk | tools
	$(WAV2AGB) -b $< $@

$(OBJ_DIR)/data/sound_data.o: sound/direct_sound_data.inc $(JP_DIRECT_SOUND_ASSETS) audio_rules.mk

JP_VOICEGROUP_INCLUDES := $(wildcard sound/voicegroups/*.inc sound/voicegroups/drumsets/*.inc sound/voicegroups/keysplits/*.inc)
JP_PROGRAMMABLE_WAVES := $(wildcard sound/programmable_wave_samples/*.pcm)

$(OBJ_DIR)/data/sound_data.o: asm/macros/m4a.inc asm/macros/music_voice.inc sound/voice_groups.inc sound/cry_tables.inc sound/keysplit_tables.inc sound/programmable_wave_data.inc sound/music_player_table.inc sound/song_table.inc $(JP_VOICEGROUP_INCLUDES) $(JP_PROGRAMMABLE_WAVES)

MID_CFG_PATH := $(MID_SUBDIR)/midi.cfg

# $1: Source path no extension, $2 Options
define MID_RULE
$(MID_ASM_DIR)/$1.s: $(MID_SUBDIR)/$1.mid $(MID_CFG_PATH) audio_rules.mk $(MID) | tools
	@mkdir -p $$(dir $$@)
	$(MID) $$< $$@ $2
endef
#                            source path,                             remaining text (options)
define MID_EXPANSION
	$(eval $(call MID_RULE,$(basename $(patsubst %:,%,$(word 1,$1))),$(wordlist 2,999,$1)))
endef

$(foreach line,$(shell cat $(MID_CFG_PATH) | sed "s/ /__SPACE__/g"),$(call MID_EXPANSION,$(subst __SPACE__, ,$(line))))
