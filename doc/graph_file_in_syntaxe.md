## Graph Input File Specification

The graph loader expects files that mirror the standard input format. Each file must provide a header line, one line of vertex identifiers, and one line of edge declarations, in that order.

### Header Line
- Layout: `<vertex_count> <edge_count> <graph_type>`
- `graph_type` values: `0` for undirected graphs, `1` for directed graphs.

Examples:
```
10 11 0  # 10 vertices, 11 edges, undirected
5 3 1    # 5 vertices, 3 edges, directed
```

### Vertex Identifiers
Supply exactly `<vertex_count>` identifiers on the second line. Each identifier must:
- Start with an alphabetic character (`A-Z` or `a-z`).
- Continue with alphanumeric characters only (`A-Z`, `a-z`, `0-9`).
- Contain no more than 16 characters.

Valid examples: `alpha`, `a123`, `node01`, `GraphVertex9`  
Invalid examples: `1alpha` (starts with digit), `alpha*` (invalid symbol), `alpha-beta` (invalid symbol), `averyveryverylongname` (exceeds 16 characters).

### Edge Declarations
List exactly `<edge_count>` edges on the third line. Each edge must follow:
```
<vertex> <connector> <vertex>
```

Connectors differ by graph type.

#### Directed Graphs (`graph_type = 1`)
- `->` indicates a single edge from the left vertex to the right vertex.
- `<-` indicates a single edge from the right vertex to the left vertex.
- `<->` expands to two edges, one in each direction.

Valid examples:
```
a -> b
a <- b
a <-> b
alpha <- beta
```

Invalid examples:
```
a <> b    # unknown connector
a <-      # missing vertex name
<- b a    # connector order is incorrect
alpha beta <-  # misplaced connector
123        # missing connector and vertex
```

#### Undirected Graphs (`graph_type = 0`)
Use only the `-` connector:
```
<vertex> - <vertex>
```

### Additional Requirements
- Every vertex referenced in the edge list must appear in the vertex identifier line.
- The loader supports one graph per file; repeat the structure above for each distinct graph input you provide to the system.
