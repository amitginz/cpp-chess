#include "King.h"

#include <cmath>  //std::abs

int King::isValidMove(Location dest, const Board& board) const
{
    (void)board;  // suppress unused parameter warning
    // illeagal -move to the same square
    if (dest._row == _loc._row && dest._col == _loc._col)
    {
        return 6;
    }
    // calc absoulute way
    int rowDiff = std::abs(dest._row - _loc._row);
    int colDiff = std::abs(dest._col - _loc._col);
    // king moves at most one step
    if (rowDiff <= 1 && colDiff <= 1)
    {
        return 0;  // leagal move for king
    }
    return 6;  // ILLEGAL_MOVE
}

char King::getType() const
{
    return _color ? 'K' : 'k';  // K white ,k for black
}