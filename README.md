# CROSS NERDLE

A console-based arithmetic crossword puzzle written in **C++17 for Windows**.

You are given a grid in which every horizontal and vertical run must form a
mathematically valid equation. Some cells are pre-filled, some must be filled in
with a digit or an operator, and some are blocked. The program generates its own
puzzles, keeps a puzzle only if it has **exactly one solution**, and can solve
any puzzle automatically.

![Introduction screen](docs/screenshot-intro.png)

---

## Features

- **Puzzle generation** — places legal equations on the grid, hollows out cells,
  and rejects the result unless the solution is provably unique.
- **Bitmask candidate filtering** — the ~1.7 M legal equations are indexed into
  three-level bitsets, so the question *"can this cell hold this character in
  this equation slot?"* becomes a single bit test.
- **Automated solver** — queue-based constraint propagation. A cell with exactly
  one remaining candidate is fixed, which immediately prunes its row and column
  neighbours, cascading through the grid.
- **Interactive console UI** — main menu, introduction, settings, manual input,
  hints, answer reveal, correctness checking, and a self-test screen.
- **Built-in testing module** — unit and system tests for the expression
  generator, the puzzle generator, and the solver.

![Generated puzzle](docs/screenshot-puzzle.png)

---

## Requirements

- Windows — the code uses `<windows.h>`, `<conio.h>`, and `MessageBox`.
- A C++17 compiler. Developed with MinGW-w64 GCC 15.1.0.

## Build

```bash
g++ -std=c++17 -O2 main.cpp -o main.exe
```

Run `main.exe` from the project directory; it reads `equation.txt` and
`setting.txt` from the working directory.

---

## Data file: `equation.txt`

`equation.txt` is a pre-generated library of every legal equation of length
3 to 10 — about **20 MB / 1.7 M lines**. It is loaded into memory at start-up
and filtered into the bitset index, so **the program will not run without it**.

- It is committed to this repository so the project works out of the box.
- It can be rebuilt from the program itself:
  **Settings → regenerate expression file** (guarded by a confirmation dialog).
- If the file is missing entirely, the loader aborts early; if it exists but is
  incomplete, the program detects this and offers to regenerate it.

---

## Project structure

| Path | Role |
| --- | --- |
| `main.cpp` | Entry point, main game loop |
| `include/Globals.h` | Global constants, `expressionFilter` bitsets, RNG |
| `include/Utils.h` | Token classification, console helpers |
| `include/ExpressionManager.h` | Equation generation, validation, file I/O, settings |
| `include/PuzzleGenerator.h` | Grid construction, uniqueness verification |
| `include/GameEngine.h` | Grid parsing, domain tracking, constraint solver |
| `include/GameMenu.h` | Console UI, rendering, input handling |
| `include/Testing.h` | Unit and system tests |
| `help/Documentation.md` | Full technical design document |
| `help/presentation.pdf` | Design slides |

## File formats

- **`puzzle.txt`** — one grid: `N` lines of `M` characters, where `.` is a
  blocked cell and `#` is a cell to be filled.
- **`setting.txt`** — four numbers, one per line: rows, columns, difficulty
  (0–100), and the probability of using length-3 equations.

---

## Implementation notes and trade-offs

- `expressionFilter[11][11][15]` is an array of `std::bitset<1403561>`
  (roughly 320 MB of `.bss`). It buys O(1) candidate lookups; the executable
  itself stays small because the table is zero-initialised at load time.
- Puzzle generation retries until a grid is uniquely solvable, so generation
  time grows noticeably with difficulty.
- The number of legal equations grows fast with length, which is why the
  generator is pruned during construction instead of enumerating blindly.

---

## License

Coursework code, 2025 — shared for reference and demonstration.
