# This controls building executables in the `tools` folder.
# Can be invoked through the `Makefile` or standalone.

MAKEFLAGS += --no-print-directory

# Inclusive list. If you don't want a tool to be built, don't add it here.
TOOLS_DIR := tools
TOOL_NAMES := bin2c gbafix gbagfx jsonproc mapjson mid2agb preproc ramscrgen rsfont scaninc wav2agb

TOOLDIRS := $(TOOL_NAMES:%=$(TOOLS_DIR)/%)

# Tool making doesnt require a pokeemerald dependency scan.
RULES_NO_SCAN += tools check-tools clean-tools $(TOOLDIRS)
.PHONY: $(RULES_NO_SCAN)

tools: $(TOOLDIRS)

$(TOOLDIRS):
	@$(MAKE) -C $@

# Let outputs depend on executable timestamps without duplicating submake recipes.
define host_tool
$(TOOLS_DIR)/$(1)/$(1): $(TOOLS_DIR)/$(1)
	@test -x $$@
endef
$(foreach name,$(TOOL_NAMES),$(eval $(call host_tool,$(name))))

clean-tools:
	@set -e; $(foreach tooldir,$(TOOLDIRS),$(MAKE) clean -C $(tooldir);)
