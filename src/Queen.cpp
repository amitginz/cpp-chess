#include "Queen.h"

#include <cmath>  //std::abs

#include "Board.h"

int Queen::isValidMove(Location dest, const Board& board) const
{
    int rowDiff = std::abs(dest._row - _loc._row);
    int colDiff = std::abs(dest._col - _loc._col);

    // check if play is is ok to the queen
    bool isStraight = (_loc._row == dest._row || _loc._col == dest._col);
    bool isDiagonal = (rowDiff == colDiff);

    if (!isStraight && !isDiagonal)
    {
        return 6;  // illegal_move
    }

    if (rowDiff == 0 && colDiff == 0)
        return 6;  // didnt move

    int rowStep = (dest._row > _loc._row) ? 1 : (dest._row < _loc._row ? -1 : 0);
    int colStep = (dest._col > _loc._col) ? 1 : (dest._col < _loc._col ? -1 : 0);

    int currRow = _loc._row + rowStep;
    int currCol = _loc._col + colStep;

    while (currRow != dest._row || currCol != dest._col)
    {
        if (currRow < 0 || currRow > 7 || currCol < 0 || currCol > 7)
            break;

        Location checkLoc;
        checkLoc._col = currCol;
        checkLoc._row = currRow;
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

char Queen::getType() const
{
    return _color ? 'Q' : 'q';  // Q for white, q for black
}