# Research findings

## V22D002 — CURRENT-CANON RESULT

The exact native runner completed 1,000,000,000 primitive ticks:

```text
B = 590234483
Q = 409765491
L = 26
B+Q+L = 1000000000
threshold interval ambiguities = 0
```

It reached Domain `A=26` at local position `k=7112339` and global position `j=409765518`.

## V22D003 — CURRENT-CANON RESULT

The accepted exact source and the compact deep runner agree on every primitive and custody coordinate for the first 10,000 ticks. The first two `L` events remain ticks 15 and 45. Tick 64 is `B`.

## V22D004 — CURRENT-CANON RESULT

At tick 1,000,000,000, the exact retained multilayer state has:

```text
points = 590234537
within-layer strict edges = 56117160690039612
directed cross-layer placements = 236142486697290608
total relation entries = 292259647387330220
```

The computed identity

```text
total relation entries
= within-layer strict edges + directed cross-layer placements
```

has residual zero. Each chart and each directed transfer has one exact point-map entry per retained point.

## V22D005 — CURRENT-CANON RESULT

The first 10,000 boundary carries generated from the canonical QBL return recurrence have alphabet `(7, 8, 9)` and SHA-256:

```text
fc5513fc2a00f50e6862b16ed8f628d4c2a2723f85116181ee5161cc1070b46a
```

Frequencies:

```text
7: 2637
8: 5042
9: 2321
```

All 10,001 threshold ceilings were unique under outward-rounded interval arithmetic. The smallest certified boundary margin was `0.00019457731565301189272276750182523211879459612513914504448381041669763112452465241` at `A=1417`.

## V22D006 — CURRENT-CANON RESULT

This one finite canonical itinerary realizes every word in the full affine language through length 7:

```text
p(1..7) = 3, 7, 15, 31, 63, 127, 255
```

At length 8 the 10,000-letter prefix contains 507 of 511 affine words. This is a finite-prefix result. It does not claim equality of the infinite canonical orbit language and the full affine language.

## V22D008 — CONDITIONAL DOWNSTREAM

External primality testing of the internally generated per-domain counts through `A=1000` finds:

```text
Q_A prime events: 25
B_A prime events: 10
simultaneous events: A=17 only
Q_17 = 786431
B_17 = 1132793
```

The primality classification is downstream observation and does not feed back into the recurrence.
