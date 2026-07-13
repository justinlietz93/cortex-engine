# CP11 checkpoint report

Status: native implementation validated; Rust target validation pending.

Validated on the packaging host:

- CP0–CP11 GCC optimized regressions;
- CP0–CP11 GCC ASan/UBSan/leak checks;
- Clang optimized regressions;
- GCC static analyzer;
- assembly object audit;
- wide-storage authority audit;
- 623-transition assembly/reference differential run;
- deterministic growth demands at 155, 313, and 469;
- explicit four-limb exhaustion at 624;
- exact u64-to-wide retry;
- regional provisioning rollback.

Packaging-host wide local-cell benchmark:

```text
1.857 microseconds per wide local commit
538,483 wide local commits per second
```

This benchmark includes Phase mutation, wide product handling, Orthad mutation,
world transaction, and diagnostic fingerprints.
