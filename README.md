# Red-Black Tree with DFS Timestamps

A C++ implementation of a **self-balancing Red-Black Tree** extended with
**DFS discovery / finish timestamps** for each node.

This is a **Data Structures II** course project (CENG 214).

---

## Overview

The program maintains a Red-Black Tree (Cormen-style, NIL-sentinel based) and
supports command-driven insertion, removal, and a **DFS traversal that assigns
`discovery time (d)` and `finish time (f)`** to every node — a core building
block for algorithms such as topological sort and cycle detection.

---

## Operations

| Command | Description |
|---------|-------------|
| `insert <key>`  | Insert a key into the tree, then rebalance to preserve Red-Black properties. |
| `remove <key>`  | Delete a key, handling the complex fix-up cases (including root deletion). |
| `dfs`           | Traverse the tree and print each node with its `(d=..., f=...)` timestamps and color. |
| `verify`        | Run all invariant checks and print whether the tree is valid. |

---

## Project Structure

```
Red-Black-Tree-with-DFS-Timestamps/
├── rbtree.h        # Class declaration (+ RB-invariant verification API)
├── rbtree.cpp      # Implementation (library, no main)
├── main.cpp        # CLI application (reads input.txt from args)
├── Makefile        # Build / run / test targets
├── input.txt       # Example command sequence
└── tests/
    └── test_rbtree.cpp  # Automated invariant test harness
```

---

## How to Compile and Run

### With Make (recommended)

```bash
make            # builds ./rbtree (runs with no warnings under -Wall -Wextra)
make run        # builds and runs with input.txt
make test       # builds and runs the automated invariant test harness
make clean      # removes build artifacts
```

### Manually

```bash
g++ -std=c++17 -O2 -Wall main.cpp rbtree.cpp -o rbtree
./rbtree input.txt           # or: ./rbtree <any-file>
```

### Run the automated tests

```bash
# Without make:
g++ -std=c++17 -O2 -Wall tests/test_rbtree.cpp rbtree.cpp -o test
./test                        # prints "ALL RB-TREE TESTS PASSED", exit code 0
```

> On Windows, binaries get `.exe` (e.g. `rbtree.exe`).

### Sample `input.txt`

```
insert 50
insert 30
insert 70
...
dfs
remove 20
```

### Example output (from `input.txt`)

```
Inserted: 50
Inserted: 30
...
20 (RED)  : d=3, f=4
30 (BLACK): d=2, f=7
50 (BLACK): d=1, f=14
...
Removed: 50
40 (BLACK): d=2, f=3
60 (BLACK): d=1, f=8
...
```

---

## Notes

- Written with `g++` (GCC/MinGW) on the C++17 standard.
- The `.exe` output is not committed — rebuild with `make`.
- Automated testing: `tests/test_rbtree.cpp` inserts and removes 40+ keys
  (and an interleaved stress sequence), verifying **all Red-Black invariants
  after every single mutation**. Run it with `make test`.
- The core is split into `rbtree.h` + `rbtree.cpp` so the tree is reusable and
  independently testable (the CLI lives in `main.cpp`).

## Known Limitations

- Malformed `input.txt` lines are ignored (the parser only trims whitespace and
  matches `insert`/`remove`/`dfs`/`verify` prefixes).
- `query` only supports exact discovery/finish time lookups.
- Duplicate `insert` operations are ignored (the tree acts as a key set).