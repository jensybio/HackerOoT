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

# Use separate objects so probe still measures the unmodified SDK aliases.
NATIVE_FLAGS := $(HOST_FLAGS) -include include/platform/native_types.h \
    -ffunction-sections -fdata-sections -ffp-contract=off $(CPPFLAGS) $(CFLAGS)
ifeq ($(shell uname -s),Darwin)
STRIP_UNUSED := -Wl,-dead_strip
else
STRIP_UNUSED := -Wl,--gc-sections
endif

.PHONY: layout test test-types test-commands test-effects
layout: $(BUILD)/native_layout
	@$<

test: test-types test-commands test-effects
test-types: $(BUILD)/test_types
	@$<
test-commands: $(BUILD)/test_commands
	@$<
test-effects: $(BUILD)/test_effects
	@$<

$(BUILD)/native_layout: probes/layout.c Makefile | $(BUILD)
	$(CC) $(NATIVE_FLAGS) -MMD -MP -MF $@.d $< $(LDFLAGS) -o $@

$(BUILD)/native_%.o: $(ROOT)/src/audio/internal/%.c Makefile | $(BUILD)
	$(CC) $(NATIVE_FLAGS) -MMD -MP -c $< -o $@

$(BUILD)/test_effects: $(BUILD)/native_effects.o $(BUILD)/native_data.o

$(BUILD)/test_%: tests/test_%.c Makefile | $(BUILD)
	$(CC) $(NATIVE_FLAGS) -MMD -MP -MF $@.d $< $(filter %.o,$^) $(LDFLAGS) $(STRIP_UNUSED) -o $@

-include $(BUILD)/native_layout.d $(BUILD)/native_effects.d $(BUILD)/native_data.d \
    $(BUILD)/test_types.d $(BUILD)/test_commands.d $(BUILD)/test_effects.d

# Optional host-side microcode generation. Existing tests stay offline.
PYTHON ?= python3
export RSPRECOMP RSP_INCBIN
.PHONY: rsp-check rsp-toolchain rsp-recomp test-rsp-config
rsp-check:
	$(PYTHON) -B scripts/rsp.py check
rsp-toolchain:
	$(PYTHON) -B scripts/rsp.py toolchain
rsp-recomp:
	$(PYTHON) -B scripts/rsp.py generate
test-rsp-config:
	$(PYTHON) -B tests/test_rsp.py

export CXX
.PHONY: test-rsp test-rsp-harness
test-rsp: $(BUILD)/task.o
	$(PYTHON) -B scripts/run_task.py
test-rsp-harness: $(BUILD)/task.o
	$(PYTHON) -B scripts/run_task.py --fixture

$(BUILD)/task.o: rsp/task.c Makefile | $(BUILD)
	$(CC) $(NATIVE_FLAGS) -MMD -MP -c $< -o $@

-include $(BUILD)/task.d

FONT ?= 0
export AUDIO_DIR
.PHONY: assets inspect test-assets
assets:
	$(PYTHON) -B scripts/assets.py prepare
inspect:
	$(PYTHON) -B scripts/assets.py inspect --font "$(FONT)" $(if $(EFFECT),--effect "$(EFFECT)") $(if $(INSTRUMENT),--instrument "$(INSTRUMENT)")
test-assets: $(BUILD)/task.o
	$(PYTHON) -B scripts/assets.py test
	$(PYTHON) -B tests/test_assets.py
	$(PYTHON) -B scripts/run_task.py --assets $(BUILD)/hello.z64a

.PHONY: test-decode render-sample
test-decode: $(BUILD)/task.o
	$(PYTHON) -B tests/test_decode.py
	$(PYTHON) -B scripts/decode.py --test
render-sample: $(BUILD)/task.o
	$(PYTHON) -B scripts/decode.py --font "$(FONT)" --effect "$(or $(EFFECT),136)"

.PHONY: render-voice test-voice
$(BUILD)/voice.o: rsp/voice.c rsp/voice.h scripts/native_voice.py Makefile \
    $(ROOT)/src/audio/internal/seqplayer.c $(ROOT)/src/audio/internal/playback.c $(ROOT)/src/audio/internal/synthesis.c | $(BUILD)
	$(PYTHON) -B scripts/native_voice.py
	$(CC) $(NATIVE_FLAGS) -DMML_VERSION=0 -I$(BUILD) -MMD -MP -c $< -o $@

-include $(BUILD)/voice.d
PITCH ?= 1
VOLUME ?= 1
PAN ?= 64
render-voice test-voice: $(BUILD)/native_effects.o $(BUILD)/voice.o $(BUILD)/native_data.o $(BUILD)/task.o
	$(PYTHON) -B scripts/voice.py $(if $(filter test-voice,$@),--test,--font "$(FONT)" --effect "$(or $(EFFECT),136)" --pitch "$(PITCH)" --volume "$(VOLUME)" --pan "$(PAN)")

.PHONY: test-timeline render-timeline
FILE ?= tests/timelines/voice-demo.json
test-timeline render-timeline: $(BUILD)/native_effects.o $(BUILD)/voice.o $(BUILD)/native_data.o $(BUILD)/task.o
	$(if $(filter test-timeline,$@),$(PYTHON) -B tests/test_timeline.py)
	$(PYTHON) -B scripts/timeline.py $(if $(filter test-timeline,$@),--test,"$(FILE)") $(if $(filter 1,$(TRACE)),--trace)

.PHONY: render-instrument test-instrument
NOTE ?= C4
DURATION ?= 4
ENVELOPE ?= original
render-instrument test-instrument: $(BUILD)/native_effects.o $(BUILD)/voice.o $(BUILD)/native_data.o $(BUILD)/task.o
	$(PYTHON) -B scripts/play_instrument.py $(if $(filter test-instrument,$@),--test,--font "$(FONT)" --instrument "$(or $(INSTRUMENT),52)" --note "$(NOTE)" --duration "$(DURATION)" --envelope "$(ENVELOPE)" --pitch "$(PITCH)" --volume "$(VOLUME)" --pan "$(PAN)")

.PHONY: test-expression
test-expression: $(BUILD)/native_effects.o $(BUILD)/voice.o $(BUILD)/native_data.o $(BUILD)/task.o
	$(PYTHON) -B tests/test_expression.py

.PHONY: test-sequence
test-sequence: $(BUILD)/native_effects.o $(BUILD)/voice.o $(BUILD)/native_data.o $(BUILD)/task.o
	$(PYTHON) -B scripts/sequence.py

.PHONY: test-sequence-expression
test-sequence-expression: $(BUILD)/native_effects.o $(BUILD)/voice.o $(BUILD)/native_data.o $(BUILD)/task.o
	$(PYTHON) -B scripts/sequence_expression.py

.PHONY: test-sequence-zero seq0-image
seq0-image: | $(BUILD)
	$(PYTHON) -B scripts/sequence_zero.py generate

$(BUILD)/seq0_voice.o: $(BUILD)/voice.o seq0-image
	$(CC) $(NATIVE_FLAGS) -DMML_VERSION=0 -DZ64_SEQ0 -I$(BUILD) -MMD -MP -c rsp/voice.c -o $@

-include $(BUILD)/seq0_voice.d
test-sequence-zero: $(BUILD)/manager.o $(BUILD)/params.o $(BUILD)/native_effects.o $(BUILD)/seq0_voice.o $(BUILD)/native_data.o $(BUILD)/task.o
	$(PYTHON) -B scripts/sequence_zero.py

GAME_SRC ?= $(ROOT)/src/audio/game
$(BUILD)/manager.o: rsp/manager.c rsp/gameplay.inc scripts/native_sfx.py $(GAME_SRC)/sfx.c $(GAME_SRC)/general.c $(GAME_SRC)/session_config.c Makefile | $(BUILD)
	$(PYTHON) -B scripts/native_sfx.py $(GAME_SRC)
	$(CC) $(NATIVE_FLAGS) -I$(BUILD) -MMD -MP -c $< -o $@

$(BUILD)/params.o: $(GAME_SRC)/sfx_params.c Makefile | $(BUILD)
	$(CC) $(NATIVE_FLAGS) -MMD -MP -c $< -o $@

-include $(BUILD)/manager.d $(BUILD)/params.d
.PHONY: render-sfx test-sfx
ID ?= 0x6880
.PHONY: test-layered
test-layered test-sfx render-sfx: $(BUILD)/native_effects.o $(BUILD)/seq0_voice.o $(BUILD)/native_data.o $(BUILD)/task.o $(BUILD)/manager.o $(BUILD)/params.o
	$(PYTHON) -B scripts/sfx.py $(if $(filter test-layered,$@),--layered,$(if $(filter test-sfx,$@),--test,--id "$(ID)" $(if $(SPEC),--spec "$(SPEC)") --mix "$(or $(MIX),full)" --echo "$(or $(ECHO),0)" $(if $(STOP),--stop "$(STOP)") $(if $(SEED),--seed "$(SEED)")))

.PHONY: test-small-adpcm test-enemy
test-small-adpcm: $(BUILD)/task.o
	$(PYTHON) -B scripts/small_adpcm.py

test-enemy: test-small-adpcm $(BUILD)/native_effects.o $(BUILD)/seq0_voice.o $(BUILD)/native_data.o $(BUILD)/task.o $(BUILD)/manager.o $(BUILD)/params.o
	$(PYTHON) -B scripts/sfx.py --enemy

.PHONY: test-coverage scan-sfx test-lifecycle
test-lifecycle test-coverage scan-sfx: $(BUILD)/native_effects.o $(BUILD)/seq0_voice.o $(BUILD)/native_data.o $(BUILD)/task.o $(BUILD)/manager.o $(BUILD)/params.o
test-coverage:
	$(PYTHON) -B scripts/sfx.py --demos
test-lifecycle:
	$(PYTHON) -B scripts/lifecycle.py
scan-sfx:
	$(PYTHON) -B scripts/sfx_scan.py

.PHONY: demo-synth test-expansion
$(BUILD)/test_waves: $(BUILD)/native_data.o
-include $(BUILD)/test_waves.d
demo-synth: $(BUILD)/test_waves
	$(PYTHON) -B scripts/wave_demo.py

test-expansion: demo-synth $(BUILD)/native_effects.o $(BUILD)/seq0_voice.o $(BUILD)/native_data.o $(BUILD)/task.o $(BUILD)/manager.o $(BUILD)/params.o
	$(PYTHON) -B scripts/expansion.py

.PHONY: test-reverb test-rooms test-advanced test-rates list-specs playback test-playback
test-reverb test-rooms test-advanced test-rates playback test-playback: $(BUILD)/native_effects.o $(BUILD)/seq0_voice.o $(BUILD)/native_data.o $(BUILD)/task.o $(BUILD)/manager.o $(BUILD)/params.o
test-reverb:
	$(PYTHON) -B scripts/reverb.py
test-rooms:
	$(PYTHON) -B scripts/rooms.py
test-advanced:
	$(PYTHON) -B scripts/advanced.py
test-rates:
	$(PYTHON) -B scripts/rates.py
list-specs:
	$(PYTHON) -B scripts/specs.py

playback:
	PYTHONPATH=scripts $(PYTHON) -B -c 'import run_task; run_task.prepare_runner("stream")'
test-playback:
	$(PYTHON) -B tests/test_playback.py

.PHONY: test-sustained
test-sustained: playback
	$(PYTHON) -B tests/test_sustained.py

.PHONY: test-randomization
test-randomization: playback
	$(PYTHON) -B tests/test_randomization.py

.PHONY: test-gameplay
test-gameplay: playback
	$(PYTHON) -B tests/test_gameplay.py

.PHONY: inspector test-inspector
inspector: playback $(BUILD)/test_waves
test-inspector: inspector
	$(PYTHON) -B tests/test_source_index.py

.PHONY: test-sequence-inspector
test-sequence-inspector: playback
	$(PYTHON) -B tests/test_sequence_inspector.py
