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

---

## Project Structure

```
Red-Black-Tree-with-DFS-Timestamps/
├── rbtree.cpp     # Full implementation (single file)
├── input.txt      # Example command sequence
└── README.md
```

---

## How to Compile and Run

```bash
g++ rbtree.cpp -o rbtree    # compiles with no warnings under -Wall
./rbtree input.txt           # input.txt must be beside the executable
```

> On Windows, the output binary can be `rbtree.exe`.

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

## Known Limitations

- Malformed `input.txt` commands are not handled gracefully — input must follow
  the exact format.
- `Query` only supports discovery and finish time; other node attributes are not
  exposed.
- Edge cases in balancing (e.g. removing a root with a red sibling child) may
  appear complex but still rebalance correctly.

---

## Notes

- Written with `g++` (GCC/MinGW) on the C++17 standard.
- The `.exe` output is not committed — rebuild with `g++`.