CC ?= cc
AR ?= ar
ASAN_OPTIONS ?= detect_leaks=1
BUILD := build
CFLAGS := -std=c11 -O3 -Wall -Wextra -Werror -pedantic -Iinclude
ASMFLAGS := -c -fPIC

B_ASM_OBJECT := $(BUILD)/qbl_b_u64.o
INSPECT_ASM_OBJECT := $(BUILD)/qbl_inspect_u64.o
STEP_ASM_OBJECT := $(BUILD)/qbl_step_u64.o
ASM_OBJECTS := $(B_ASM_OBJECT) $(INSPECT_ASM_OBJECT) $(STEP_ASM_OBJECT)
REFERENCE_OBJECT := $(BUILD)/qbl_reference.o
KERNEL_ARCHIVE := $(BUILD)/libqbl_kernel.a
CP01_TEST_BINARY := $(BUILD)/test_cp0_cp1
CP02_TEST_BINARY := $(BUILD)/test_cp2
CP03_TEST_BINARY := $(BUILD)/test_cp3
CP04_TEST_BINARY := $(BUILD)/test_cp4
CP05_TEST_BINARY := $(BUILD)/test_cp5
CLI_BINARY := $(BUILD)/qbl-cli
B_BENCH_BINARY := $(BUILD)/qbl-benchmark
INSPECT_BENCH_BINARY := $(BUILD)/qbl-inspect-benchmark
STEP_BENCH_BINARY := $(BUILD)/qbl-step-benchmark
RECORD_BENCH_BINARY := $(BUILD)/qbl-record-benchmark
ORTHAD_BENCH_BINARY := $(BUILD)/qbl-orthad-benchmark

.PHONY: all check test audit cli benchmark library sanitizer clean

all: check cli library benchmark

$(BUILD):
	mkdir -p $(BUILD)

$(B_ASM_OBJECT): asm/x86_64/qbl_b_u64.S | $(BUILD)
	$(CC) $(ASMFLAGS) $< -o $@

$(INSPECT_ASM_OBJECT): asm/x86_64/qbl_inspect_u64.S | $(BUILD)
	$(CC) $(ASMFLAGS) $< -o $@

$(STEP_ASM_OBJECT): asm/x86_64/qbl_step_u64.S | $(BUILD)
	$(CC) $(ASMFLAGS) $< -o $@

$(REFERENCE_OBJECT): native/reference/qbl_reference.c include/qbl_abi.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(KERNEL_ARCHIVE): $(ASM_OBJECTS)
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

audit: $(ASM_OBJECTS)
	./scripts/audit_kernel_object.sh $(B_ASM_OBJECT)
	./scripts/audit_kernel_object.sh $(INSPECT_ASM_OBJECT)
	./scripts/audit_kernel_object.sh $(STEP_ASM_OBJECT)

test: $(CP01_TEST_BINARY) $(CP02_TEST_BINARY) $(CP03_TEST_BINARY) $(CP04_TEST_BINARY) $(CP05_TEST_BINARY)
	$(CP01_TEST_BINARY)
	$(CP02_TEST_BINARY)
	$(CP03_TEST_BINARY)
	$(CP04_TEST_BINARY)
	$(CP05_TEST_BINARY)

check: audit test

cli: $(CLI_BINARY)
	@true

library: $(KERNEL_ARCHIVE)
	@true

benchmark: $(B_BENCH_BINARY) $(INSPECT_BENCH_BINARY) $(STEP_BENCH_BINARY) $(RECORD_BENCH_BINARY) $(ORTHAD_BENCH_BINARY)
	$(B_BENCH_BINARY)
	$(INSPECT_BENCH_BINARY)
	$(STEP_BENCH_BINARY)
	$(RECORD_BENCH_BINARY)
	$(ORTHAD_BENCH_BINARY)

sanitizer: $(ASM_OBJECTS) $(REFERENCE_OBJECT)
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
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp0_cp1_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp2_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp3_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp4_sanitized
	ASAN_OPTIONS=$(ASAN_OPTIONS) $(BUILD)/test_cp5_sanitized

clean:
	rm -rf $(BUILD)
