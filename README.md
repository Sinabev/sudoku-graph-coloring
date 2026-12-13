# Sudoku Solver — Graph Coloring in C++

A Sudoku solver built around a graph-coloring algorithm rather than a grid-specific search. The project combines custom data structures, object-oriented design and recursive backtracking to solve 9 × 9 Sudoku puzzles.

**Course:** EE441 — Data Structures, Middle East Technical University (METU)

## Key features

- Templated doubly linked list with mutable and const iterators.
- Graph and vertex classes with adjacency lists and copy/move semantics.
- Recursive backtracking with neighbor-based constraint checking.
- Input validation and detection of conflicting clues and unsatisfiable puzzles.
- Automated tests for the data structures and solver.

## How it works

Each of the 81 Sudoku cells is represented by a vertex. Two vertices are connected whenever their cells share a row, column or 3 × 3 box. Each vertex has 20 neighbors, giving 810 undirected edges in the complete Sudoku constraint graph.

Digits 1–9 are treated as colors. The given clues are fixed, and the solver recursively assigns available colors to empty cells. If an assignment leads to a conflict, the algorithm backtracks and tries another color.

## Example

```text
Input                  Solution
5 3 . . 7 . . . .      5 3 4 6 7 8 9 1 2
6 . . 1 9 5 . . .      6 7 2 1 9 5 3 4 8
. 9 8 . . . . 6 .      1 9 8 3 4 2 5 6 7
8 . . . 6 . . . 3      8 5 9 7 6 1 4 2 3
4 . . 8 . 3 . . 1      4 2 6 8 5 3 7 9 1
7 . . . 2 . . . 6      7 1 3 9 2 4 8 5 6
. 6 . . . . 2 8 .      9 6 1 5 3 7 2 8 4
. . . 4 1 9 . . 5      2 8 7 4 1 9 6 3 5
. . . . 8 . . 7 9      3 4 5 2 8 6 1 7 9
```

## Build and run

Requirements: a C++17 compiler and Make; Python 3 for the automated puzzle tests.

```bash
make
./sudoku data/example.txt
make test
```

To solve a different puzzle, supply a text file containing 81 whitespace-separated integers arranged as a 9 × 9 grid. Use `0` for empty cells.

## Project structure

```text
src/       Linked list, graph, Sudoku solver and input parser
data/      Example and edge-case puzzles
tests/     C++ data structure tests and Python puzzle tests
Makefile   Build and test targets
```

The course memory-tracking support files are retained in `src/` but are not required for the standard build.

## Testing

The project builds with C++17 and compiler warnings enabled. The included test suite checks linked-list and graph operations, copy/move behavior, two solvable boards, preservation of given clues, and detection of conflicting or unsatisfiable inputs.
