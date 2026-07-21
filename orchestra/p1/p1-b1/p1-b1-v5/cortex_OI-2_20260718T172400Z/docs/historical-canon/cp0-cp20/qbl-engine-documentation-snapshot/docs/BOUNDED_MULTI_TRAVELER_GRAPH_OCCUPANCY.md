# Bounded multi-traveler graph occupancy

CP20 separates three notions that must not be collapsed:

```text
traveler occupancy
claim ownership
pair-local simulation publication
```

## Traveler occupancy

A stable traveler identity owns one traveler slot and one zone-local actor at its
current node. The node occupancy mask is authoritative graph custody. Multiple
travelers may occupy the same node.

## Claim ownership

A handoff request names a stable traveler, explicit destination, exact source and
destination local versions, and source/destination cause sequences. Claim admission
canonicalizes the bounded request set by:

```text
edge key
-> traveler key
-> request key
```

The first valid request owns its edge and both participating nodes. Later requests
for the same edge lose deterministically. Later requests touching either claimed
node also lose. Disjoint claims may coexist.

Claim ownership does not advance QBL or mutate the world.

## Pair-local publication

Publishing a claim performs one staged transaction:

```text
verify retained claim and both versions
-> source cell autonomously applies one QBL primitive and despawns the actor
-> destination cell autonomously applies one QBL primitive and spawns the actor
-> update traveler node and occupancy masks
-> release node/edge claims
-> publish everything or nothing
```

A provisioning failure preserves the claim and both cells. The same claim is retried
without duplicated Phase or world mutation.

## Non-authority boundaries

The claim set is not a clock, scheduler, pathfinder, primitive queue, or gameplay
policy engine. It records only explicitly admitted contention over a bounded active
frontier.
