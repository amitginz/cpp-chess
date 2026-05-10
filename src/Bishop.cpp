#include "Bishop.h"

#include <cmath>  //std::abs

#include "Board.h"

int Bishop::isValidMove(Location dest, const Board& board) const
{
    // calc absoulute way
    int rowDiff = std::abs(dest._row - _loc._row);
    int colDiff = std::abs(dest._col - _loc._col);

    if (rowDiff != colDiff || rowDiff == 0)
    {
        return 6;  // illegal_move
    }
    int rowStep = (dest._row > _loc._row) ? 1 : -1;
    int colStep = (dest._col > _loc._col) ? 1 : -1;

    int currRow = _loc._row + rowStep;
    int currCol = _loc._col + colStep;

    while (currRow != dest._row || currCol != dest._col)
    {
        Location checkLoc = {currCol, currRow};

        // if we find some tool in place
        if (board.getPieceAt(checkLoc) != nullptr)
        {
            return 6;  // way closed
        }

        currRow += rowStep;
        currCol += colStep;
    }

    // if we made it to here ,way is open
    return 0;
}

char Bishop::getType() const
{
    return _color ? 'B' : 'b';  // B for white b for black
}