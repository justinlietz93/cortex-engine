# Packed Primitive-Word Custody Contract

## Status

Checkpoint CP4 executable contract.

## Purpose

The exact ordered primitive word `W` is retained state. Operation counts, a rolling hash, a displayed host trace, or reconstructed scheduling metadata cannot replace it.

CP4 therefore extends the fixed-width custody state with caller-owned packed storage and makes one primitive transition plus one word append a single function-level transaction.

## Encoding

Each primitive occupies two bits:

| Bits | Meaning |
|---:|---|
| `00` | unused slot |
| `01` | `B` |
| `10` | `Q` |
| `11` | `L` |

Four primitives are packed into each byte. Primitive index `n` is stored at:

```text
byte_index = n >> 2
shift      = 2 * (n & 3)
```

The first primitive occupies bits `1:0`. Unused slots remain zero.

## Retained ABI

```c
typedef struct qbl_retained_state_u64 {
    uint64_t u;
    uint64_t v;
    uint64_t domain;
    uint64_t local_position;
    uint64_t quarter_turns;
    uint8_t *word_bytes;
    uint64_t word_capacity;
    uint64_t word_length;
} qbl_retained_state_u64;
```

`word_capacity` and `word_length` are measured in primitives, not bytes.

The word buffer is externally provisioned. The assembly kernel never allocates or grows it.

## Transition

```c
uint32_t qbl_step_record_u64(
    qbl_retained_state_u64 *state,
    qbl_transition_u64 *transition
);
```

The function performs this order:

```text
1. Validate pointers and word metadata.
2. Require word_length < word_capacity.
3. Require state, receipt, and live target storage to be disjoint.
4. Require the target two-bit slot to be 00.
5. Copy custody coordinates into stack-local temporary state.
6. Derive and execute exactly one B/Q/L transition in assembly.
7. Encode the selected primitive into the staged target slot.
8. Commit the word byte, custody coordinates, word length, and receipt.
```

No primitive is supplied by the caller. The appended code is the primitive selected by the same `B > Q > L` transition that mutates the custody state.

## Function-level atomicity

Every nonzero status leaves these unchanged:

```text
state.u
state.v
state.domain
state.local_position
state.quarter_turns
state.word_length
all word bytes
transition receipt
```

The contract is function-level transactional behavior under ordinary process execution. Crash-consistent persistence across multiple memory locations belongs to the later persistence checkpoint.

## Word errors

```text
QBL_STATUS_WORD_FULL
    word_length == word_capacity

QBL_STATUS_INVALID_WORD
    null word pointer;
    word_length > word_capacity;
    target slot is already nonzero;
    decoder encounters 00 in the live prefix;
    decoder index is outside word_length.
```

The kernel does not overwrite a dirty slot. This detects stale-length, accidental reuse, and several forms of buffer corruption at the append boundary.

## Canonical fixtures

First domain:

```text
word       BQQBBBQBQBBQBBL
length     15
packed     69 65 96 35
```

First 64 transitions:

```text
packed     69 65 96 75 66 99 65 66 99 65 56 9b 65 96 59 66
L indices  15, 45
step 64    B
```

## Replay validation

A retained word can be validated from a declared origin by repeatedly:

```text
decode next recorded primitive
derive next primitive from current custody state
require equality
execute the derived transition
```

Any mismatch is history corruption, an incompatible origin, or semantic-version mismatch. The word is never used to select the next primitive during live evolution.

## Exclusions

CP4 does not:

- use the word as an external operator program;
- infer the primitive from a clock or word index;
- compress the word into counts;
- validate an arbitrary word against an arbitrary unknown origin;
- provide durable disk transactionality;
- grow the word buffer;
- implement the Orthad recurrence.
