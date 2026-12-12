# JSON files are run through jsonproc, which is a tool that converts JSON data to an output file
# based on an Inja template. https://github.com/pantor/inja

AUTO_GEN_TARGETS += $(DATA_SRC_SUBDIR)/wild_encounters.h
$(DATA_SRC_SUBDIR)/wild_encounters.h: $(DATA_SRC_SUBDIR)/wild_encounters.json $(DATA_SRC_SUBDIR)/wild_encounters.json.txt $(JSONPROC) json_data_rules.mk
	$(JSONPROC) $(wordlist 1,2,$^) $@

$(C_BUILDDIR)/wild_encounter.o $(C_BUILDDIR)/wild_encounter.d: $(DATA_SRC_SUBDIR)/wild_encounters.h

AUTO_GEN_TARGETS += include/constants/wild_encounter.h
include/constants/wild_encounter.h: $(DATA_SRC_SUBDIR)/wild_encounters.json $(DATA_SRC_SUBDIR)/wild_encounters.constants.json.txt $(JSONPROC) json_data_rules.mk
	$(JSONPROC) $(wordlist 1,2,$^) $@

AUTO_GEN_TARGETS += $(DATA_SRC_SUBDIR)/region_map/region_map_entries.h
$(DATA_SRC_SUBDIR)/region_map/region_map_entries.h: $(DATA_SRC_SUBDIR)/region_map/region_map_sections.json $(DATA_SRC_SUBDIR)/region_map/region_map_sections.json.txt $(JSONPROC) json_data_rules.mk
	$(JSONPROC) $(wordlist 1,2,$^) $@

$(C_BUILDDIR)/region_map.o $(C_BUILDDIR)/region_map.d: $(DATA_SRC_SUBDIR)/region_map/region_map_entries.h

AUTO_GEN_TARGETS += include/constants/region_map_sections.h
include/constants/region_map_sections.h: $(DATA_SRC_SUBDIR)/region_map/region_map_sections.json $(DATA_SRC_SUBDIR)/region_map/region_map_sections.constants.json.txt $(JSONPROC) json_data_rules.mk
	$(JSONPROC) $(wordlist 1,2,$^) $@

AUTO_GEN_TARGETS += $(DATA_SRC_SUBDIR)/heal_locations.h
$(DATA_SRC_SUBDIR)/heal_locations.h: $(DATA_SRC_SUBDIR)/heal_locations.json $(DATA_SRC_SUBDIR)/heal_locations.json.txt $(JSONPROC) json_data_rules.mk
	$(JSONPROC) $(wordlist 1,2,$^) $@

$(C_BUILDDIR)/heal_location.o $(C_BUILDDIR)/heal_location.d: $(DATA_SRC_SUBDIR)/heal_locations.h

AUTO_GEN_TARGETS += include/constants/heal_locations.h
include/constants/heal_locations.h: $(DATA_SRC_SUBDIR)/heal_locations.json $(DATA_SRC_SUBDIR)/heal_locations.constants.json.txt $(JSONPROC) json_data_rules.mk
	$(JSONPROC) $(wordlist 1,2,$^) $@
