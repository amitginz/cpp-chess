#include "Knight.h"

#include "Board.h"
int Knight::isValidMove(Location dest, const Board& board) const
{
    (void)board;  // suppress unused parameter warning
    int rowDiff = std::abs(dest._row - _loc._row);
    int colDiff = std::abs(dest._col - _loc._col);

    // L move
    if ((rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2))
    {
        return 0;  // we allready checked if there is player there
    }

    return 6;  // illeagal knight move
}

char Knight::getType() const
{
    return _color ? 'N' : 'n';  // N for white, n for black
}