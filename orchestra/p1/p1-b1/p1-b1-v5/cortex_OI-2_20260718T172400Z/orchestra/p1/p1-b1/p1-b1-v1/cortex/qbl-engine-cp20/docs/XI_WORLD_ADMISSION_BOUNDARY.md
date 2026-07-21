# Xi/QBL World-Admission Boundary

## Derived and executable

The primitive custody state autonomously selects exactly one `B`, `Q`, or `L`. The selected letter mutates custody and the recovered local Orthad in the same atomic primitive tick, then the letter is discarded.

## Not established by CP7

CP7 does not establish:

- what world cause requests or admits a primitive transition;
- whether every admitted world transition contains a primitive transition;
- which Orthad changes open which world intents;
- how the completed opposed lens matrices and directed transfers enter world storage through the versioned integration contract.

## Enforcement

The world crate has no dependency on `qbl-kernel` and contains no call to any primitive-step symbol.

```text
WorldCore -> no QBL selection authority
QBL kernel -> no direct WorldCore mutation authority
```

The integration coupling must be an explicit atomic transaction that either commits both complete states or neither. It may not be driven by frame rate, service rate, an arbitrary counter, or a fixed 4/64 cadence.
