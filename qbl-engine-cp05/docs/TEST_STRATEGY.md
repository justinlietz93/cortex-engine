# Test strategy

## Rule

Every checkpoint remains executable and all earlier checkpoint suites remain mandatory. Later work refines the accepted engine; it does not replace prior evidence.

## Layers

### ABI tests

C static assertions and assembly probe functions verify every size, alignment, and offset used across the boundary.

### Differential tests

Assembly functions are compared against independent reference implementations on exhaustive bounded surfaces and deterministic generated states.

CP4 compares:

```text
status
custody coordinates
word metadata
all packed bytes
transition receipt
```

### Golden traces

The smallest canonical fixtures are frozen:

```text
first domain: BQQBBBQBQBBQBBL
packed:       69659635
```

The 64-prefix fixture remains a contamination control, not a cadence.

### Failure atomicity

Before a call, state, receipt, and word bytes are copied or filled with sentinels. Every error path must return with all bytes unchanged.

CP4 explicitly attacks:

- full word capacity;
- `word_length > word_capacity`;
- null word pointer;
- dirty target slot;
- invalid pair;
- quarter-turn overflow;
- pair-width exhaustion;
- invalid domain and local position.

### Replay tests

A declared origin is stepped autonomously. Each generated primitive must equal the decoded retained word primitive. The word never drives selection.

### Negative controls

Plausible wrong implementations must fail:

- treating `00` as `B`;
- overwriting a dirty slot;
- incrementing word length before a failed transition;
- appending after a full buffer;
- reducing the word to counts;
- forcing `L` at transition 64;
- using the recorded word as the live scheduler.

### Toolchain checks

- GCC;
- Clang;
- AddressSanitizer;
- UndefinedBehaviorSanitizer;
- GCC static analyzer;
- object symbol/call/syscall audit.

### Performance checks

Each checkpoint records isolated costs without promoting them to whole-engine claims. CP4 measures recorded B/Q/L calls separately.

## Future gates

CP5 must prove retry idempotence: a capacity failure followed by successful provisioning and retry must emit exactly one primitive and append exactly one word code.
