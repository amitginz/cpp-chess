# Chess Game — C++ Polymorphism Exercise

## What did I build?

A two-player chess game in C++ that runs on a provided graphical engine.
The program validates moves and returns response codes to the engine.

### Classes I created:
- `Piece` — abstract base class with pure virtual `isValidMove()`
- `Board` — holds the 8x8 grid, manages turns, validates moves
- `Pawn`, `Rook`, `Knight`, `Bishop`, `Queen`, `King` — each inherits from `Piece`

---

## How does it work?

### Class hierarchy
`Piece` is the abstract base. Every piece holds its color, location,
and implements `isValidMove(Location dest, const Board& board)`.
`Board` holds a 2D array of `unique_ptr<Piece>`.

### Move validation (in `Board::makeMove`)
1. Check source square is not empty
2. Check source piece belongs to current player
3. Check destination is not occupied by own piece
4. Call `piece->isValidMove()` — each piece implements its own logic
5. Simulate the move on the board
6. Check if current player's king is now in check — if so, undo and reject
7. Check if opponent's king is in check — return CHECK if so

### Check detection
`isSquareThreatened(Location, color)` iterates over all opponent pieces
and checks if any of them can legally move to the given square.
This is used both to detect check after a move and to prevent the king
from moving into a threatened square.

### Edge cases handled
- Pawn direction: white moves toward higher row indices, black toward lower
- Pawn cannot eat straight ahead, only diagonal
- Pawn double step only from starting row, with both squares empty
- King cannot move to a threatened square
- Move that leaves own king in check is rejected (with board undo)

---

## How to run

```bash
cmake -S . -B build
cmake --build build
./build/Chess          # default depth = 2
./build/Chess 3        # depth = 3 (slower, stronger)
```

Enter moves in format `e2e4` (source square + destination square).
White plays first (capital letters), black second (small letters).
Type `exit` to quit.

---

## MoveAdvisor — Minimax Algorithm

### What it does

Before every turn, `MoveAdvisor::recommendMoves` prints the 3 best moves for the current player using the **Minimax** algorithm.

### Algorithm

Minimax models two rational players: the **Maximizer** (current player, wants the highest score) and the **Minimizer** (opponent, wants the lowest score for us).

1. For each legal move of the current player (depth 0), simulate the resulting board.
2. Recursively let the opponent pick their best response (depth 1 = Minimizer).
3. Then recursively let us pick our best counter-response (depth 2 = Maximizer).
4. The score bubbles back up: the maximizer keeps the highest child score, the minimizer keeps the lowest.
5. The top 3 moves by final score are stored in a `MyPriorityQueue<ChessMove, MyChessComparator>` and printed via `operator<<`.

**Board evaluation** (`evaluateBoard`) at the leaf nodes:
- Each piece has a material value (Pawn=10, Knight/Bishop=30, Rook=50, Queen=90, King=900).
- Our pieces add to the score; opponent pieces subtract.
- If one of our pieces is threatened by an enemy piece, half its value is deducted (danger penalty).

**Depth** is configurable via command-line argument (default = 2):
- `depth=0` — immediate evaluation only (no lookahead)
- `depth=1` — our move + opponent's best reply
- `depth=2` — our move + opponent's reply + our best counter

### Complexity

Let **b** = branching factor (legal moves per position, ~20–30 in chess) and **d** = depth.

| Component | Cost |
|---|---|
| Minimax nodes visited | O(b^d) |
| Board evaluation per node | O(64) |
| **Total** | **O(64 · b^d)** |

At the default depth of 2 and b ≈ 30: roughly **57,600** evaluations per turn.
At depth 3: ~1,728,000 — noticeably slower.

Space complexity: O(d) stack frames (no extra board storage beyond the recursion depth).