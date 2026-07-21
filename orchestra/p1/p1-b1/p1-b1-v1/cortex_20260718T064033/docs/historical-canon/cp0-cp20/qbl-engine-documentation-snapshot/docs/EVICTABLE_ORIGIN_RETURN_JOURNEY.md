# Evictable origin and return journey

A large streamed world cannot keep every retained local cell in resident memory.
CP17 distinguishes authoritative state from residency:

```text
authoritative local state
    = exact wordless Phase/world snapshot or resident decoded cell

resident memory
    = one current materialization of that state
```

Eviction is lawful only after an exact CP12 snapshot succeeds. The resident cell
is then removed without advancing simulation. Restoration decodes into a staged
candidate and verifies the stored zone, local commit, Phase fingerprint, and
world fingerprint before publication.

The destination remains independently active during origin eviction. Its local
commit ID may advance without changing the retained origin snapshot. A return
requires an explicit cause after restoration. Snapshot availability alone has no
simulation mutation authority.

The return transaction is all-or-none:

```text
active destination despawn
+ restored origin spawn
+ two autonomous Phase/Orthad mutations
+ one return receipt
```

Any provisioning or world failure discards the staged transaction. Caller
provisioning changes storage capacity only, so the same return cause can be
retried without duplicated simulation mutation.
