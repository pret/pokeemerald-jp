# Map JSON data
MAPS_DIR := $(DATA_ASM_SUBDIR)/maps
LAYOUTS_DIR := $(DATA_ASM_SUBDIR)/layouts
INCLUDECONSTS_OUTDIR := include/constants

MAP_JSONS := $(wildcard $(MAPS_DIR)/*/map.json)
MAP_DIRS := $(dir $(MAP_JSONS))
MAP_CONNECTIONS := $(addsuffix connections.inc,$(MAP_DIRS))
MAP_EVENTS := $(addsuffix events.inc,$(MAP_DIRS))
MAP_HEADERS := $(addsuffix header.inc,$(MAP_DIRS))

MAP_GROUPS := $(MAPS_DIR)/connections.inc $(MAPS_DIR)/groups.inc $(MAPS_DIR)/events.inc $(MAPS_DIR)/headers.inc
MAP_LAYOUTS := $(LAYOUTS_DIR)/layouts.inc $(LAYOUTS_DIR)/layouts_table.inc
AUTO_GEN_TARGETS += $(MAP_CONNECTIONS) $(MAP_EVENTS) $(MAP_HEADERS) $(MAP_GROUPS) $(MAP_LAYOUTS)
AUTO_GEN_TARGETS += $(INCLUDECONSTS_OUTDIR)/map_groups.h $(INCLUDECONSTS_OUTDIR)/layouts.h $(INCLUDECONSTS_OUTDIR)/map_event_ids.h

$(OBJ_DIR)/data/maps.o: $(MAP_LAYOUTS) $(MAPS_DIR)/headers.inc $(MAPS_DIR)/groups.inc $(MAPS_DIR)/connections.inc $(MAP_CONNECTIONS) $(MAP_HEADERS)
$(OBJ_DIR)/data/map_events.o: $(MAPS_DIR)/events.inc $(MAP_EVENTS)

$(MAPS_DIR)/%/header.inc $(MAPS_DIR)/%/events.inc $(MAPS_DIR)/%/connections.inc &: $(MAPS_DIR)/%/map.json $(LAYOUTS_DIR)/layouts.json | tools
	$(MAPJSON) map emerald $^ $(@D)

$(MAP_GROUPS) $(INCLUDECONSTS_OUTDIR)/map_groups.h &: $(MAPS_DIR)/map_groups.json | tools
	$(MAPJSON) groups emerald $< $(MAPS_DIR) $(INCLUDECONSTS_OUTDIR)

$(MAP_LAYOUTS) $(INCLUDECONSTS_OUTDIR)/layouts.h &: $(LAYOUTS_DIR)/layouts.json | tools
	$(MAPJSON) layouts emerald $< $(LAYOUTS_DIR) $(INCLUDECONSTS_OUTDIR)

$(INCLUDECONSTS_OUTDIR)/map_event_ids.h: $(MAP_JSONS) | tools
	@$(MAPJSON) event_constants emerald $^ $@
	@echo "$(MAPJSON) event_constants emerald <MAP_JSONS> $@"
