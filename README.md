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
./build/chess
```

Enter moves in format `e2e4` (source square + destination square).
White plays first (capital letters), black second (small letters).
Type `exit` to quit.