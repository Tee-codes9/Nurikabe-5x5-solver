# 5x5 Nurikabe Solver (C++)

A C++ backtracking solver for a **5x5 Nurikabe** puzzle built with custom pointer-based `CNode`, `CList`, and `CStack` classes and plain loops/arrays.

## Puzzle Rules Enforced
- **No 2x2 black blocks:** No `2x2` region on the grid may be completely filled with `#`.
- **Single connected `#` region:** On completed boards, all `#` cells must form one orthogonally connected group (up, down, left, right).
- **Numbered rooms:** Numbered clue cells (`1`, `2`, `3`) belong to empty rooms (`.` plus the clue cell) of exact matching size and cannot merge with another numbered cell.

## Project Structure & Key Functions
- `main.cpp`: Contains the data structures, backtracking search, and board validators:
  - `CNode`: Stores the `5x5` character grid (`info[5][5]`), current cell coordinates (`CurrCell[2]`), and next-node pointer (`PNext`).
  - `CStack`: Linked-list stack (`Push`, `Pop`, `Display`) driving depth-first search (DFS).
  - `CList`: Linked-list container (`Attach`, `Display`) storing valid completed solutions.
  - `CreatInit()`: Initializes the hardcoded `5x5` starting grid with clues and `' '` undecided cells.
  - `HappyFamily()`: Expands a node cell-by-cell (`'.'` and `'#'` for `' '` cells; keeps existing clues unchanged) and pushes valid children onto the stack.
  - `GoodChild()`: Validates partial (`isFinal == 0`) and completed (`isFinal == 1`) boards against Nurikabe constraints.
  - `CountRoom()` & `VisitBlack()`: Recursive helpers for room size/clue-merger checks and connected `#` traversal.
  - `BK()`: Runs the main backtracking loop, tracks `solCount`, and prints `Total solutions found` followed by all valid boards.

## Design Constraints
- Uses only `<iostream>` (`using namespace std;`).
- Relies on plain loops, fixed-size arrays, and separate `if` blocks rather than `else if` chains.
- Keeps the initial `5x5` clue layout hardcoded inside `CreatInit()`.
