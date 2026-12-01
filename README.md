# Castle Defense

A C++ battle simulation for the Data Structures & Algorithms course. Four towers defend a castle against waves of enemies across four regions (A, B, C, D), built using custom data structures from scratch (no STL) and `CMUgraphicsLib`.

## How It Works

The castle has 4 towers guarding regions `A -> B -> C -> D -> A` clockwise. Enemies arrive at distance `60` and move toward their region's tower (stopping at distance `2`). At each time step:

1. Arriving enemies enter their region's active list.
2. Enemies whose freeze time ended become active again.
3. Active enemies ready to act perform their action (attack, heal, or freeze).
4. Alive, unfrozen towers pick up to `N` targets by priority and fire bullets or ice (ice shots are random and capped at 20% of total shots).
5. Enemies with health `<= 0` are moved to the killed list.
6. If a tower is destroyed, its active and incoming enemies are moved clockwise to the next alive tower.
7. Remaining enemies move 1 meter closer (or every 2 steps if below 50% health).

The game ends in **WIN** (all enemies killed), **LOSS** (all 4 towers destroyed), or **DRAWN** (stalemate / step limit reached).

## Enemy Types

- **1 - Fighter:** Damages the tower (`K * Power / Distance`, with `K = 0.5` when below half health).
- **2 - Healer:** Heals nearby allies in the same region within 2 meters (`Power / Distance`, capped at original health). Healers cannot exceed 20% of total enemies.
- **3 - Freezer:** Throws ice onto the tower (`Power / Distance`). Once accumulated ice reaches `10`, the tower freezes for 1 step.
- **4 - Assassin (Bonus):** Damages the tower and hides for 3 steps, becoming untargetable while hidden.
- **5 - Vampire (Bonus):** Damages the tower and heals itself by the damage dealt.

## Data Structures Used (`DS/`)

- **Inactive enemies:** `Queue<Enemy*>` (singly-ended FIFO backed by our doubly linked list). Input is sorted by arrival time, so enqueue/dequeue and checking arrivals at the front are `O(1)`.
- **Active enemies:** `doubleLinkedList<Enemy*> active[4]` (one list per region) for `O(1)` insertion and `O(1)` node removal when an enemy dies.
- **Killed enemies:** `doubleLinkedList<Enemy*>` stored in kill-time (`KTS`) order. Ties within the same step are sorted by First-Shot Delay (`FD`) using insertion sort (`SortByFD`).
- **Towers & counters:** Fixed arrays of size 4 (`towers[4]`, `killedCount[4]`).

## Project Structure

- `main.cpp` - Mode prompt, input/output file selection, and starting the simulation
- `Battle/` - Main simulation loop, step logic, and status bar updates
- `Castle/` & `Tower/` - Tower state, target priority, firing, and clockwise region lookup
- `Castle-Defense/` - `Defs`, abstract `Enemy` class, and enemy subclasses (`Fighter`, `Healer`, `Freezer`, `Assassin`, `Vampire`)
- `DS/` - `Node`, `doubleLinkedList`, `Queue`, and `SortHelper`
- `EnemyLists/` - Manages all enemy pointers across inactive, active, and killed lists
- `Loader/` - Input file parser and validator (`FileLoader`)
- `Output/` - Output file generator (`OutputWriter`)
- `GUI/` & `CMUgraphicsLib/` - Graphics window and drawing routines
- `TestCases/` - Phase 1 and Phase 2 test scenarios

## Modes

- **Interactive (`1`):** Draws the castle, enemies (colored by type), and per-region status bar each step, waiting for a mouse click to advance. Also writes the output file at the end.
- **Silent (`2`):** Runs without opening the graphics window and writes only the output file.

## Input & Output Format

Input file:
```text
TH N TP
S TYP T H POW RLD REG
...
-1
```

Output file:
- Killed enemies (`KTS  S  FD  KD  LT`), sorted by `KTS` then `FD`
- Total damage taken by each tower (`T1  T2  T3  T4`)
- Result (`Game is WIN`, `Game is LOSS`, or `Game is DRAWN`)
- Summary statistics (total/killed/alive counts and average `FD` and `KD`)

## Running the Project

1. Open `Castle-Defense.sln` in Visual Studio (`x64` or `Win32`).
2. Build and run (`Ctrl + F5`).
3. Choose mode `1` or `2`, then enter an input file (e.g. `TestCases/Case3_StrongEnemy_StrongCastle_WIN.txt`) and output file name (e.g. `output.txt`).

## Test Cases (`TestCases/`)

- `Case1_WeakEnemy_WeakCastle_WIN.txt` (WIN)
- `Case2_Moderate_WIN.txt` (WIN)
- `Case3_StrongEnemy_StrongCastle_WIN.txt` (WIN)
- `Case4_StrongEnemy_WeakCastle_LOSS.txt` (LOSS - towers fall sequentially A -> B -> C -> D)
- `Case5_StrongEnemy_StrongCastle_LOSS.txt` (LOSS - heavy wave)
- `Case6_Stalemate_DRAWN.txt` (DRAWN)

## Team Members

- [Mohamed Ahmed](https://github.com/Mohamed-SayedAlAhl)
- [Salwa Abdelfatah](https://github.com/salwaabdelfatah)
- [Shahd Yassin](https://github.com/shahdyassin)
- [Abdelfatah](https://github.com/abdoooooo90)