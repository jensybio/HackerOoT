# Host-only NTSC 1.0 probes. Keep all outputs inside this tool.
ROOT := ../..
BUILD := build
NM ?= nm
HOST_FLAGS := -std=c11 -ffreestanding -D_LANGUAGE_C -DF3DEX_GBI_2 \
    -DOOT_VERSION=NTSC_1_0 -DOOT_REVISION=0 -DOOT_REGION=REGION_US \
    -DPLATFORM_N64=1 -DPLATFORM_GC=0 -DPLATFORM_IQUE=0 \
    -DLIBULTRA_VERSION=LIBULTRA_VERSION_I -DLIBULTRA_PATCH=1 \
    -I$(ROOT)/include -I$(ROOT)/include/libc -I$(ROOT)/src -I$(ROOT)

.PHONY: probe clean
probe: $(BUILD)/effects.o $(BUILD)/layout
	@echo "Unresolved symbols in effects.o"
	$(NM) -u $(BUILD)/effects.o
	@$(BUILD)/layout

$(BUILD):
	mkdir -p $@

$(BUILD)/effects.o: $(ROOT)/src/audio/internal/effects.c Makefile | $(BUILD)
	$(CC) $(HOST_FLAGS) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD)/layout: probes/layout.c Makefile | $(BUILD)
	$(CC) $(HOST_FLAGS) $(CPPFLAGS) $(CFLAGS) -MMD -MP -MF $@.d $< $(LDFLAGS) -o $@

-include $(BUILD)/effects.d $(BUILD)/layout.d

clean:
	$(RM) -r build
