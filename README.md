![Cortex Banner](/assets/cortex-banner.png)

# QBL Engine CP0–CP11

This repository contains the accepted CP0–CP10 stack and CP11's fixed-width
exhaustion / wide retained-storage path.

## Current architecture

```text
admitted local work
    -> local X_t autonomously selects B > Q > L
    -> fixed u64 assembly fast path while representable
    -> caller-provisioned multi-limb assembly path when required
    -> mutate retained local Orthad product state
    -> validate local or regional world transaction
    -> publish everything or nothing
```

There is no global simulation tick, no external primitive dispatcher, no
assembly allocation, and no permanent primitive-word dependency.

## CP11 result

The wide profile provides:

- four 64-bit limbs for each pair coordinate;
- eight 64-bit limbs for exact pair products;
- deterministic non-authoritative limb-demand receipts;
- allocation-free x86-64 assembly primitive selection and mutation;
- exact retry of the same admitted cause after provisioning;
- wide retained active-axis products;
- regional rollback when any participant needs more limbs;
- explicit fixed-profile exhaustion rather than silent truncation.

The canonical identity run requests pair-limb growth at transitions 155, 313,
and 469. The four-limb profile reaches explicit exhaustion at transition 624.
These are machine-profile boundaries, not mathematical halt conditions.

## Build and test

```bash
make clean
make check
make sanitizer
make analyze
make benchmark
cargo test --workspace
cargo run -p phase-wide-cli -- corridor
```

There are no crates.io dependencies.

## Mathematical boundary

The implemented Orthad component remains the recovered local active-axis
kernel. CP11 widens its exact arithmetic carrier only. It does not invent the
still-underived primary pairing, opposed chart matrices, or directed transfer
recurrences.
