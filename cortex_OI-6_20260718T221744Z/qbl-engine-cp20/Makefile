CC ?= cc
AR ?= ar
ASAN_OPTIONS ?= detect_leaks=1
BUILD := build
CFLAGS := -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude
ASMFLAGS := -c -fPIC

B_ASM_OBJECT := $(BUILD)/qbl_b_u64.o
INSPECT_ASM_OBJECT := $(BUILD)/qbl_inspect_u64.o
STEP_ASM_OBJECT := $(BUILD)/qbl_step_u64.o
WIDE_ASM_OBJECT := $(BUILD)/qbl_step_wide_v0.o
ASM_OBJECTS := $(B_ASM_OBJECT) $(INSPECT_ASM_OBJECT) $(STEP_ASM_OBJECT) $(WIDE_ASM_OBJECT)
SNAPSHOT_OBJECT := $(BUILD)/qbl_snapshot.o
WORLD_OBJECT := $(BUILD)/world_core_v0.o
PHASE_WORLD_OBJECT := $(BUILD)/phase_world_cell_v0.o
PHASE_CAUSAL_OBJECT := $(BUILD)/phase_causal_pair_v0.o
PHASE_REGION_OBJECT := $(BUILD)/phase_causal_region_v0.o
PHASE_WIDE_OBJECT := $(BUILD)/phase_wide_v0.o
CELL_SNAPSHOT_OBJECT := $(BUILD)/phase_cell_snapshot_v1.o
EFFECT_PIPELINE_OBJECT := $(BUILD)/phase_effect_pipeline_v0.o
COMPLETION_STREAM_OBJECT := $(BUILD)/phase_completion_stream_v0.o
STREAMED_SLICE_OBJECT := $(BUILD)/phase_streamed_slice_v0.o
TRAVERSAL_OBJECT := $(BUILD)/phase_zone_traversal_v0.o
RETURN_JOURNEY_OBJECT := $(BUILD)/phase_return_journey_v0.o
ROUTE_CUSTODY_OBJECT := $(BUILD)/phase_route_custody_v0.o
GRAPH_CUSTODY_OBJECT := $(BUILD)/phase_graph_custody_v0.o
MULTI_GRAPH_OBJECT := $(BUILD)/phase_multi_graph_v0.o
REFERENCE_OBJECT := $(BUILD)/qbl_reference.o
WIDE_REFERENCE_OBJECT := $(BUILD)/qbl_wide_reference.o
KERNEL_ARCHIVE := $(BUILD)/libqbl_kernel.a
CP01_TEST_BINARY := $(BUILD)/test_cp0_cp1
CP02_TEST_BINARY := $(BUILD)/test_cp2
CP03_TEST_BINARY := $(BUILD)/test_cp3
CP04_TEST_BINARY := $(BUILD)/test_cp4
CP05_TEST_BINARY := $(BUILD)/test_cp5
CP06_TEST_BINARY := $(BUILD)/test_cp6
CP07_TEST_BINARY := $(BUILD)/test_cp7
CP08_TEST_BINARY := $(BUILD)/test_cp8
CP09_TEST_BINARY := $(BUILD)/test_cp9
CP10_TEST_BINARY := $(BUILD)/test_cp10
CP11_TEST_BINARY := $(BUILD)/test_cp11
CP12_TEST_BINARY := $(BUILD)/test_cp12
CP13_TEST_BINARY := $(BUILD)/test_cp13
CP14_TEST_BINARY := $(BUILD)/test_cp14
CP15_TEST_BINARY := $(BUILD)/test_cp15
CP16_TEST_BINARY := $(BUILD)/test_cp16
CP17_TEST_BINARY := $(BUILD)/test_cp17
CP18_TEST_BINARY := $(BUILD)/test_cp18
CP19_TEST_BINARY := $(BUILD)/test_cp19
CP20_TEST_BINARY := $(BUILD)/test_cp20
CLI_BINARY := $(BUILD)/qbl-cli
B_BENCH_BINARY := $(BUILD)/qbl-benchmark
INSPECT_BENCH_BINARY := $(BUILD)/qbl-inspect-benchmark
STEP_BENCH_BINARY := $(BUILD)/qbl-step-benchmark
RECORD_BENCH_BINARY := $(BUILD)/qbl-record-benchmark
ORTHAD_BENCH_BINARY := $(BUILD)/qbl-orthad-benchmark
SNAPSHOT_BENCH_BINARY := $(BUILD)/qbl-snapshot-benchmark
SNAPSHOT_FIXTURE_BINARY := $(BUILD)/qbl-snapshot-fixture
PHASE_WORLD_BENCH_BINARY := $(BUILD)/phase-world-benchmark
PHASE_CAUSAL_BENCH_BINARY := $(BUILD)/phase-causal-benchmark
PHASE_REGION_BENCH_BINARY := $(BUILD)/phase-region-benchmark
PHASE_WIDE_BENCH_BINARY := $(BUILD)/phase-wide-benchmark
CELL_SNAPSHOT_BENCH_BINARY := $(BUILD)/phase-cell-snapshot-benchmark
CELL_SNAPSHOT_FIXTURE_BINARY := $(BUILD)/phase-cell-fixture
EFFECT_BENCH_BINARY := $(BUILD)/phase-effect-benchmark
COMPLETION_BENCH_BINARY := $(BUILD)/phase-completion-benchmark
SLICE_BENCH_BINARY := $(BUILD)/phase-slice-benchmark
TRAVERSAL_BENCH_BINARY := $(BUILD)/phase-traversal-benchmark
RETURN_BENCH_BINARY := $(BUILD)/phase-return-benchmark
ROUTE_BENCH_BINARY := $(BUILD)/phase-route-benchmark
GRAPH_BENCH_BINARY := $(BUILD)/phase-graph-benchmark
MULTI_GRAPH_BENCH_BINARY := $(BUILD)/phase-multi-graph-benchmark

.PHONY: all check test audit snapshot-audit world-audit local-causality-audit hierarchical-causality-audit active-frontier-audit wide-storage-audit cell-persistence-audit effect-pipeline-audit completion-stream-audit streamed-slice-audit traversal-audit return-journey-audit route-custody-audit graph-custody-audit multi-graph-audit cli benchmark fixture library sanitizer analyze clean

all: check cli library benchmark

$(BUILD):
	mkdir -p $(BUILD)

$(B_ASM_OBJECT): asm/x86_64/qbl_b_u64.S | $(BUILD)
	$(CC) $(ASMFLAGS) $< -o $@

$(INSPECT_ASM_OBJECT): asm/x86_64/qbl_inspect_u64.S | $(BUILD)
	$(CC) $(ASMFLAGS) $< -o $@

$(STEP_ASM_OBJECT): asm/x86_64/qbl_step_u64.S | $(BUILD)
	$(CC) $(ASMFLAGS) $< -o $@

$(WIDE_ASM_OBJECT): asm/x86_64/qbl_step_wide_v0.S include/qbl_wide_v0.h | $(BUILD)
	$(CC) $(ASMFLAGS) $< -o $@

$(SNAPSHOT_OBJECT): native/persistence/qbl_snapshot.c include/qbl_abi.h | $(BUILD)
	$(CC) $(CFLAGS) -fPIC -c $< -o $@

$(REFERENCE_OBJECT): native/reference/qbl_reference.c include/qbl_abi.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(WIDE_REFERENCE_OBJECT): native/reference/qbl_wide_reference.c include/qbl_wide_v0.h tools/qbl_step_wide_v0_kernel.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(WORLD_OBJECT): native/world/world_core_v0.c include/world_core_v0.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(PHASE_WORLD_OBJECT): native/world/phase_world_cell_v0.c include/phase_world_cell_v0.h include/qbl_abi.h include/world_core_v0.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(PHASE_CAUSAL_OBJECT): native/world/phase_causal_pair_v0.c include/phase_causal_pair_v0.h include/phase_world_cell_v0.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(PHASE_REGION_OBJECT): native/world/phase_causal_region_v0.c include/phase_causal_region_v0.h include/phase_world_cell_v0.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(PHASE_WIDE_OBJECT): native/world/phase_wide_v0.c include/phase_wide_v0.h include/qbl_wide_v0.h include/world_core_v0.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(CELL_SNAPSHOT_OBJECT): native/persistence/phase_cell_snapshot_v1.c include/phase_cell_snapshot_v1.h include/phase_wide_v0.h include/world_core_v0.h | $(BUILD)
	$(CC) $(CFLAGS) -fPIC -c $< -o $@

$(EFFECT_PIPELINE_OBJECT): native/world/phase_effect_pipeline_v0.c include/phase_effect_pipeline_v0.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(COMPLETION_STREAM_OBJECT): native/world/phase_completion_stream_v0.c include/phase_completion_stream_v0.h include/phase_effect_pipeline_v0.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(STREAMED_SLICE_OBJECT): native/world/phase_streamed_slice_v0.c include/phase_streamed_slice_v0.h include/phase_completion_stream_v0.h include/phase_effect_pipeline_v0.h include/phase_wide_v0.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(TRAVERSAL_OBJECT): native/world/phase_zone_traversal_v0.c include/phase_zone_traversal_v0.h include/phase_completion_stream_v0.h include/phase_effect_pipeline_v0.h include/phase_wide_v0.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(RETURN_JOURNEY_OBJECT): native/world/phase_return_journey_v0.c include/phase_return_journey_v0.h include/phase_cell_snapshot_v1.h include/phase_zone_traversal_v0.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(ROUTE_CUSTODY_OBJECT): native/world/phase_route_custody_v0.c include/phase_route_custody_v0.h include/phase_cell_snapshot_v1.h include/phase_wide_v0.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(GRAPH_CUSTODY_OBJECT): native/world/phase_graph_custody_v0.c include/phase_graph_custody_v0.h include/phase_cell_snapshot_v1.h include/phase_wide_v0.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(MULTI_GRAPH_OBJECT): native/world/phase_multi_graph_v0.c include/phase_multi_graph_v0.h include/phase_cell_snapshot_v1.h include/phase_wide_v0.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(KERNEL_ARCHIVE): $(ASM_OBJECTS) $(SNAPSHOT_OBJECT)
	$(AR) rcs $@ $^

$(CP01_TEST_BINARY): native/tests/test_cp0_cp1.c $(B_ASM_OBJECT) $(REFERENCE_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CP02_TEST_BINARY): native/tests/test_cp2.c $(INSPECT_ASM_OBJECT) $(REFERENCE_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CP03_TEST_BINARY): native/tests/test_cp3.c $(INSPECT_ASM_OBJECT) $(STEP_ASM_OBJECT) $(REFERENCE_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CP04_TEST_BINARY): native/tests/test_cp4.c $(STEP_ASM_OBJECT) $(REFERENCE_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CP05_TEST_BINARY): native/tests/test_cp5.c $(STEP_ASM_OBJECT) $(REFERENCE_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CP06_TEST_BINARY): native/tests/test_cp6.c $(STEP_ASM_OBJECT) $(SNAPSHOT_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CP07_TEST_BINARY): native/tests/test_cp7.c $(WORLD_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CP08_TEST_BINARY): native/tests/test_cp8.c $(PHASE_WORLD_OBJECT) $(WORLD_OBJECT) $(STEP_ASM_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CP09_TEST_BINARY): native/tests/test_cp9.c $(PHASE_CAUSAL_OBJECT) $(PHASE_WORLD_OBJECT) $(WORLD_OBJECT) $(STEP_ASM_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CP10_TEST_BINARY): native/tests/test_cp10.c $(PHASE_REGION_OBJECT) $(PHASE_WORLD_OBJECT) $(WORLD_OBJECT) $(STEP_ASM_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CP11_TEST_BINARY): native/tests/test_cp11.c $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WIDE_REFERENCE_OBJECT) $(PHASE_WORLD_OBJECT) $(WORLD_OBJECT) $(STEP_ASM_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CP12_TEST_BINARY): native/tests/test_cp12.c $(CELL_SNAPSHOT_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CP13_TEST_BINARY): native/tests/test_cp13.c $(EFFECT_PIPELINE_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CP14_TEST_BINARY): native/tests/test_cp14.c $(COMPLETION_STREAM_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CP15_TEST_BINARY): native/tests/test_cp15.c $(STREAMED_SLICE_OBJECT) $(COMPLETION_STREAM_OBJECT) $(EFFECT_PIPELINE_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CP16_TEST_BINARY): native/tests/test_cp16.c $(TRAVERSAL_OBJECT) $(COMPLETION_STREAM_OBJECT) $(EFFECT_PIPELINE_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CP17_TEST_BINARY): native/tests/test_cp17.c $(RETURN_JOURNEY_OBJECT) $(TRAVERSAL_OBJECT) $(CELL_SNAPSHOT_OBJECT) $(COMPLETION_STREAM_OBJECT) $(EFFECT_PIPELINE_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CP18_TEST_BINARY): native/tests/test_cp18.c $(ROUTE_CUSTODY_OBJECT) $(CELL_SNAPSHOT_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CP19_TEST_BINARY): native/tests/test_cp19.c $(GRAPH_CUSTODY_OBJECT) $(CELL_SNAPSHOT_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CP20_TEST_BINARY): native/tests/test_cp20.c $(MULTI_GRAPH_OBJECT) $(CELL_SNAPSHOT_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CLI_BINARY): native/tools/qbl_cli.c $(ASM_OBJECTS) $(REFERENCE_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(B_BENCH_BINARY): native/tools/qbl_benchmark.c $(B_ASM_OBJECT) $(REFERENCE_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(INSPECT_BENCH_BINARY): native/tools/qbl_inspect_benchmark.c $(INSPECT_ASM_OBJECT) $(REFERENCE_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(STEP_BENCH_BINARY): native/tools/qbl_step_benchmark.c $(STEP_ASM_OBJECT) $(REFERENCE_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(RECORD_BENCH_BINARY): native/tools/qbl_record_benchmark.c $(STEP_ASM_OBJECT) $(REFERENCE_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(ORTHAD_BENCH_BINARY): native/tools/qbl_orthad_benchmark.c $(STEP_ASM_OBJECT) $(REFERENCE_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(SNAPSHOT_BENCH_BINARY): native/tools/qbl_snapshot_benchmark.c $(STEP_ASM_OBJECT) $(SNAPSHOT_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(SNAPSHOT_FIXTURE_BINARY): native/tools/qbl_snapshot_fixture.c $(STEP_ASM_OBJECT) $(SNAPSHOT_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(PHASE_WORLD_BENCH_BINARY): native/tools/phase_world_benchmark.c $(PHASE_WORLD_OBJECT) $(WORLD_OBJECT) $(STEP_ASM_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(PHASE_CAUSAL_BENCH_BINARY): native/tools/phase_causal_benchmark.c $(PHASE_CAUSAL_OBJECT) $(PHASE_WORLD_OBJECT) $(WORLD_OBJECT) $(STEP_ASM_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(PHASE_REGION_BENCH_BINARY): native/tools/phase_region_benchmark.c $(PHASE_REGION_OBJECT) $(PHASE_WORLD_OBJECT) $(WORLD_OBJECT) $(STEP_ASM_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(PHASE_WIDE_BENCH_BINARY): native/tools/phase_wide_benchmark.c $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CELL_SNAPSHOT_BENCH_BINARY): native/tools/phase_cell_snapshot_benchmark.c $(CELL_SNAPSHOT_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(CELL_SNAPSHOT_FIXTURE_BINARY): native/tools/phase_cell_fixture.c $(CELL_SNAPSHOT_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(EFFECT_BENCH_BINARY): native/tools/phase_effect_benchmark.c $(EFFECT_PIPELINE_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(COMPLETION_BENCH_BINARY): native/tools/phase_completion_benchmark.c $(COMPLETION_STREAM_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(SLICE_BENCH_BINARY): native/tools/phase_slice_benchmark.c $(STREAMED_SLICE_OBJECT) $(COMPLETION_STREAM_OBJECT) $(EFFECT_PIPELINE_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(TRAVERSAL_BENCH_BINARY): native/tools/phase_traversal_benchmark.c $(TRAVERSAL_OBJECT) $(COMPLETION_STREAM_OBJECT) $(EFFECT_PIPELINE_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(RETURN_BENCH_BINARY): native/tools/phase_return_benchmark.c $(RETURN_JOURNEY_OBJECT) $(TRAVERSAL_OBJECT) $(CELL_SNAPSHOT_OBJECT) $(COMPLETION_STREAM_OBJECT) $(EFFECT_PIPELINE_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(ROUTE_BENCH_BINARY): native/tools/phase_route_benchmark.c $(ROUTE_CUSTODY_OBJECT) $(CELL_SNAPSHOT_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(GRAPH_BENCH_BINARY): native/tools/phase_graph_benchmark.c $(GRAPH_CUSTODY_OBJECT) $(CELL_SNAPSHOT_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

$(MULTI_GRAPH_BENCH_BINARY): native/tools/phase_multi_graph_benchmark.c $(MULTI_GRAPH_OBJECT) $(CELL_SNAPSHOT_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT)
	$(CC) $(CFLAGS) $^ -o $@

fixture: $(SNAPSHOT_FIXTURE_BINARY) $(CELL_SNAPSHOT_FIXTURE_BINARY)
	@true

audit: $(ASM_OBJECTS)
	./scripts/audit_kernel_object.sh $(B_ASM_OBJECT)
	./scripts/audit_kernel_object.sh $(INSPECT_ASM_OBJECT)
	./scripts/audit_kernel_object.sh $(STEP_ASM_OBJECT)
	./scripts/audit_kernel_object.sh $(WIDE_ASM_OBJECT)

snapshot-audit:
	./scripts/audit_snapshot_schema.sh

world-audit:
	./scripts/audit_world_authority.sh .

local-causality-audit:
	./scripts/audit_local_causality.sh .

hierarchical-causality-audit:
	./scripts/audit_hierarchical_causality.sh .

active-frontier-audit:
	./scripts/audit_active_frontier.sh .

wide-storage-audit:
	./scripts/audit_wide_storage.sh .

cell-persistence-audit:
	./scripts/audit_cell_persistence.sh .

effect-pipeline-audit:
	./scripts/audit_effect_pipeline.sh .

completion-stream-audit:
	./scripts/audit_completion_stream.sh .

streamed-slice-audit:
	./scripts/audit_streamed_slice.sh .

traversal-audit:
	./scripts/audit_zone_traversal.sh .

return-journey-audit:
	./scripts/audit_return_journey.sh .

route-custody-audit:
	./scripts/audit_route_custody.sh .

graph-custody-audit:
	./scripts/audit_graph_custody.sh .

multi-graph-audit:
	./scripts/audit_multi_graph_occupancy.sh .

test: $(CP01_TEST_BINARY) $(CP02_TEST_BINARY) $(CP03_TEST_BINARY) $(CP04_TEST_BINARY) $(CP05_TEST_BINARY) $(CP06_TEST_BINARY) $(CP07_TEST_BINARY) $(CP08_TEST_BINARY) $(CP09_TEST_BINARY) $(CP10_TEST_BINARY) $(CP11_TEST_BINARY) $(CP12_TEST_BINARY) $(CP13_TEST_BINARY) $(CP14_TEST_BINARY) $(CP15_TEST_BINARY) $(CP16_TEST_BINARY) $(CP17_TEST_BINARY) $(CP18_TEST_BINARY) $(CP19_TEST_BINARY) $(CP20_TEST_BINARY)
	$(CP01_TEST_BINARY)
	$(CP02_TEST_BINARY)
	$(CP03_TEST_BINARY)
	$(CP04_TEST_BINARY)
	$(CP05_TEST_BINARY)
	$(CP06_TEST_BINARY)
	$(CP07_TEST_BINARY)
	$(CP08_TEST_BINARY)
	$(CP09_TEST_BINARY)
	$(CP10_TEST_BINARY)
	$(CP11_TEST_BINARY)
	$(CP12_TEST_BINARY)
	$(CP13_TEST_BINARY)
	$(CP14_TEST_BINARY)
	$(CP15_TEST_BINARY)
	$(CP16_TEST_BINARY)
	$(CP17_TEST_BINARY)
	$(CP18_TEST_BINARY)
	$(CP19_TEST_BINARY)
	$(CP20_TEST_BINARY)

check: audit snapshot-audit world-audit local-causality-audit hierarchical-causality-audit active-frontier-audit wide-storage-audit cell-persistence-audit effect-pipeline-audit completion-stream-audit streamed-slice-audit traversal-audit return-journey-audit route-custody-audit graph-custody-audit multi-graph-audit test

cli: $(CLI_BINARY)
	@true

library: $(KERNEL_ARCHIVE)
	@true

benchmark: $(B_BENCH_BINARY) $(INSPECT_BENCH_BINARY) $(STEP_BENCH_BINARY) $(RECORD_BENCH_BINARY) $(ORTHAD_BENCH_BINARY) $(SNAPSHOT_BENCH_BINARY) $(PHASE_WORLD_BENCH_BINARY) $(PHASE_CAUSAL_BENCH_BINARY) $(PHASE_REGION_BENCH_BINARY) $(PHASE_WIDE_BENCH_BINARY) $(CELL_SNAPSHOT_BENCH_BINARY) $(EFFECT_BENCH_BINARY) $(COMPLETION_BENCH_BINARY) $(SLICE_BENCH_BINARY) $(TRAVERSAL_BENCH_BINARY) $(RETURN_BENCH_BINARY) $(ROUTE_BENCH_BINARY) $(GRAPH_BENCH_BINARY) $(MULTI_GRAPH_BENCH_BINARY)
	$(B_BENCH_BINARY)
	$(INSPECT_BENCH_BINARY)
	$(STEP_BENCH_BINARY)
	$(RECORD_BENCH_BINARY)
	$(ORTHAD_BENCH_BINARY)
	$(SNAPSHOT_BENCH_BINARY)
	$(PHASE_WORLD_BENCH_BINARY)
	$(PHASE_CAUSAL_BENCH_BINARY)
	$(PHASE_REGION_BENCH_BINARY)
	$(PHASE_WIDE_BENCH_BINARY)
	$(CELL_SNAPSHOT_BENCH_BINARY)
	$(EFFECT_BENCH_BINARY)
	$(COMPLETION_BENCH_BINARY)
	$(SLICE_BENCH_BINARY)
	$(TRAVERSAL_BENCH_BINARY)
	$(RETURN_BENCH_BINARY)
	$(ROUTE_BENCH_BINARY)
	$(GRAPH_BENCH_BINARY)
	$(MULTI_GRAPH_BENCH_BINARY)

sanitizer: $(ASM_OBJECTS) $(SNAPSHOT_OBJECT) $(REFERENCE_OBJECT) $(WIDE_REFERENCE_OBJECT) $(PHASE_WIDE_OBJECT) $(CELL_SNAPSHOT_OBJECT) $(PHASE_WORLD_OBJECT) $(WORLD_OBJECT) $(EFFECT_PIPELINE_OBJECT) $(COMPLETION_STREAM_OBJECT) $(STREAMED_SLICE_OBJECT) $(TRAVERSAL_OBJECT) $(RETURN_JOURNEY_OBJECT) $(ROUTE_CUSTODY_OBJECT) $(GRAPH_CUSTODY_OBJECT) $(MULTI_GRAPH_OBJECT)
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -Iinclude \
		-fsanitize=address,undefined native/tests/test_cp0_cp1.c \
		$(B_ASM_OBJECT) $(REFERENCE_OBJECT) -o $(BUILD)/test_cp0_cp1_sanitized
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -Iinclude \
		-fsanitize=address,undefined native/tests/test_cp2.c \
		$(INSPECT_ASM_OBJECT) $(REFERENCE_OBJECT) -o $(BUILD)/test_cp2_sanitized
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -Iinclude \
		-fsanitize=address,undefined native/tests/test_cp3.c \
		$(INSPECT_ASM_OBJECT) $(STEP_ASM_OBJECT) $(REFERENCE_OBJECT) \
		-o $(BUILD)/test_cp3_sanitized
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -Iinclude \
		-fsanitize=address,undefined native/tests/test_cp4.c \
		$(STEP_ASM_OBJECT) $(REFERENCE_OBJECT) \
		-o $(BUILD)/test_cp4_sanitized
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -Iinclude \
		-fsanitize=address,undefined native/tests/test_cp5.c \
		$(STEP_ASM_OBJECT) $(REFERENCE_OBJECT) \
		-o $(BUILD)/test_cp5_sanitized
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -Iinclude \
		-fsanitize=address,undefined native/tests/test_cp6.c \
		$(STEP_ASM_OBJECT) $(SNAPSHOT_OBJECT) \
		-o $(BUILD)/test_cp6_sanitized
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -Iinclude \
		-fsanitize=address,undefined native/tests/test_cp7.c \
		$(WORLD_OBJECT) -o $(BUILD)/test_cp7_sanitized
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -Iinclude \
		-fsanitize=address,undefined native/tests/test_cp8.c \
		$(PHASE_WORLD_OBJECT) $(WORLD_OBJECT) $(STEP_ASM_OBJECT) \
		-o $(BUILD)/test_cp8_sanitized
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -Iinclude \
		-fsanitize=address,undefined native/tests/test_cp9.c \
		$(PHASE_CAUSAL_OBJECT) $(PHASE_WORLD_OBJECT) $(WORLD_OBJECT) $(STEP_ASM_OBJECT) \
		-o $(BUILD)/test_cp9_sanitized
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -Iinclude \
		-fsanitize=address,undefined native/tests/test_cp10.c \
		$(PHASE_REGION_OBJECT) $(PHASE_WORLD_OBJECT) $(WORLD_OBJECT) $(STEP_ASM_OBJECT) \
		-o $(BUILD)/test_cp10_sanitized
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -Iinclude \
		-fsanitize=address,undefined native/tests/test_cp11.c \
		$(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WIDE_REFERENCE_OBJECT) $(PHASE_WORLD_OBJECT) $(WORLD_OBJECT) $(STEP_ASM_OBJECT) \
		-o $(BUILD)/test_cp11_sanitized
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -Iinclude \
		-fsanitize=address,undefined native/tests/test_cp12.c \
		$(CELL_SNAPSHOT_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT) \
		-o $(BUILD)/test_cp12_sanitized
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -Iinclude \
		-fsanitize=address,undefined native/tests/test_cp13.c \
		$(EFFECT_PIPELINE_OBJECT) -o $(BUILD)/test_cp13_sanitized
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -Iinclude \
		-fsanitize=address,undefined native/tests/test_cp14.c \
		$(COMPLETION_STREAM_OBJECT) -o $(BUILD)/test_cp14_sanitized
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -Iinclude \
		-fsanitize=address,undefined native/tests/test_cp15.c \
		$(STREAMED_SLICE_OBJECT) $(COMPLETION_STREAM_OBJECT) $(EFFECT_PIPELINE_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT) \
		-o $(BUILD)/test_cp15_sanitized
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -Iinclude \
		-fsanitize=address,undefined native/tests/test_cp16.c \
		$(TRAVERSAL_OBJECT) $(COMPLETION_STREAM_OBJECT) $(EFFECT_PIPELINE_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT) \
		-o $(BUILD)/test_cp16_sanitized
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -Iinclude \
		-fsanitize=address,undefined native/tests/test_cp17.c \
		$(RETURN_JOURNEY_OBJECT) $(TRAVERSAL_OBJECT) $(CELL_SNAPSHOT_OBJECT) $(COMPLETION_STREAM_OBJECT) $(EFFECT_PIPELINE_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT) \
		-o $(BUILD)/test_cp17_sanitized
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -Iinclude \
		-fsanitize=address,undefined native/tests/test_cp18.c \
		$(ROUTE_CUSTODY_OBJECT) $(CELL_SNAPSHOT_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT) \
		-o $(BUILD)/test_cp18_sanitized
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -Iinclude \
		-fsanitize=address,undefined native/tests/test_cp19.c \
		$(GRAPH_CUSTODY_OBJECT) $(CELL_SNAPSHOT_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT) \
		-o $(BUILD)/test_cp19_sanitized
	$(CC) -std=c11 -O1 -g -Wall -Wextra -Werror -Iinclude \
		-fsanitize=address,undefined native/tests/test_cp20.c \
		$(MULTI_GRAPH_OBJECT) $(CELL_SNAPSHOT_OBJECT) $(PHASE_WIDE_OBJECT) $(WIDE_ASM_OBJECT) $(WORLD_OBJECT) \
		-o $(BUILD)/test_cp20_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp0_cp1_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp2_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp3_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp4_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp5_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp6_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp7_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp8_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp9_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp10_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp11_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp12_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp13_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp14_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp15_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp16_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp17_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp18_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp19_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp20_sanitized

analyze: | $(BUILD)
	$(CC) -std=c11 -O0 -Wall -Wextra -Werror -pedantic -fanalyzer -Iinclude \
		-c native/persistence/qbl_snapshot.c -o $(BUILD)/qbl_snapshot_analyzed.o
	$(CC) -std=c11 -O0 -Wall -Wextra -Werror -pedantic -fanalyzer -Iinclude \
		-c native/tests/test_cp6.c -o $(BUILD)/test_cp6_analyzed.o
	$(CC) -std=c11 -O0 -Wall -Wextra -Werror -pedantic -fanalyzer -Iinclude \
		-c native/world/world_core_v0.c -o $(BUILD)/world_core_v0_analyzed.o
	$(CC) -std=c11 -O0 -Wall -Wextra -Werror -pedantic -fanalyzer -Iinclude \
		-c native/world/phase_world_cell_v0.c -o $(BUILD)/phase_world_cell_v0_analyzed.o
	$(CC) -std=c11 -O0 -Wall -Wextra -Werror -pedantic -fanalyzer -Iinclude \
		-c native/world/phase_causal_pair_v0.c -o $(BUILD)/phase_causal_pair_v0_analyzed.o
	$(CC) -std=c11 -O0 -Wall -Wextra -Werror -pedantic -fanalyzer -Iinclude \
		-c native/world/phase_causal_region_v0.c -o $(BUILD)/phase_causal_region_v0_analyzed.o
	$(CC) -std=c11 -O0 -Wall -Wextra -Werror -pedantic -fanalyzer -Iinclude \
		-c native/world/phase_wide_v0.c -o $(BUILD)/phase_wide_v0_analyzed.o
	$(CC) -std=c11 -O0 -Wall -Wextra -Werror -pedantic -fanalyzer -Iinclude \
		-c native/persistence/phase_cell_snapshot_v1.c -o $(BUILD)/phase_cell_snapshot_v1_analyzed.o
	$(CC) -std=c11 -O0 -Wall -Wextra -Werror -pedantic -fanalyzer -Iinclude \
		-c native/world/phase_effect_pipeline_v0.c -o $(BUILD)/phase_effect_pipeline_v0_analyzed.o
	$(CC) -std=c11 -O0 -Wall -Wextra -Werror -pedantic -fanalyzer -Iinclude \
		-c native/world/phase_completion_stream_v0.c -o $(BUILD)/phase_completion_stream_v0_analyzed.o
	$(CC) -std=c11 -O0 -Wall -Wextra -Werror -pedantic -fanalyzer -Iinclude \
		-c native/world/phase_streamed_slice_v0.c -o $(BUILD)/phase_streamed_slice_v0_analyzed.o
	$(CC) -std=c11 -O0 -Wall -Wextra -Werror -pedantic -fanalyzer -Iinclude \
		-c native/world/phase_zone_traversal_v0.c -o $(BUILD)/phase_zone_traversal_v0_analyzed.o
	$(CC) -std=c11 -O0 -Wall -Wextra -Werror -pedantic -fanalyzer -Iinclude \
		-c native/world/phase_return_journey_v0.c -o $(BUILD)/phase_return_journey_v0_analyzed.o
	$(CC) -std=c11 -O0 -Wall -Wextra -Werror -pedantic -fanalyzer -Iinclude \
		-c native/world/phase_route_custody_v0.c -o $(BUILD)/phase_route_custody_v0_analyzed.o
	$(CC) -std=c11 -O0 -Wall -Wextra -Werror -pedantic -fanalyzer -Iinclude \
		-c native/world/phase_graph_custody_v0.c -o $(BUILD)/phase_graph_custody_v0_analyzed.o
	$(CC) -std=c11 -O0 -Wall -Wextra -Werror -pedantic -fanalyzer -Iinclude \
		-c native/world/phase_multi_graph_v0.c -o $(BUILD)/phase_multi_graph_v0_analyzed.o

clean:
	rm -rf $(BUILD)
