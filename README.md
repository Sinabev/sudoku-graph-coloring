# Sudoku Solver — Graph Coloring in C++

**C++17 · Graph Theory · Data Structures · Recursive Backtracking**

A command-line Sudoku solver that models the puzzle as a graph-coloring problem. Instead of implementing separate search rules for rows, columns and boxes, the solver translates all three constraints into a single graph representation and solves the resulting coloring problem through recursive backtracking.

The project implements its own templated doubly linked list, iterator interfaces, adjacency-list graph and vertex classes. It brings together algorithm design, object-oriented programming and dynamic memory management in a complete C++ application, without relying on a third-party graph or Sudoku-solving library.

Developed for **EE441 — Data Structures**, Department of Electrical and Electronics Engineering, Middle East Technical University (METU).

| Vertices | Undirected edges | Allowed colors |
| :---: | :---: | :---: |
| **81** | **810** | **9** |

**Build, solve and verify:** `make` → `./sudoku data/example.txt` → `make test`

## Solving a puzzle

The program accepts a 9 × 9 grid of integers, with `0` representing an empty cell. The following example illustrates how the initial clues are preserved while the remaining cells are assigned valid digits.

```text
Input                              Computed solution
+-------+-------+-------+          +-------+-------+-------+
| 5 3 . | . 7 . | . . . |          | 5 3 4 | 6 7 8 | 9 1 2 |
| 6 . . | 1 9 5 | . . . |          | 6 7 2 | 1 9 5 | 3 4 8 |
| . 9 8 | . . . | . 6 . |          | 1 9 8 | 3 4 2 | 5 6 7 |
+-------+-------+-------+          +-------+-------+-------+
| 8 . . | . 6 . | . . 3 |          | 8 5 9 | 7 6 1 | 4 2 3 |
| 4 . . | 8 . 3 | . . 1 |   --->   | 4 2 6 | 8 5 3 | 7 9 1 |
| 7 . . | . 2 . | . . 6 |          | 7 1 3 | 9 2 4 | 8 5 6 |
+-------+-------+-------+          +-------+-------+-------+
| . 6 . | . . . | 2 8 . |          | 9 6 1 | 5 3 7 | 2 8 4 |
| . . . | 4 1 9 | . . 5 |          | 2 8 7 | 4 1 9 | 6 3 5 |
| . . . | . 8 . | . 7 9 |          | 3 4 5 | 2 8 6 | 1 7 9 |
+-------+-------+-------+          +-------+-------+-------+
```

The solution above is the result of running the program on `data/example.txt`, formatted with separators for readability. The command-line program prints the nine solved rows as space-separated numbers.

## From Sudoku to a constraint graph

Sudoku requires every row, column and 3 × 3 subgrid to contain each digit from 1 to 9 exactly once. These restrictions can be expressed using an undirected graph $G=(V,E)$, where every cell corresponds to one vertex and every edge represents a pair of cells that must have different values.

| Graph property | Sudoku interpretation |
| --- | --- |
| 81 vertices | One vertex per cell |
| 20 neighbors per vertex | Cells sharing a row, column or box |
| 810 undirected edges | Unique pairwise constraints |
| 9 available colors | Digits 1–9 |
| Color 0 | Unassigned cell |

For zero-based row and column coordinates, the vertex identifier is $9r+c+1$. Two distinct cells $(r_1,c_1)$ and $(r_2,c_2)$ are connected if they share a row, a column, or both the same integer-divided row group and column group (division by three).

Each cell has eight row neighbors, eight column neighbors and four additional box neighbors. Since each undirected edge is counted at both endpoints, the total is $81\times20/2=810$.

The graph therefore captures all Sudoku constraints before the search begins. A proper coloring with the nine allowed colors is a valid solution to the puzzle.

## Implementation

```mermaid
flowchart TD
    A[Puzzle text file] --> B[Parse and validate 81 clues]
    C[Construct Sudoku graph] --> B
    B --> D[Recursive graph coloring]
    D --> E{Unassigned vertex?}
    E -->|Yes| F[Try colors 1 through 9]
    F --> G{Neighbor conflict?}
    G -->|Yes| F
    G -->|No| H[Assign color and recurse]
    H --> E
    F -->|Candidates exhausted| I[Backtrack]
    I -->|Earlier assignment available| F
    I -->|Search exhausted| J[Report no solution]
    E -->|No| K[Print solved board]
```

### Custom linked list

`List<T>` is a doubly linked list that provides the storage layer for the graph. Every node contains a value, a previous-node pointer and a next-node pointer. The container maintains head and tail pointers together with its current size.

The implementation supports insertion and removal at both ends, insertion before a specified iterator, and removal at an iterator position. These operations take constant time when the relevant position is already known. Traversal uses separate mutable and const iterator types with dereference, increment and comparison operators. Invalid operations such as removing an element from an empty list or dereferencing the end iterator raise exceptions.

The list also implements copy and move constructors, copy and move assignment, and destruction. Copying allocates independent list nodes; moving transfers node ownership and leaves the source empty. These ownership rules are important because the graph stores pointers to dynamically allocated vertices.

### Graph representation and ownership

`Graph` stores its vertices in a `List<Vertex*>`. Each vertex contains a unique identifier, its current color and a list of neighboring vertex pointers. Connections are bidirectional, and the neighbor insertion routine avoids duplicate edges and self-connections.

The graph owns its vertices; adjacency lists reference those vertices without owning them. Graph destruction releases the vertices, while the list destructors release their own nodes. A graph copy creates new vertex objects and rebuilds the adjacency relationships using their identifiers, rather than retaining pointers into the original graph. Move operations transfer the vertex collection.

The graph class provides vertex lookup, edge creation and a general coloring routine. Its default color limit is the maximum vertex degree plus one. The `Sudoku` class uses private inheritance to reuse this functionality while exposing a puzzle-specific interface. It overrides the color limit to nine.

### Recursive backtracking

The search visits vertices in their insertion order. Nonzero vertices are skipped because they already have assigned colors. For an empty vertex, the algorithm tries the available colors in ascending order, rejecting any candidate that is already used by a neighboring vertex.

```text
color(vertex):
    if vertex is past the end:
        return true

    if vertex already has a color:
        return color(next_vertex)

    for candidate from 1 to max_color:
        if candidate does not conflict with neighbors:
            assign candidate
            if color(next_vertex):
                return true
            reset vertex to 0

    return false
```

Resetting the current vertex after an unsuccessful recursive call is what allows the search to explore a different assignment without retaining invalid state. The original clues are never reset by the search. If every possible continuation fails, the algorithm reports that no solution exists.

The solver returns the first valid coloring it finds; it does not enumerate every solution or determine whether the puzzle has a unique solution.

### Input validation

The parser requires exactly 81 whitespace-separated integers in the range 0–9. Before solving, it checks that the supplied nonzero clues do not conflict with each other. Missing files, malformed input, extra values and inconsistent clues are reported as input errors. A syntactically valid puzzle with no possible completion is handled separately by the search algorithm.

## Build and run

Requirements: a C++17 compiler (such as GCC), GNU Make, and Python 3 for the automated puzzle tests. The solver itself uses only the C++ standard library. On Windows, the same commands can be run in WSL with the development tools installed.

Run the following commands from the repository root:

```bash
make
./sudoku data/example.txt
```

To solve a different puzzle, create a text file using digits 0–9, separated by whitespace, and provide its path as the command-line argument:

```bash
./sudoku data/hard.txt
```

Run the automated tests or remove generated binaries with:

```bash
make test
make clean
```

The executable returns exit status `0` for a solution, `1` for an unsatisfiable puzzle and `2` for an input or usage error.

## Verification

The project includes a C++ assertion-based test executable and a Python integration test that runs the compiled solver as a separate process. The latter checks all 81 returned values, preservation of every nonzero clue, and the digit sets of each row, column and box. This validates the solution against Sudoku rules rather than comparing it with just one hard-coded output.

| Test | Result |
| --- | --- |
| C++17 build with `-Wall -Wextra -pedantic` | Passed |
| Linked-list insertion, removal and size | Passed |
| List and graph copy/move operations | Passed |
| Coloring a three-vertex complete graph | Passed |
| Standard puzzle (`example.txt`) | Valid solution |
| Difficult puzzle (`hard.txt`) | Valid solution |
| Conflicting clues (`conflicting.txt`) | Rejected, exit status 2 |
| Unsatisfiable puzzle (`unsatisfiable.txt`) | No solution, exit status 1 |

Expected final line from `make test`:

```text
Two valid puzzles, conflicting clues and unsatisfiable puzzle passed.
```

## Complexity and design trade-offs

The Sudoku graph stores 81 vertices and 1,620 adjacency entries (two per edge). In general, adjacency-list storage scales as $O(V+E)$, while checking a proposed color scales with the degree of the current vertex. For Sudoku that degree is always 20.

If there are $u$ initially empty cells, the search may explore up to an exponential number of candidate assignments, on the order of $9^u$ in the worst case. Neighbor checks prune invalid branches early. This implementation deliberately uses a straightforward fixed vertex order and linear linked-list vertex lookup; it prioritizes demonstrating the data structures and graph-coloring algorithm over search-speed optimizations such as minimum-remaining-values heuristics or bit masks.

## Repository structure

```text
sudoku-graph-coloring/
├── src/
│   ├── list.hpp          # Templated list and iterator implementations
│   ├── graph.hpp         # Graph and nested Vertex interfaces
│   ├── graph.cpp         # Adjacency, ownership and coloring algorithm
│   ├── sudoku.hpp        # Sudoku interface
│   ├── sudoku.cpp        # Constraint graph construction and board output
│   ├── parser.cpp        # Puzzle and adjacency-matrix file parsing
│   ├── main.cpp          # Command-line entry point
│   ├── memory.hpp        # Optional course memory-tracking interface
│   └── memory.cpp        # Optional course memory-tracking implementation
├── data/                 # Standard, difficult and invalid puzzle inputs
├── tests/
│   ├── test_graph.cpp    # Data structure and graph tests
│   └── test_puzzles.py   # End-to-end Sudoku validation
├── Makefile              # Build, test and clean targets
└── README.md
```

The standard build uses normal C++ memory allocation; the optional course memory-tracking implementation is not linked into the executable.
