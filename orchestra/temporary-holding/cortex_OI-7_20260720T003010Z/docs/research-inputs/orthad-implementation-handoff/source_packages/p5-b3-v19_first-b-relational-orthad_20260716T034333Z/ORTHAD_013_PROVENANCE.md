
# ORTHAD-013 Provenance

```text
Lawful prior retained state:
    X0 with q=(1,1)
    actual D0={0,1}
    actual prior relation 0<1
    plus chart fixed by pole orientation
    minus chart fixed by reversed pole orientation
    both transfers derived as chart-change composites

+ exact internally selected primitive:
    B

+ internally derived relation update:
    m=(0+1)/(1+1)=1/2
    D1=D0 union {m}
    order1=order0 union {0<m, m<1}
    chart extensions fixed by endpoint orientation and betweenness
    transfers recomputed as chart-change composites

-> next retained state:
    X1 with q=(1,2)
    P1: 0<1/2<1 with old relation retained
    updated plus chart
    updated minus chart
    updated plus-to-minus transfer
    updated minus-to-plus transfer
```

The recurrence reads and retains the actual prior relation. It rejects an
invalid prior relation instead of rebuilding the expected result from
primitive metadata.
