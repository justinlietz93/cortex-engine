
# Negative Controls

## Corrupted prior relation

Remove the retained relation `0<1` while keeping the primitive coordinates
unchanged. The first-B implementation rejects the state. It does not infer
and restore `0<1` from `q=(1,1)`.

## Wrong new determination

The denominator-two candidates in `[0,1]` are `0`, `1/2`, and `1`. Only
`1/2` is strictly interior. Any other candidate fails the higher-resolution
and betweenness tests.

## Quarter-turn control

After deriving the two-point chart incidence presentations, the source-derived
order-two pole exchange conjugates the plus order relation to the minus order
relation with exact residual zero.

The rejected quarter-turn candidate produces squared Frobenius residual four
on the same coupled chart relation.
