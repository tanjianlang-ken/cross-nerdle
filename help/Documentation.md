# Technical Implementation Documentation

## Cover Page

| **Item**               | **Details**                                  |
|-------------------------|----------------------------------------------|
| Program Name            | Math Puzzle Game (with Automated Testing)    |
| Document Version        | 1.0                                          |
| Author                  | TAN JIANLANG                                 |
| Creation Date           | 2025-09-19                                   |
| Document Type           | Technical Implementation Documentation       |

## Table of Contents
1. [Introduction](#introduction)
   - 1.1 Program Purpose
   - 1.2 Target Audience
   - 1.3 Key Terminology & Abbreviations
2. [Program Overview](#program-overview)
   - 2.1 Core Function Summary
   - 2.2 Overall Architecture
   - 2.3 File Structure & Function
3. [Core Module Implementation](#core-module-implementation)
   - 3.1 Global Configuration Module (include/Globals.h)
     - 3.1.1 File Overview
     - 3.1.2 Global Constant Definitions
     - 3.1.3 Global Statistical Variables
     - 3.1.4 Expression Filter (expressionFilter)
     - 3.1.5 Puzzle Grid Configuration
     - 3.1.6 Random Number Generator
     - 3.1.7 Log File Stream
     - 3.1.8 Error Handling & Reporting
   - 3.2 Utility Functions Module (include/Utils.h)
     - 3.2.1 File Overview
     - 3.2.2 Enumerations
     - 3.2.3 Key Functions
     - 3.2.4 Error Handling & Reporting
   - 3.3 Expression Manager Module (include/ExpressionManager.h)
     - 3.3.1 File Overview
     - 3.3.2 Class Structure: ExpressionManager
     - 3.3.3 Private Members and Their Roles
     - 3.3.4 Private Functions and Relationships
     - 3.3.5 Public Functions and Relationships
     - 3.3.6 Error Handling & Reporting
   - 3.4 Puzzle Generator Module (include/PuzzleGenerator.h)
     - 3.4.1 File Overview
     - 3.4.2 Class Structure: PuzzleGenerator
     - 3.4.3 Private Members and Their Roles
     - 3.4.4 Private Functions and Relationships
     - 3.4.5 Public Functions and Relationships
     - 3.4.6 Error Handling & Reporting
   - 3.5 Game Engine Module (include/GameEngine.h)
     - 3.5.1 File Overview
     - 3.5.2 Class Structure: GameEngine
     - 3.5.3 Private Members and Their Roles
     - 3.5.4 Private Structures
     - 3.5.5 Private Functions and Relationships
     - 3.5.6 Public Functions and Relationships
     - 3.5.7 Error Handling & Reporting
   - 3.6 Game Menu Module (include/GameMenu.h)
     - 3.6.1 File Overview
     - 3.6.2 Struct Structure: GameMenu
     - 3.6.3 Members and Their Roles
     - 3.6.4 Functions and Relationships
     - 3.6.5 Error Handling & Reporting
   - 3.7 Testing Module (include/Testing.h)
     - 3.7.1 File Overview
     - 3.7.2 Struct Structure: testing
     - 3.7.3 Members and Their Roles
     - 3.7.4 Functions and Relationships
     - 3.7.5 Error Handling & Reporting
   - 3.8 Main Program Module (main.cpp)
     - 3.8.1 File Overview
     - 3.8.2 Main Function Details
     - 3.8.3 Relationships with Other Modules
     - 3.8.4 Error Handling & Reporting
4. [File Formats and Contents](#file-formats-and-contents)
   - 4.1 equation.txt Format and Content
   - 4.2 setting.txt Format and Content
   - 4.3 puzzle.txt Format and Content
5. [User Acceptance Tests](#user-acceptance-tests)
6. [Troubleshooting and Common Issues](#troubleshooting-and-common-issues)
7. [Appendix](#appendix)
   - 7.1 File List
   - 7.2 Key Constants and Enums
   - 7.3 Core Data Structures
   - 7.4 Module Dependency Diagram

# Introduction

## 1.1 Program Purpose
This program is a comprehensive **Math Puzzle Game** implemented in C++, designed to create, solve, and test grid-based math puzzles inspired by concepts like "Cross Nerdle." The program serves multiple purposes, making it suitable for educational, recreational, and technical evaluation contexts. Its core objectives are detailed below, with explanations of how each is achieved to help reviewers understand the implementation:

- **Generate Valid Math Expressions**: The program recursively generates mathematical expressions involving digits (0-9) and operators (+, -, *, /, =), ensuring they are mathematically correct (e.g., integer results without fractions unless they resolve to integers, no leading zeros except in special cases like "0=0"). Expressions are validated for correctness and stored in a structured file (equation.txt). This is handled by the ExpressionManager class, which uses recursive building with pruning to avoid invalid paths, precedence-based evaluation for validation, and bitset filtering for efficiency in later uses.

- **Create Solvable Grid-Based Puzzles**: Using the generated expressions, the program constructs a grid (default 10x10) where horizontal and vertical sequences form valid equations. It then "hollows" (replaces with '#' for fillable or '.' for empty) certain characters to create a puzzle, ensuring the resulting puzzle has a unique solution. This is managed by the PuzzleGenerator class, which fills the grid with intersecting expressions, uses a priority queue for random hollowing order, and checks uniqueness by simulating solves with bitset filters to verify no alternative characters fit.

- **Provide Interactive Gameplay and Automated Solving**: Users can interact with the puzzle via a console-based UI, filling in missing characters ('#') with digits or operators. The program supports manual input, clearing, answer peeking, and correctness checking. Additionally, it includes an automated solver using constraint propagation to deduce answers efficiently. The GameEngine class handles loading, parsing, and solving the puzzle, while GameMenu manages the UI and input handling, integrating seamlessly with GameEngine for real-time updates.

- **Ensure System Stability Through Testing**: A dedicated testing module verifies individual components (expression generation, puzzle creation, solving) and the full system pipeline across multiple iterations, measuring performance (e.g., solving time) and checking for solvability. The testing struct uses isolated instances of core classes to run unit and system tests, logging results and displaying grids for visual inspection. This helps identify issues like multi-solution puzzles or performance bottlenecks.

Overall, the program is built with modularity in mind, using classes for encapsulation, global configurations for shared state, and file-based data flow to reduce coupling. Efficiency is prioritized through bitsets (for O(1)-ish filtering of millions of expressions) and queue-based propagation (for linear-time solving in practice). For reviewers, the code is structured to allow easy tracing: start from main.cpp's game loop, follow GameMenu handlers to core class calls, and refer to LOG.txt for runtime behavior.

The program adheres to rules from the provided PPT and code, such as no leading zeros (enforced in generation), special cases for length-3 equations (e.g., "a=a"), and integer-only results. It is Windows-optimized (using conio.h and Windows API for console) but could be ported with minor changes.

## 1.2 Target Audience
The program is designed with multiple users in mind, each with specific needs. Below is a detailed breakdown to help teachers/reviewers understand how the implementation caters to them:

- **Developers**: Individuals tasked with maintaining, debugging, or extending the code. The modular design (separate headers for each core function) allows isolated modifications—e.g., adding new operators in ExpressionManager without affecting PuzzleGenerator. Detailed logging (via LOG.txt) aids debugging, and the use of standard C++ (no external libs beyond Windows API) ensures portability. For extension, public methods like startPuzzleGeneration() provide clear entry points.

- **Testers**: Users focusing on validation and performance. The built-in testing module (accessible via UI) supports unit tests (e.g., regenerate expressions) and system tests (with configurable iterations, timing, and grid comparisons). Stateful checks (e.g., verifying generated puzzle matches solved answer) ensure reliability. Testers can inspect LOG.txt for timestamps and grids for visual verification, making it easy to reproduce issues.

- **End Users (Players)**: Casual or educational users playing the game. The interactive console UI is intuitive, with color-coded grids (e.g., yellow cursor, blue fixed cells), keyboard controls (WASD for movement, digits/operators for filling), and hints (e.g., press 'P' for answers). No technical knowledge required; the INTRODUCTION screen explains rules like "no operations on right side" and valid examples. Automated solving provides hints or full solutions for stuck players.

- **Technical Reviewers/Teachers**: Educators or evaluators assessing the program's design, logic, and correctness. This documentation provides exhaustive details on classes (public/private members, function relationships), flowcharts (via Mermaid), and error handling. Code comments are minimal in provided snippets, but logic is explained here with step-by-step breakdowns. PPT references (e.g., low-coupling design, efficient processing) are incorporated, with code taking precedence for accuracy.

The implementation assumes users have basic Windows knowledge (e.g., running .exe), but includes user-friendly MessageBox alerts for errors.

## 1.3 Key Terminology & Abbreviations
To ensure clarity for all audiences, especially reviewers unfamiliar with the code, key terms are defined below with references to their implementation:

| Term/Abbreviation       | Definition                                                                 |
|-------------------------|-----------------------------------------------------------------------------|
| LOG                     | Log file (LOG.txt) that records all runtime events, errors, and status changes with precise timestamps (e.g., "2025-09-19 14:30:45.123 - Event"). Implemented as a global ofstream in Globals.h, appended throughout the program for traceability. Every major operation (e.g., screen change, file load) logs an entry. |
| ExpressionManager       | The class in ExpressionManager.h responsible for generating, validating, filtering, storing, and loading math expressions. It uses recursive methods with pruning for generation, stack-based precedence for validation, and 3D bitsets for fast filtering. Private buffers (e.g., numbers[15]) support evaluation; public methods handle file I/O. |
| PuzzleGenerator         | Class in PuzzleGenerator.h for creating the puzzle grid. It fills the grid with expressions from ExpressionManager, then hollows cells using a priority queue for random order, checking uniqueness via bitset simulations. Private grids (puzzleGrid, answerGrid) store states; public startPuzzleGeneration() is the entry. |
| GameEngine              | Class in GameEngine.h for loading puzzles, parsing into equations, and solving via constraint propagation. It uses a queue for cells with single possibilities, bitsets for narrowing options, and structures like Cell/Equation for state. Public initializeGame() loads and solves; getters support UI. |
| testing Module          | Struct in Testing.h for unit and system tests. It instantiates core classes, runs generations/solves with timing (GetTickCount), and verifies by grid comparison. System_test tracks max time and slowest case, displaying grids for inspection. Accessed via GameMenu's test screen. |
| equation.txt            | Text file storing valid expressions, grouped by length (e.g., line "3" followed by count and expressions for length 3). Generated by ExpressionManager; loaded into global equationList[15] for use. Truncation handled by regeneration prompt. |
| setting.txt             | Configuration file with four lines: grid rows, columns, difficulty (non-empty cells), length-3 probability. Loaded/clamped by ExpressionManager on start; auto-generated if missing. Affects globals like CURRENT_GRID_ROWS. |
| puzzle.txt              | Text file representing the puzzle grid, each line a row of characters (e.g., "3#5=8...."). Generated by PuzzleGenerator; loaded by GameEngine. Invalid formats (e.g., wrong chars, missing lines) may cause crashes or partial loads. |
| Constraint Propagation  | Solving algorithm in GameEngine's solvePuzzleAutomatically(). It queues cells with one possible value, updates equations' bitset masks, and propagates changes iteratively. Efficient for grids up to 10x10, using availableCount to detect singles. Handles unsolved cases via hasUnsolvedCells(). |
| Mersenne Twister (mt19937) | Global RNG in Globals.h (rng), seeded with time(nullptr) for randomness in length selection, expression picking, and hollow priority. Uses uniform distributions for ints/reals. Ensures variability without bias. |
| bitset                  | C++ bitset<BITSET_SIZE> used extensively (e.g., expressionFilter[11][11][15], validMask in Equation). Allows fast AND operations for filtering valid expressions based on partial strings (# wildcards). Size 1403561 fits max expressions for length 10. |
| Global Variable         | Shared variables in Globals.h (e.g., CURRENT_GRID_ROWS, equationList[15]), accessible everywhere. Promotes consistency (e.g., all use same grid size) but requires care to avoid unintended modifications. Changes logged when clamped. |
| CellState               | Enum in Utils.h for grid cells: CELL_EMPTY ('.' - non-interactive, gray in UI), CELL_TO_FILL ('#' - editable, white), CELL_FIXED (digit/op - immutable, blue). Set in Cell::init() based on originalChar. |
| GenType                 | Enum in Utils.h for placement in PuzzleGenerator: GEN_TYPE_EMPTY (unused), GEN_TYPE_VERTICAL (vert only), GEN_TYPE_HORIZONTAL (hor only), GEN_TYPE_BOTH (intersect). Checked via cmp() for compatible overlaps during grid filling. |

These terms are used consistently in code and docs; abbreviations are expanded on first use.

# Program Overview

## 2.1 Core Function Summary
The program provides a full end-to-end workflow for math puzzles, from expression data preparation to interactive play and rigorous testing. Below is a detailed summary of core functions per module, including how they interact, typical execution flow, and performance considerations. This helps reviewers trace logic across components.

| Module Name             | Core Functions and Detailed Explanations |
|-------------------------|------------------------------------------|
| ExpressionManager       | 1. **Recursive Expression Generation**: Uses generateExpressionCandidates() to build strings position-by-position, adding digits/operators/= with rules (e.g., no leading 0, = only when enough for result). Calls validateExpression() on complete strings to check math via precedence stack and calc(). Prunes invalid paths early for efficiency (e.g., skips if no = yet near end).<br>2. **Validation and Storage**: validateExpression() parses into numbers/operators, handles precedence (eval mult/div first), checks integer result and right-side length. Valid ones stored in global equationList[15]. generateAllExpressions() loops lengths 3-10 (skip 4 as no valid), writes to equation.txt.<br>3. **Loading and Filtering**: loadExpressionsFromFile() reads file, populates lists, builds expressionFilter bitset for each pos/char. regenerateExpressionFile() handles incomplete files with user prompt.<br>4. **Settings Management**: read/writeSettingsToFile() load/save globals with clamping (e.g., rows 5-10). Interactions: Provides data to PuzzleGenerator/GameEngine via globals; called on start/testing. Performance: Generation ~2-5 min for full (453M attempts for len10, but pruned to 1.4M valid); bitset build O(total expr * len ~ 450M ops). |
| PuzzleGenerator         | 1. **Grid Filling**: generatePuzzleGrid() initializes temp grid with '#', types EMPTY. Loops until no updates: for each EMPTY cell, random hor/vert, get length via getRandomExpressionLength(), filter mask with existing chars using filterExpressionByBit(), pick random valid expr via getRandomValidExpression(), place if compatible (cmp types). Copies to puzzle/answerGrid, counts non-empty.<br>2. **Hollowing for Puzzle**: finalizePuzzleGrid() pushes non-empty cells to pq with random values, pops and calls checkCellValidity(): temp #, rebuild eq str, filter mask, check if only original char fits (other codes have zero mask). If unique, keep #; else restore.<br>3. **Full Generation**: startPuzzleGeneration() loops generate until nonEmpty >= difficulty, then finalize and save. Interactions: Relies on ExpressionManager's lists/filter; outputs puzzle.txt for GameEngine. Performance: Filling O(rows*cols * attempts * filter time ~ 100-1000ms per try); hollow O(nonEmpty * log + uniqueness checks ~ 1-5s for 10x10). Retries rare but logged. |
| GameEngine              | 1. **Loading and Parsing**: loadGameFromFile() reads lines into gamePuzzleGrid, inits Cells (state from char). initializeExpressions() scans rows/cols for eq sequences (non-empty runs), builds Equation str/index/mask (full flip), assigns IDs to cells.<br>2. **Automated Solving**: calculateAnswers() adds single-option cells to queue, calls solvePuzzleAutomatically(): while queue, pop cell, find single available, updateCellAnswer() sets char, updates eq str/mask (narrow with filter), rechecks all eq cells via checkCellSolvability() (recompute available from mask). Re-adds new singles.<br>3. **Verification**: hasUnsolvedCells() traverses for TO_FILL with no answer but options >0, lists positions. Public getters/modifiers support UI (e.g., fillCell only on TO_FILL). Interactions: Loads from PuzzleGenerator's file; used by GameMenu for play, testing for verify. Performance: O(cells * eqs * 15 * BITSET_SIZE/64 ~ 100ms-1s for 10x10). |
| GameMenu                | 1. **UI Rendering**: render* funcs cls, set colors, cout titles/options/grids/hints. E.g., renderGameScreen() borders grid, colors by state (gray ., blue fixed, white editable, yellow cursor).<br>2. **Input Handling**: handle* funcs wait _kbhit/Sleep, _getch for keys: arrows nav, ENTER select/switch screen (LOG change), in game: WASD move, chars fill (valid only), C clear, P toggle answer show, K compare all current/answer for correctness.<br>3. **Integration**: Constructor inits state; handlers call Game.initGame() on start/import, testSystem funcs on test. showExitScreen() credits from PPT. Interactions: Central hub, calls all modules; stateful with selections/cursor. Performance: O(1) per render/handle, low CPU via Sleep. |
| testing                 | 1. **Unit Tests**: testExpressionManager() calls regenerate; testPuzzleGenerator() calls start, prints grid; testGameEngine() cin file, times initGame, prints current/answer grids.<br>2. **System Test**: system_test() loops: generate, time solve, add total, update max/slowest grids, compare puzzleOriginal/engineAnswer (fail if mismatch, print red/grids). Summary avg/max, slowest details. Interactions: Uses dedicated instances; called from GameMenu. Performance: Stateful arrays for slowest; ~1-10s per iter depending on grid. |

Flow: main loads expr/settings, loops GameMenu render/handle; handlers switch screens, call core funcs (e.g., quick start: PuzzleGenerator.start, Game.initGame("puzzle.txt")).

## 2.2 Overall Architecture
The program's architecture is designed for low coupling and high cohesion, as emphasized in the PPT. Modules are separated into headers, with data exchange via files (e.g., equation.txt from ExpressionManager to PuzzleGenerator) and globals (e.g., grid size). This allows independent testing/modification—e.g., change validation in ExpressionManager without touching UI.

Key components and relationships:
- **Foundational Layer**: Globals.h (shared state like RNG, LOG) and Utils.h (helpers like token classification, console ops). All modules include these for consistency. E.g., getTimestamp() used in every LOG entry.
- **Data Preparation Layer**: ExpressionManager generates/loads expressions, builds bitset filters. Outputs equation.txt; public methods called on start/testing.
- **Puzzle Creation Layer**: PuzzleGenerator uses expressions/bitsets to fill/hollow grid. Depends on ExpressionManager globals; outputs puzzle.txt.
- **Solving Layer**: GameEngine loads puzzle.txt, parses/solves with propagation. No direct dep on Generator (file-based); provides getters for UI.
- **User Interface Layer**: GameMenu renders/handles input, integrates GameEngine for play, testing for debug. Central orchestrator in main loop.
- **Verification Layer**: testing uses all layers for checks; isolated instances prevent state pollution.

Efficiency: Bitsets enable fast filtering (AND ops on 1.4M bits ~ microseconds); queues avoid full recomputes in solving. Modularity: Private members hide impl (e.g., buffers in ExpressionManager); public interfaces minimal (e.g., start* methods).

Potential weaknesses: Globals can cause side effects (mitigated by logging changes); console UI Windows-specific (port by replacing API calls). For reviewers: Trace a flow like quick start—GameMenu.handleStartMenuInput() calls PuzzleGenerator.startPuzzleGeneration() (which uses ExpressionManager data), then GameEngine.initializeGame("puzzle.txt"), then renderGameScreen() uses getters.

## 2.3 File Structure & Function
The project is organized with source in root (main.cpp), headers in include/, and data/logs in root. This structure supports easy compilation (e.g., g++ main.cpp -o main). Detailed roles:

| File Name              | Purpose and Detailed Role |
|------------------------|---------------------------|
| main.cpp               | Entry point: Initializes RNG/seeds, logs start, calls ExpressionManager for settings/expressions load, hides cursor, enters while loop on GameMenu.currentScreen (switch calls render/handle), restores cursor on exit, shows exit screen, closes LOG. Role: Glue for init/loop/cleanup; no business logic, delegates to modules. |
| include/Globals.h      | Defines all shared constants (e.g., tokens/ops for parsing), variables (e.g., equationList for storage, grid configs modifiable via settings), bitsets (expressionFilter for filtering), RNG (mt19937/uniform for randomness), LOG stream. Role: Central hub for consistency; changes here affect all (e.g., increase maxn for larger grids). |
| include/Utils.h        | Enums (GameScreen for UI states, CellState for grid, GenType for generation) and free functions (getTimestamp for logging, token funcs for parsing, char/code mappings for bitsets, filterExpressionByBit for narrowing masks, console funcs for UI). Role: Reusable helpers; no state, pure functions called everywhere (e.g., setConsoleColor in renders). |
| include/ExpressionManager.h | Class definition for expression handling. Role: Prepares data foundation; generates/validates expressions, manages settings file. Global instance used in main/testing. |
| include/PuzzleGenerator.h | Class for puzzle creation. Role: Builds playable puzzles from expressions; saves to puzzle.txt. Called from GameMenu/testing. |
| include/GameEngine.h   | Class for puzzle logic. Role: Core solver; loads/parses/solves grids. Instantiated in GameMenu/testing for isolation. |
| include/GameMenu.h     | Struct for UI. Role: User-facing layer; renders screens, handles inputs, integrates all modules. Global instance drives main loop. |
| include/Testing.h      | Struct for tests. Role: Validates system; runs units/system with metrics. Instantiated in GameMenu. |
| equation.txt           | Stores expressions (format detailed in section 4). Role: Persistent data; loaded on start for memory efficiency. |
| setting.txt            | Stores configs (format in 4). Role: Customizable params; auto-generated/clamped. |
| puzzle.txt             | Stores grid (format in 4). Role: Intermediate puzzle; generated/loaded for play/test. |
| LOG.txt                | Appends events (e.g., "timestamp - Event details"). Role: Debugging/traceability; review for errors like "changed from X to Y". |

Compilation note: All includes use "include/XXX.h"; assumes C++11+ for bitset/mt19937.

# Core Module Implementation

## 3.1 Global Configuration Module (include/Globals.h)

### 3.1.1 File Overview
include/Globals.h is a foundational header that declares all global elements shared across the program. It includes standard libraries (<bits/stdc++.h> for convenience, <windows.h> for API, <conio.h> for input) and uses namespace std to simplify code. This file has no classes or functions—only declarations. It is stateful in that globals like equationList are populated during runtime (e.g., by loadExpressionsFromFile()). Reviewers should note that while globals promote simplicity, they can make debugging harder if modified unexpectedly; logging mitigates this by tracking changes (e.g., in readSettingsFromFile()).

The file's role is to ensure uniformity: e.g., all modules use the same BITSET_SIZE for compatibility. Relationships: Declared here, used/modified in ExpressionManager (e.g., populate equationList), PuzzleGenerator (e.g., read grid sizes), etc. No error handling here; deferred to users.

### 3.1.2 Global Constant Definitions
These are constexpr-like (const int) for compile-time evaluation, used in parsing, mapping, and sizing. They define token precedence (higher number = higher precedence in validateExpression()) and op codes (for array indices in isAvailable[15]).

| Constant Name          | Value       | Description and Usage |
|------------------------|-------------|-----------------------|
| maxn                   | 105         | Max array size (e.g., grid[105][105], equations[3*105]); buffer for 10x10 grid + overhead. Used in structs like CellQueue.data[maxn]. |
| TOKEN_NUMBER           | 4           | Type for digits; highest precedence in parsing (multi-digit building). In getCharTokenType(), triggers number accumulation. |
| TOKEN_MULT_DIV         | 3           | For * /; high precedence—eval immediately in validate if prior mult/div. |
| TOKEN_ADD_SUB          | 2           | For + -; low—eval full stack before push. |
| TOKEN_EQUAL            | 1           | For =; signals validation end. Not used in precedence stack. |
| TOKEN_OTHER            | 5           | Invalid; rejects in parsing/generation. |
| OP_ADD                 | 10          | Code for +; starts after 0-9 for charToCode (0-9 digits, 10-14 ops). Used in bitsets [0-14]. |
| OP_MINUS               | 11          | For -. |
| OP_MULTI               | 12          | For *. |
| OP_DIVIDE              | 13          | For /. |
| OP_EQUAL               | 14          | For =; last in mappings. |
| BITSET_SIZE            | 1403561     | Bitset size; empirical to fit max expressions (~1.4M for len10). Used in bitset<BITSET_SIZE> for masks/filters; excess bits harmless. |

Relationships: Tokens guide validateExpression() logic; ops in calc()/mappings for generation/solving.

### 3.1.3 Global Statistical Variables
These track metrics and store data:
- `long long validEquationCount[15]`: Counts valid per length (index 3-10 used); incremented in validateExpression() if true.
- `long long equationTotalCount[15]`: Total attempts; inc in generateExpressionCandidates() on recursion.
- `vector<string> equationList[15]`: Stores full strings (e.g., "3+5=8") per length; pushed in generate if valid.

Relationships: Counts for logging efficiency (valid/total); lists for random selection/filter build. Populated in generateAllExpressions(), used in getRandomValidExpression().

### 3.1.4 Expression Filter (expressionFilter)
- `bitset<BITSET_SIZE> expressionFilter[11][11][15]`: 3D array where [length][position (0-len-1)][code (0-14)] has bits set for expression indices in equationList[length] that have codeToChar(code) at position. Built in loadExpressionsFromFile() by iterating lists and setting bits.

Role: Enables efficient filtering (AND masks) in filterExpressionByBit(), used in solving (narrow validMask) and generation (find compatible expr). Size [11] for lengths 0-10 (0-2 unused). Relationships: Built from lists; used in GameEngine's checkCellSolvability() and PuzzleGenerator's placement.

### 3.1.5 Puzzle Grid Configuration
Modifiable ints/double, defaulted but loaded/clamped:
- `int CURRENT_GRID_ROWS = 10`: Rows; affects loops in grid funcs.
- `int CURRENT_GRID_COLS = 10`: Columns.
- `int puzzleDifficulty = 50`: Min non-empty for valid puzzle; loop in startPuzzleGeneration() until met.
- `double LENGTH_3_PROBABILITY = 0.05`: Prob in getRandomExpressionLength(); influences short eq frequency.

Relationships: Loaded in readSettingsFromFile(); used in generatePuzzleGrid() loops, difficulty check.

### 3.1.6 Random Number Generator
- `mt19937 rng`: Engine; stateful, seeded in main.
- `uniform_int_distribution<int> uniform_int`: Parametrized (e.g., .param(0, max) for range).
- `uniform_real_distribution<double> uniform_real(0.0, 1.0)`: For probs.

Role: Uniform randomness; e.g., uniform_int(rng) for priorities, uniform_real for length. Relationships: Used in getRandom* funcs; seeded once for reproducibility if needed.

### 3.1.7 Log File Stream
- `ofstream LOG("LOG.txt")`: Appends; e.g., LOG << getTimestamp() << " - Message" << endl.

Role: Trace all ops; closed in main. Relationships: Used in every module for events (e.g., "Settings loaded: Rows=10").

### 3.1.8 Error Handling & Reporting
No direct; globals assume valid use. Errors (e.g., out-of-bounds) undefined—reviewers note bounds checks in callers (e.g., clamp in readSettings). LOG for indirect (e.g., changes logged).

## 3.2 Utility Functions Module (include/Utils.h)

### 3.2.1 File Overview
include/Utils.h provides enums and free functions for common operations. Includes same libs as Globals; no state. Functions are global, inline-able for speed. Role: Support parsing (token funcs), filtering (bitset ops), UI (console funcs). Relationships: Called from all (e.g., filterExpressionByBit in GameEngine/PuzzleGenerator, setConsoleColor in GameMenu). Reviewers can see it's a utility belt—pure, no side effects except console changes.

### 3.2.2 Enumerations
Enums define categorical types:
- `GameScreen`: MAIN_MENU (0, entry with options), INTRODUCTION (1, rules), SETTINGS (2, adjust), START_MENU (3, quick/import), GAME (4, play), TEST (5, debug), EXIT (6, end). Used in GameMenu.currentScreen for switch.
- `CellState`: CELL_EMPTY (0, . - skip in solve/UI), CELL_TO_FILL (1, # - editable/solvable), CELL_FIXED (2, char - fixed in masks).
- `GenType`: GEN_TYPE_EMPTY (0, no place), GEN_TYPE_VERTICAL (1, vert expr), GEN_TYPE_HORIZONTAL (2, hor), GEN_TYPE_BOTH (3, intersect).

Relationships: GameScreen drives main loop; CellState in Cell init/get; GenType in cmp/placement.

### 3.2.3 Key Functions
Each with params, returns, logic steps, time, usage.

| Function Name          | Purpose | Parameters/Returns | Detailed Logic and Relationships |
|------------------------|---------|--------------------|----------------------------------|
| getTimestamp()         | Timestamp for LOG. | Returns string. | Steps: time(0) for secs, localtime/strftime for format, GetLocalTime for ms, snprintf combine. Time: O(1). Rel: Called before every LOG <<. |
| getCharTokenType(char c) | Classify for precedence. | Char; int TOKEN_*. | If-digit: NUMBER; */: MULT_DIV; +-: ADD_SUB; =: EQUAL; else OTHER. Time: O(1). Rel: In validateExpression for tokenType/lastTokenType; guides eval stack. |
| charToCode(char c)     | Map to 0-14 for bitsets. | Char; int or -1. | Digits: -'0'; +:10, -:11, *:12, /:13, =:14; else -1. Time: O(1). Rel: In filter (code = charToCode(str[i])); inverse of codeToChar. |
| codeToChar(int num)    | Map back for output. | Int; char or -1. | 0-9: +'0'; 10-14: + - * / =; else -1. Time: O(1). Rel: In updateCellAnswer (set char = codeToChar(i)). |
| filterExpressionByBit(string str, bitset<BITSET_SIZE> validMask) | Narrow mask by partial str (# skip). | String, bitset; bitset. | For each pos: if !#, validMask &= expressionFilter[len][pos][charToCode(str[i])]. Time: O(len * BITSET_SIZE/64). Rel: Core in checkCellValidity (filter with # at pos), placement (overlap check). |
| setConsoleColor(int color) | Text color for UI. | Int (7 white, 11 cyan, etc.). Void. | Windows API SetConsoleTextAttribute. Time: O(1). Rel: In renders (e.g., 14 yellow selected). |
| hideConsoleCursor()    | Clean UI. | Void. | Set CURSOR_INFO bVisible=false. Time: O(1). Rel: Called in main; pairs with show. |
| showConsoleCursor()    | Restore. | Void. | bVisible=true. Time: O(1). |
| setConsoleCursorPosition(int x, int y) | Move for grid. | Int row, col. Void. | COORD {X=col, Y=row}; SetPosition. Time: O(1). Rel: In renderGameScreen for cursor. |

Functions interrelate: Token/mapping support parsing/filtering; console for UI. No privates—all public globals.

### 3.2.4 Error Handling & Reporting
- Invalid inputs: -1 returns (callers check, e.g., reject in validate).
- API fails: Silent (assume Windows); log if UI broken.
- No LOG here; callers add (e.g., if -1, log invalid char).

## 3.3 Expression Manager Module (include/ExpressionManager.h)

### 3.3.1 File Overview
include/ExpressionManager.h defines class ExpressionManager for expression lifecycle. Includes same libs; global instance expressionManager. Private for internals, public for APIs. Role: Data provider; generates valid expr (math correct, rules-compliant), stores/loads, manages settings. Reviewers note efficiency: recursion pruned (e.g., no = early if needed), double for calc to handle /, but reject non-int.

Relationships: Private funcs (calc/validate/generateCandidates) chain for generation; public (generateAll/load/regenerate/read/writeSettings) orchestrate, called from main/testing. Bitsets built here, used elsewhere.

### 3.3.2 Class Structure: ExpressionManager
Class with private members (buffers), private funcs (helpers), public funcs (entries). No ctor/dtor; defaults. Encapsulation: Privates hide eval details; publics expose ops like regenerate. Relationships: generateAllExpressions calls generateExpressionCandidates (recursive, calls validate, which calls calc); load builds filter from lists.

### 3.3.3 Private Members and Their Roles
Temporary for generation/validation:
- `int calculatedResult=0`: Stores int(result) post-validate; checked for len match.
- `vector<string> validExpressionPrefixes`: Left sides; temp for gen, cleared per len.
- `vector<int> validExpressionResults`: Right ints; paired.
- `string currentBuildingExpression`: Build buffer in recursion.
- `double numbers[15]`: Parse buffer (multi-digit); index 1 holds final result.
- `char operators[15]`: Op stack for precedence.

Roles: Fixed-size for speed (max len10 ~14 tokens); reused per expr to avoid alloc.

### 3.3.4 Private Functions and Relationships
Privates are low-level; calc basic, called by validate (multiple in stack eval). validate parses/evals, called by generateCandidates on complete. generateCandidates recurses, builds str, places =/ops with rules, calls validate on base.

| Function Name          | Purpose | Parameters/Returns | Detailed Logic and Relationships |
|------------------------|---------|--------------------|----------------------------------|
| calc(double x, double y, char c) | Op exec. | Doubles x,y; char; double. | Switch-like: + x+y, - x-y, * x*y, / x/y (assumes y!=0, else inf rejected later); else 0 (assumes valid). Time: O(1). Rel: Called in validate's stack pops (e.g., numbers[numCount-1] = calc(...)). |
| validateExpression(int equalPos, int expectedResultLen) | Check math/int/len. | Int pos, len; bool. | Init type/counters. Parse left: if NUMBER, if last num: *10 + digit (multi-digit); else new num. If op: if MULT_DIV, eval prior MULT_DIV; if ADD_SUB, eval all stack. Final eval stack. Check numbers[1] int, len = log10(abs)+1 (or 1 for 0). Set calculatedResult. Time: O(equalPos). Rel: Called from generateCandidates base; uses calc for evals. Handles 0=0 special. |
| generateExpressionCandidates(int num, int now, bool equal) | Recur build. | Int target, pos, has=; void. | Base: if now==num and equal, call validate; if true, push prefix/result, inc validCount. Recur: if has=, add digits only (right side num). Else: add digits (0 only if !start or after num), ops only after num, = only if now+expectedLen+1==num. Special len3 a=a. Skip len4. Time: Expo pruned. Rel: Called per len in generateAll; builds currentBuildingExpression step-by-step. |

### 3.3.5 Public Functions and Relationships
Publics high-level; generateAll loops lengths, calls private generate, writes file. load reads, populates globals, builds filter. regenerate wraps generate/load with prompt. Settings funcs I/O globals with clamp/log.

| Function Name          | Purpose | Parameters/Returns | Detailed Logic and Relationships |
|------------------------|---------|--------------------|----------------------------------|
| generateAllExpressions() | Gen all, save. | Void. | Open file; for len=3-10 skip4: clear temps/counts, call generateCandidates(len,0,false), write len header, count, expressions (prefix + '=' + str(result)). LOG time per len. Time: ~mins. Rel: Orchestrates privates; called in regenerate. |
| loadExpressionsFromFile() | Load, build filter. | Void. | Open; for len: read count, lines to equationList[len]; for each expr/index: for pos/char: set filter[len][pos][charToCode]. If count mismatch, prompt regenerate. LOG load. Time: O(total*len). Rel: Called after gen/start; enables filter use. |
| regenerateExpressionFile() | Prompt regen. | Void. | MessageBox warn/time, if yes: gen, load, success msg; LOG choice. Rel: User-facing wrapper for gen/load. |
| writeSettingsToFile()  | Save globals. | Void. | Open, write rows/cols/diff/prob; if !open, MessageBox/log error. Rel: Called post-adjust/clamp. |
| readSettingsFromFile() | Load/clamp. | Void. | If !open, log default, write. Read values; clamp (e.g., rows if !<5||>10: =10, log change); write clamped. LOG loaded. Rel: On start; ensures valid globals. |

### 3.3.6 Error Handling & Reporting
Detailed for robustness:

| Scenario               | Mechanism | Feedback |
|------------------------|-----------|----------|
| File Open Fail (write/read) | is_open check. | MessageBox "Failed!"; LOG error. |
| Incomplete equation.txt | Count/line mismatch in load. | MessageBox prompt regen; LOG incomplete/choice. |
| Invalid Settings Values | Clamp in read (e.g., prob if >0.5: =0.01). | LOG "changed from X to Y"; rewrite file. |
| Non-Int/Div0 in Validate | Return false if !int or len mismatch (div0 -> nan -> !int). | Silent rejection; not stored. |
| Recursion Depth Exceed | Len<=10; no issue. | N/A. |

## 3.4 Puzzle Generator Module (include/PuzzleGenerator.h)

### 3.4.1 File Overview
include/PuzzleGenerator.h defines class PuzzleGenerator for puzzle creation. Same includes; global puzzleGenerator. Private for state/helpers, public for start/get. Role: Transforms expressions into grid puzzle with unique solution. Reviewers note randomness (RNG for len/expr/priority) ensures variety; uniqueness check simulates partial solve.

Relationships: Privates (getRandom*/generate/check/finalize) chain: start calls generate (uses getRandom/cmp), then finalize (uses pq/check). Uses ExpressionManager globals (lists/filter).

### 3.4.2 Class Structure: PuzzleGenerator
Class with private struct RandomGrid (< operator for pq), members (grids/pq), priv funcs (helpers), public (start/get). No ctor. Encapsulation: Privates hide filling/hollow details; publics expose high-level.

### 3.4.3 Private Members and Their Roles
- `char puzzleGrid[15][15]`: Final puzzle state (#/./char).
- `char answerGrid[15][15]`: Filled original for test compare.
- `priority_queue<RandomGrid> randomGridPriorityQueue`: Max-heap ( < for desc randomValue) for hollow order.

Roles: Grids persist across gen/finalize; pq temp in finalize.

### 3.4.4 Private Functions and Relationships
Privates support: cmp for overlap, getRandom for selection (called in generate), generate fills, checkValidity simulates (called in finalize pq loop), finalize hollows/saves.

| Function Name          | Purpose | Parameters/Returns | Detailed Logic and Relationships |
|------------------------|---------|--------------------|----------------------------------|
| cmp(GenType x, y) | Overlap compat. | GenTypes; bool. | Same or (BOTH and !EMPTY). Time: O(1). Rel: In generate placement if existing type compatible. |
| getRandomExpressionLength(int remain) | Prob-based len. | Int; int (0/3/5+). | Count options; r=uniform_real; if r<prob and >=3:3; else adjust r, select 5-remain uniform. Default 0. Time: O(1). Rel: Called per placement attempt in generate. |
| getRandomValidExpression(int len, bitset mask) | Random from valid. | Int, bitset; string or "". | Count=mask.count(); if0 ""; uniform_int(0,count-1); traverse mask set bits to target index, return list[len][i]. Time: O(count). Rel: Called after filter in generate. |
| generatePuzzleGrid()   | Fill, count non-empty. | Int nonEmpty. | Init tempGrid '#', types EMPTY. While changes: for row/col cell if EMPTY, random dir, len=getRandomLength(remain space), build partial str from existing, filter mask, if .count()>0 pick random, place chars/update types if compat. Copy to grids, count !'. Retry if low. LOG grids. Time: O(rows*cols*attempts*filter). Rel: Core fill; uses privates for len/expr. |
| checkCellValidity(int x, y) | Unique after hollow? | Int; bool (hollowed). | Save orig; set #; for hor/vert eq (if ID>0): build str with #, filter mask; for code0-14 if !=orig and mask&filter[pos][code].any(): multi-sol, restore false. If unique, keep # true. Time: O(2*15*BITSET/64). Rel: Called per pq pop in finalize; simulates filter. |
| finalizePuzzleGrid()   | Hollow random, save. | Int 0. | LOG before grid; push non- . with randomValue (uniform INT_MAX); while pq: pop, checkValidity. LOG after; ofstream lines. Time: O(nonEmpty log + checks). Rel: Post-gen; uses check/pq. |

### 3.4.5 Public Functions and Relationships
| Function Name          | Purpose | Parameters/Returns | Detailed Logic and Relationships |
|------------------------|---------|--------------------|----------------------------------|
| startPuzzleGeneration() | Full loop. | Void. | While generate()<difficulty: retry (cout wait). Then finalize. Cout success. LOG start/complete. Rel: Entry; calls private gen/finalize. |
| getPuzzleCurrentChar(int x, y) | Grid access. | Int; char. | puzzleGrid[x][y]. Rel: For display/test. |
| getPuzzleOriginalChar(int x, y) | Original access. | Int; char. | answerGrid[x][y]. Rel: For verify in test. |

### 3.4.6 Error Handling & Reporting
| Scenario               | Mechanism | Feedback |
|------------------------|-----------|----------|
| Low Non-Empty          | Loop retry in start. | Cout "Generating..."; LOG retry count. |
| No Valid Expr          | .count()==0 in getRandom: skip place, continue attempts. | Silent; may lead to low coverage retry. |
| Hollow Not Unique      | check: restore orig. | Silent; LOG grids before/after show #/. |
| Save Fail              | No check on ofstream. | Potential silent; assume success, LOG saved. |

## 3.5 Game Engine Module (include/GameEngine.h)

### 3.5.1 File Overview
include/GameEngine.h defines class GameEngine for puzzle logic. Same includes; instantiated per use (in GameMenu/testing). Private for state/structs/funcs, public for init/access. Role: Core brain; loads grid, parses eqs, solves deductively. Reviewers note propagation: queue avoids recursion, bitsets fast narrow; unsolved detect post-solve.

Relationships: Privates (load/initExpressions/addQueue/checkSolvability/updateAnswer/solve/hasUnsolved) chain in calculateAnswers (add > solve (pop > update > check > re-add) > has). Public initializeGame orchestrates load/init/calculate.

### 3.5.2 Class Structure: GameEngine
Class with private structs (Position/Cell/Equation/CellQueue), members (eq arrays/grid/counts/queue), priv funcs, public funcs. No ctor. Encapsulation: Privates hide parse/propagate; publics expose init/mod.

### 3.5.3 Private Members and Their Roles
- `Equation horizontalEquations[3*105]`: Hor eqs (max 3 per row * maxn).
- `Equation verticalEquations[3*105]`: Vert.
- `Cell gamePuzzleGrid[105][105]`: Grid cells with state.
- `int horizontalEquationCount`: Hor total.
- `int verticalEquationCount`: Vert.
- `CellQueue solveQueue`: FIFO for singles.

Roles: Eqs store masks for filter; grid per-cell avail; queue for efficient propagate (add once, process).

### 3.5.4 Private Structures
- `Position`: {int x,y} coords; used in queue.
- `Cell`: Fields for chars/state/eqIDs/available[15]/count; init(char) sets state ( . EMPTY, # TO_FILL, else FIXED), avail true/15.
- `Equation`: str/index/start/end/validMask; init resets str/0, mask flip (all valid).
- `CellQueue`: data[maxn Position], front=1 rear=0; clear reset, now() front, push ++rear, pop ++front, empty front>rear.

Roles: Cell/Equation core data; queue stateful for solve.

### 3.5.5 Private Functions and Relationships
Privates: initExpressions parses into eqs/cells. load into grid. addQueue scans singles. checkSolvability recomputes avail from masks. updateAnswer sets char, narrows masks, rechecks eq cells. solve processes queue. hasUnsolved scans.

| Function Name          | Purpose | Parameters/Returns | Detailed Logic and Relationships |
|------------------------|---------|--------------------|----------------------------------|
| initializeExpressions() | Parse eqs. | Void. | For rows: scan non-empty runs, build Equation str/row/start/end/mask flip, ++count, set cell horID. Similar cols vert. LOG enter. Time: O(rows*cols). Rel: Called after load; sets IDs/masks for solve. |
| loadGameFromFile(string str) | Read grid. | String; void. | ifstream lines to grid[1..rows][1..cols], call Cell.init per char, update sizes from read. LOG. Time: O(rows*cols). Rel: First in initGame. |
| addCellsToSolveQueue() | Add singles. | Void. | Traverse grid: if TO_FILL, answer ' ', count==1, !visited: push Pos, visited=true. Time: O(rows*cols). Rel: Called start/end solve for new singles. |
| checkCellSolvability(int x, y) | Recompute avail. | Int; void. | Reset avail true/15. For hor/vert if ID>0: for code0-14: if mask & filter[len][rel pos][code] .any(): keep. Update count; if1, find i set, set answer/codeToChar. If0 LOG error. Time: O(2*15*BITSET/64). Rel: Called in update for eq cells; uses filter. |
| updateCellAnswer(Position pos, int i) | Set single, propagate. | Pos, code; void. | Set answer/current = codeToChar(i). For hor/vert: update eq str at rel pos, narrow mask &= filter[len][pos][i], for each eq cell call checkSolvability. Time: O(eq len * check time). Rel: Called in solve on single; triggers chain. |
| solvePuzzleAutomatically() | Propagate. | Bool true. | addQueue; while !empty: pos=pop, if count!=1 skip; find single i (loop avail), call updateAnswer. Re-addQueue. LOG complete. Time: O(updates * check). Rel: Core loop; uses privates for propagate. |
| hasUnsolvedCells()     | Detect unsolved. | Bool (has). | Traverse: if TO_FILL, answer ' ', count>=1: ++unsolved, append pos str. If >0 MessageBox warn/list, LOG. Time: O(rows*cols). Rel: Post-solve in calculate. |

### 3.5.6 Public Functions and Relationships
| Function Name          | Purpose | Parameters/Returns | Detailed Logic and Relationships |
|------------------------|---------|--------------------|----------------------------------|
| initializeGame(string str) | Full. | String; bool solv. | Reset counts; load; initExpressions; calculateAnswers. LOG. Rel: Entry; calls privates. |
| calculateAnswers()     | Solve/check. | Bool !unsolved. | addQueue; solve; hasUnsolved. Rel: Wrapper. |
| getCellState(int x, y) | State. | Int; CellState. | grid[x][y].cellState. Rel: UI check editable. |
| getCellCurrentChar(int x, y) | Current. | Char. | .currentChar. Rel: Display. |
| getCellAnswerChar(int x, y) | Answer. | Char. | .answerChar. Rel: Check/peek. |
| fillCell(int x, y, char ch) | User fill. | Int, char; void. | If TO_FILL: set currentChar=ch. Rel: In handleGame. |
| clearCell(int x, y)    | Reset. | Int; void. | If !#: set #, state TO_FILL. Rel: In handle C. |

### 3.5.7 Error Handling & Reporting
| Scenario               | Mechanism | Feedback |
|------------------------|-----------|----------|
| Unsolved               | hasUnsolved list/MessageBox. | LOG warn/positions. |
| Count==0 (Unsolvable Cell) | In check: LOG error. | Continue partial. |
| Load Invalid File      | Assume valid (no check chars/lines). | Potential garbage/crash; upstream validate. |
| Queue Overflow         | maxn buffer; no issue for 10x10. | N/A. |

## 3.6 Game Menu Module (include/GameMenu.h)

### 3.6.1 File Overview
include/GameMenu.h defines struct GameMenu for UI flow. Same includes; global gameMenu. Struct (all public) with ctor for init/log. Role: User interface; renders console screens, handles keys, integrates modules. Reviewers note stateful (selections/cursor); _kbhit/Sleep for responsive low-CPU input.

Relationships: Render/handle pairs per screen; handle calls module funcs (e.g., Game.initGame, testSystem.*). Ctor sets defaults; main loop calls based on currentScreen.

### 3.6.2 Struct Structure: GameMenu
Struct; no private. Members for state, funcs for ops.

### 3.6.3 Members and Their Roles
- `GameScreen currentScreen`: Flow control (MAIN_MENU default).
- `int menuSelection`: Main menu index (0 START-3 EXIT).
- `int aboutSelection`: Settings item.
- `int startMenuSelection`: Start menu (0 QUICK-2 BACK).
- `int curRow, curCol`: Game cursor (1,1 default).
- `string fileName`: Import temp.
- `GameEngine Game`: For puzzle.
- `testing testSystem`: For tests.

Ctor: LOG call, set defaults, LOG complete.

### 3.6.4 Functions and Relationships
Funcs: Render draw with cls/colors/cout; handle wait input, process keys, update state/call modules. Relationships: Handle uses _getch for arrows/ENTER/chars, calls render post-input if loop; integrates (e.g., handleGame calls Game.fill/clear/get).

| Function Name          | Purpose | Parameters/Returns | Detailed Logic and Relationships |
|------------------------|---------|--------------------|----------------------------------|
| renderMainMenu(int sel) | Draw main. | Int; void. | cls; cyan =; title; color options (14 sel,7 other); white hint. Time: O(1). Rel: Called in main switch. |
| handleMainMenuInput()  | Process keys. | Void. | _kbhit/Sleep; if arrow: inc/dec sel 0-3; ENTER: switch screen/menuSel (e.g., 0>START_MENU), LOG old/new. Rel: Updates currentScreen for loop. |
| renderIntroduction()   | Draw rules. | Void. | cls; cyan title; white rules (grid-filling, no leading0, len3=mid, fractions int). From PPT/code. Time: O(1). |
| handleIntroductionInput() | Back. | Void. | _getch; screen=MAIN_MENU, LOG. Rel: Simple wait. |
| renderSettingsMenu(int sel) | Draw params. | Int; void. | cls; cyan title; list items with values/arrows, 14 sel. Time: O(1). |
| handleSettingsInput()  | Adjust/save. | Void. | Arrows: inc/dec sel/item (clamp e.g. rows5-10); ENTER: writeSettings, back MAIN, LOG. Rel: Mod globals direct. |
| renderStartMenu(int sel) | Draw start. | Int; void. | Similar main; if sel1 prompt file. Time: O(1). |
| handleStartMenuInput() | Process. | Void. | Similar; if0 quick: PuzzleGen.start, Game.init("puzzle.txt"), screen=GAME; if1 cin file, if good init else MessageBox; if2 back. LOG. Rel: Calls modules. |
| renderGameScreen(int r,c,rows,cols) | Draw grid. | Ints; void. | cls; border; for cell: color by state (11 fixed,15 cursor,8 empty,7 editable); hints keys. If P toggle: blue answer. Time: O(rows*cols). |
| handleGameScreenInput() | Game keys. | Void. | _getch; WASD move clamp; digit/op: if TO_FILL and valid token: Game.fill; C: if !# Game.clear; P: toggle show (redraw); K: traverse TO_FILL, if current!=answer incorrect, MessageBox; ESC back START_MENU. LOG. Rel: Uses Game get/fill. |
| renderTestScreen()     | Draw tests. | Void. | cls; cyan =; yellow ===; white 1-5 choices. Time: O(1). |
| handleTestScreenInput() | Run tests. | Void. | _kbhit; if '1' testExpr (header/call); '2' testPuzzle (call/print grid); '3' cin file, testEngine (time/print grids); '4' cin iters, system_test; '5' back SETTINGS. Pause _getch, redraw. LOG. Rel: Calls testSystem. |
| showExitScreen()       | Credits. | Void. | cls; cyan =; title; white project/school/class/name/teacher from PPT; yellow press key; _getch. LOG enter. Rel: End call. |

### 3.6.5 Error Handling & Reporting
| Scenario               | Mechanism | Feedback |
|------------------------|-----------|----------|
| Invalid Key            | Ignore (only process known _getch). | Redraw/no action. |
| Import Not Found       | ifstream.good. | MessageBox error, return. |
| Incorrect on K         | Traverse compare. | MessageBox "Incorrect!". |
| Bounds Move            | Clamp curRow/Col 1-size. | Silent. |

## 3.7 Testing Module (include/Testing.h)

### 3.7.1 File Overview
include/Testing.h defines struct testing for validation. Same includes; instance in GameMenu. Public members/funcs. Role: Ensure correctness/performance; unit for components, system for pipeline. Reviewers note stateful arrays for slowest in system_test; times with GetTickCount for ms precision.

Relationships: Funcs call module methods (e.g., testGameEngine calls initGame), print with colors/grids. System_test loops gen/solve/compare.

### 3.7.2 Struct Structure: testing
Struct; all public. No ctor.

### 3.7.3 Members and Their Roles
- `ExpressionManager test_ExpressionManager`: Isolated for expr test.
- `PuzzleGenerator test_PuzzleGenerator`: For puzzle.
- `GameEngine test_GameEngine`: For engine.

Roles: Avoid global state interference.

### 3.7.4 Functions and Relationships
| Function Name          | Purpose | Parameters/Returns | Detailed Logic and Relationships |
|------------------------|---------|--------------------|----------------------------------|
| testExpressionManager() | Regen expr. | Void. | Cyan =; call regenerate; green complete. Rel: Unit. |
| testPuzzleGenerator()  | Gen puzzle. | Void. | Header; call start; yellow title; white loop print currentChar; green. Rel: Unit, uses getCurrent. |
| testGameEngine()       | Load/solve. | Void. | Header; yellow cin file; if !good MessageBox return; time initGame; print ms/file/current/answer grids (getCellCurrent/Answer); green. Rel: Unit, uses gets. |
| system_test(int iters) | Multi iter verify. | Int; void. | Header; init total/max=0, arrays[11][11] for slowest; for i: call Puzzle start, time Game init, +total, if >max update iter/time/arrays (getPuzzleOriginal/getCellAnswer); if any != fail red, print grids return. Yellow progress. Green summary avg/max, slowest grids/status Accept. Rel: System; compares gen/solve. |

### 3.7.5 Error Handling & Reporting
| Scenario               | Mechanism | Feedback |
|------------------------|-----------|----------|
| File Not Found         | good check. | MessageBox, return. |
| Mismatch Fail          | Grid loop compare. | Red FAILED, print grids. |
| Invalid cin            | No check; crash if non-int. | Assume valid input. |

## 3.8 Main Program Module (main.cpp)

### 3.8.1 File Overview
main.cpp entry; includes all, std. Role: Init/run/clean. No logic; delegates.

### 3.8.2 Main Function Details
- rng.seed(time(nullptr))
- LOG start/check setting
- expressionManager.readSettings
- loadExpressions
- hideCursor
- while currentScreen !=EXIT: switch screen, call GameMenu render/handle
- showCursor
- gameMenu.showExit
- LOG.close
- return 0

Time: Loop until exit; each iteration render/input.

### 3.8.3 Relationships with Other Modules
- Init: ExpressionManager load.
- Loop: GameMenu currentScreen/render/handle (which call others).
- End: GameMenu show.

### 3.8.4 Error Handling & Reporting
| Scenario               | Mechanism | Feedback |
|------------------------|-----------|----------|
| Missing setting        | read creates. | LOG defaults. |
| Input Hang             | _kbhit/Sleep in handle. | Responsive. |
| Exit Clean             | Close LOG/show cursor. | N/A. |

# File Formats and Contents

This section explains the three key data files: equation.txt, setting.txt, puzzle.txt. Each is plain text, generated/loaded by the program. Formats are strict; invalid can cause crashes (detailed in troubleshooting). Contents from provided <DOCUMENT> are analyzed.

## 4.1 equation.txt Format and Content
equation.txt stores valid expressions by length, used as database for puzzles. Format:
- **Structure**:

  Sections by expression length (3 to 10), each starting with length (e.g., 3).

  Followed by expression strings (e.g., 0=0, 1+1=2), one per line.

  Section ends with -1.

  Final block (after -1): Summary stats (not read by program).

- **Summary Block**:

  Format: length count1 count2 .

  count1: Number of valid expressions.

  count2: Total attempts (reference only).

Representation: Expressions are left op = right num, valid int. Used to populate equationList[ ], filter. 

## 4.2 setting.txt Format and Content
setting.txt holds configs, 4 lines:
- Line 1: CURRENT_GRID_ROWS (int, 5-10)
- Line 2: CURRENT_GRID_COLS (int, 5-10)
- Line 3: puzzleDifficulty (int, 10 to grid/2 + min)
- Line 4: LENGTH_3_PROBABILITY (double, 0-0.5)

From provided:
- 10
- 10
- 50
- 0.05

Representation: Default/med difficulty 10x10 grid, 5% short expr. If missing, defaults used and file created. Invalid clamped on load.

## 4.3 puzzle.txt Format and Content
puzzle.txt is grid, each line a row (no spaces, exact cols chars). Chars: digits0-9, ops+-*/=, # (fillable), . (empty). Must have rows lines, each cols chars; last line ends with newline or may miss (crash on load).

From provided:
- 10 lines for 10x10:

  ```text3###5#28.#
  ..#.#.#..*
  2#9##1-7#2
  #.#.#.8..#
  2.4.8.#..8
  #.#...9...
  2.....#...
  8..#1#5##.
  #.........
  #..9#4##..
  ```

  

Representation: Puzzle with # to fill (e.g., first "3###5#28.#" – partial eqs), . empty. Generated to have unique solution; invalid (e.g., bad chars, uneven lines) causes load issues (partial grid, out-of-bounds).

# User Acceptance Tests

## 5.1 Test Scenarios

This section outlines user acceptance test scenarios to validate the functionality, usability, and reliability of the **Cross Nerdle** program. Each test scenario is designed to simulate real user interactions with the console-based interface, covering key functionalities such as startup, navigation, gameplay, settings adjustments, testing, and error handling. Tests are structured to ensure the program meets its objectives for end users (players), developers, testers, and technical reviewers. Expected outcomes are derived from the program’s intended behavior as described in the provided documentation and code, with clear pass/fail criteria. All tests assume a Windows environment with a functional main.exe and necessary files (equation.txt, setting.txt, puzzle.txt).

| Test ID | Scenario | User Input | Expected Outcome | Pass/Fail Criteria |
| --- | --- | --- | --- | --- |
| UAT-01 | **Program Startup** | Run main.exe | Program initializes, loads setting.txt and equation.txt (or generates defaults if missing), displays main menu with "START GAME" highlighted, and logs startup in LOG.txt. | Pass: Main menu displays with correct options; LOG.txt contains startup entries (e.g., "GameMenu: Constructor called"). Fail: Program crashes, files not loaded, or menu not displayed. |
| UAT-02 | **Main Menu Navigation** | Press UP/DOWN keys, then ENTER on "INTRODUCTION" | Highlight moves between options (0-3); ENTER on "INTRODUCTION" switches to introduction screen with rules displayed. LOG.txt records screen change (e.g., "screen changed from MAIN_MENU to INTRODUCTION"). | Pass: Highlight moves correctly; introduction screen shows rules; LOG.txt updated. Fail: Incorrect highlight, no screen change, or missing log. |
| UAT-03 | **View Introduction** | From introduction screen, press any key | Displays game rules (e.g., "no leading zeros," "valid characters: 0-9, +-\*/=") and cell states (color-coded: empty, fillable, fixed). Any key returns to main menu; LOG.txt records transition. | Pass: Rules and cell states displayed clearly; returns to main menu; LOG.txt updated. Fail: Incomplete rules, no return, or missing log. |
| UAT-04 | **Adjust Settings** | Select "SETTINGS," navigate to "Rows" using UP/DOWN, press LEFT/RIGHT to adjust, press ENTER | Settings menu shows current values (e.g., Rows: 10, Difficulty: 50); LEFT decreases Rows to 9, updates difficulty to (9\*cols)/2; ENTER saves to setting.txt, returns to main menu. LOG.txt records changes (e.g., "Grid rows changed from 10 to 9"). | Pass: Values adjust within bounds (Rows 5-10), saved correctly, menu returns; LOG.txt updated. Fail: No update, out-of-bounds values, or crash. |
| UAT-05 | **Quick Start Game** | Select "START GAME," choose "Quick Start," press ENTER | Generates puzzle.txt, initializes game, displays 10x10 grid with color-coded cells (gray empty, white fillable, blue fixed), cursor at (1,1). LOG.txt records puzzle generation and game start. | Pass: Grid displays with correct colors; cursor at (1,1); puzzle.txt created; LOG.txt updated. Fail: No grid, incorrect colors, or missing log. |
| UAT-06 | **Import Custom Puzzle** | Select "START GAME," choose "Import Puzzle," enter "puzzle.txt," press ENTER | If puzzle.txt exists, loads and displays grid; otherwise, shows MessageBox "File not found! Import failed." and returns to start menu. LOG.txt records attempt. | Pass: Valid file loads grid; invalid file shows error and returns; LOG.txt updated. Fail: Crash on invalid file or no error message. |
| UAT-07 | **Grid Navigation** | In game screen, press WASD keys | Cursor moves within grid bounds (1 to CURRENT_GRID_ROWS/COLS); e.g., W moves up (min 1), S moves down (max rows). Screen updates cursor position (yellow highlight). LOG.txt records movements. | Pass: Cursor moves correctly, stays in bounds, screen updates; LOG.txt updated. Fail: Cursor moves out of bounds or no update. |
| UAT-08 | **Fill Cell** | On a fillable cell (#), press '3' | If cell is CELL_TO_FILL, updates to '3'; screen shows filled cell (green). LOG.txt records fill (e.g., "User filled cell (1,1) with '3'"). Non-fillable cells ignore input. | Pass: Fillable cell updates; non-fillable ignored; LOG.txt updated. Fail: Incorrect cell update or no log. |
| UAT-09 | **Clear Cell** | On a filled cell (e.g., '3'), press C | Resets cell to '#'; screen updates (white underscore). LOG.txt records clear (e.g., "User cleared cell (1,1), reset to '#'"). Already '#' cells ignore input. | Pass: Filled cell resets; '#' cells unchanged; LOG.txt updated. Fail: Incorrect reset or no log. |
| UAT-10 | **Check Solution** | Fill cells (e.g., correct: '3' in #, incorrect: '4' in #), press K | Highlights fillable cells: green for correct (matches answer), red for incorrect. If all correct, shows "You are win!" MessageBox, returns to main menu. LOG.txt records check and result. | Pass: Correct/incorrect cells highlighted; victory message on all correct; LOG.txt updated. Fail: Incorrect highlights, no message, or crash. |
| UAT-11 | **View Answer** | Press P, then any key | Fillable cells show answers (blue); key press restores current grid. LOG.txt records answer reveal (e.g., "User pressed P, starting to reveal answer"). | Pass: Answers shown in blue, grid restored; LOG.txt updated. Fail: No answers shown or grid corrupted. |
| UAT-12 | **Test Expression Manager** | In settings, select "TEST ENTRY," press '1' | Runs testExpressionManager(), regenerates equation.txt, displays "Expression file regeneration completed successfully." LOG.txt records test. | Pass: equation.txt regenerated, success message shown; LOG.txt updated. Fail: No regeneration or crash. |
| UAT-13 | **Test Puzzle Generator** | In test menu, press '2' | Runs testPuzzleGenerator(), generates puzzle, displays grid. LOG.txt records generation. | Pass: Grid displayed, puzzle.txt updated; LOG.txt updated. Fail: No grid or crash. |
| UAT-14 | **Test Game Engine** | In test menu, press '3', enter "puzzle.txt" | If file exists, runs testGameEngine(), solves puzzle, shows time and grids (current/answer). If file missing, shows MessageBox error. LOG.txt records test. | Pass: Valid file shows grids and time; invalid file shows error; LOG.txt updated. Fail: Crash or incorrect output. |
| UAT-15 | **System Test** | In test menu, press '4', enter "10" | Runs system_test(10), generates/solves 10 puzzles, shows progress, total/average/max time, slowest puzzle/answer grids, and "Accept" status if all pass. LOG.txt records iterations. | Pass: All iterations complete, correct stats/grids shown; LOG.txt updated. Fail: Test fails, crashes, or incorrect stats. |
| UAT-16 | **Exit Program** | In main menu, select "EXIT," press ENTER | Shows exit screen with project details (e.g., "SCHOOL: ###"), waits for key, closes program. LOG.txt records exit. | Pass: Exit screen shown, program closes; LOG.txt updated. Fail: No exit screen or crash. |
| UAT-17 | **Invalid Input Handling** | In test menu, press invalid key (e.g., '6') | Ignores invalid key, redisplays test menu. LOG.txt records input attempt. | Pass: Invalid key ignored, menu redrawn; LOG.txt updated. Fail: Crash or unexpected action. |
| UAT-18 | **File Load Error** | In game start, import nonexistent "bad.txt" | Shows MessageBox "File not found! Import failed.", returns to start menu. LOG.txt records error. | Pass: Error message shown, menu returned; LOG.txt updated. Fail: Crash or no error message. |
| UAT-19 | **Console Resize Handling** | Resize console window during game | Grid display may misalign (known issue, see troubleshooting). Program continues running, accepts input. | Pass: Program remains responsive despite misalignment. Fail: Crash or input failure. |
| UAT-20 | **Multi-Solution Check** | Fill grid with multiple valid solutions (e.g., ##2=6 as 3\*2=6 or 4+2=6), press K | Highlights incorrect cells (red) if they don’t match intended answer, even if valid equation. LOG.txt records check. | Pass: Detects non-unique cell solutions, highlights correctly; LOG.txt updated. Fail: Accepts multiple solutions or crashes. |

**Notes for Reviewers:**

- Tests cover all major user interactions from startup to exit, ensuring usability for players (intuitive UI, clear feedback) and reliability for testers/reviewers (logging, error handling).
- Each test verifies LOG.txt updates for traceability, critical for debugging and evaluation.
- Scenarios address known issues (e.g., multi-solution puzzles, file errors) from the provided documentation, ensuring alignment with program behavior.
- Tests assume default settings (10x10 grid, 50 difficulty, 0.05 length-3 probability) unless specified.
- Improvements (e.g., input validation, resize detection) are noted in the troubleshooting section to address limitations like crashes on invalid input or UI misalignment.

# Troubleshooting and Common Issues

This chapter details potential problems, causes, symptoms (e.g., from LOG/crash), and solutions. Based on code analysis; program robust but crashes on invalid inputs/files (no extensive validation).

- **Infinite Loops in Generation**: While loops in generatePuzzleGrid may loop indefinitely if no valid expressions fit due to overlaps or constraints.
  **Improvement**: Add a maximum retry counter with fallback to regenerate the grid.

- **Invalid Testing Inputs**: cin >> iterations in system_test lacks validation; non-integer input causes cin failure, leading to crashes or junk behavior.
  **Improvement**: Use try-catch or cin.fail() with a loop for valid integer re-entry.

- **UI Redraw on Resize**: Console resizing disrupts grid alignment in renderGameScreen; no event detection for redraw.
  **Improvement**: Monitor window size changes via Windows API and trigger redraw.

- **File Corruption/Truncation**: Program prompts for regeneration of equation.txt but may crash if declined; no automatic validation on load for puzzle.txt or setting.txt.
  **Improvement**: Add file integrity checks (e.g., line counts, character validation) before loading, with fallback to defaults if corrupted.

- **Multi-Solution Puzzles Despite Unique Overall Solution:** Solver fails if individual unfilled cells have multiple possible fills (e.g., ##2=6 allows 3*2=6 or 4+2=6), violating solvability rules even if puzzle has one global solution. 

  **Improvement:** Add advanced uniqueness checks during hollowing to ensure per-cell uniqueness.

# Appendix

## 7.1 File List
See 2.3; all in root/include.

## 7.2 Key Constants and Enums
See 3.1.2/3.2.2.

## 7.3 Core Data Structures
See appendix in previous; Cell/Equation etc.

## 7.4 Module Dependency Diagram

```mermaid
graph TD
    Globals[include/Globals.h] --> Utils[include/Utils.h]
    Globals --> Expr[include/ExpressionManager.h]
    Globals --> Engine[include/GameEngine.h]
    Utils --> Menu[include/GameMenu.h]
    Utils --> Test[include/Testing.h]
    Expr --> Puzzle[include/PuzzleGenerator.h]
    Expr --> Engine
    Puzzle --> Engine
    Engine --> Menu
    Engine --> Test
    Menu --> Test
    Main[main.cpp] --> Globals
    Main --> Utils
    Main --> Expr
    Main --> Engine
    Main --> Menu
    Main --> Test
    Main --> Puzzle
    subgraph Foundational
        Globals
        Utils
    end
    subgraph Core Logic
        Expr
        Puzzle
        Engine
    end
    subgraph User Facing
        Menu
        Test
    end
    Main -->|Orchestrates| Foundational
    Main -->|Initializes| Core_Logic
    Main -->|Loops on| User_Facing
```
*Figure 1: Module Dependency Diagram*

Diagram shows flow: Main starts Foundational (globals/utils), inits Core (expr/puzzle/engine), loops User (menu/test). Arrows: deps (e.g., Puzzle uses Expr data). Subgraphs group layers for clarity.

```mermaid
mindmap
  root[CROSS NERDLE Features]
    Modular_Design[Low-Coupling Design]
      ExpressionManager[ExpressionManager]
      PuzzleGenerator[PuzzleGenerator]
      GameEngine[GameEngine]
      Files[Files]
        equation_txt[equation.txt]
        setting_txt[setting.txt]
        puzzle_txt[puzzle.txt]
    Expression_Processing[Efficient Expressions]
      validateExpression[validateExpression]
      generateExpression[generateExpressionCandidates]
      expressionFilter[expressionFilter]
    Auto_Solve[Fast Auto-Solve]
      validMask[validMask]
      Traversal[Targeted Traversal]
      Propagation[Constraint Propagation]
    Puzzle_Generation[Puzzle Generation]
      Initial_Grid[Initial Grid]
      Hollowing[Hollowing]
    User_Interface[User Interface]
      Interface[Color-coded Interface]
      Keys[Assistance Keys]
    Logging[Traceable Logging]
      LOG_txt[LOG.txt]
```

