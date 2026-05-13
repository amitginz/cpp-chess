#include "Rook.h"

#include "Board.h"
int Rook::isValidMove(Location dest, const Board& board) const
{
    // if movement isn't in line
    if (_loc._col != dest._col && _loc._row != dest._row)
    {
        return 6;
    }

    int rowStep = (dest._row > _loc._row) ? 1 : (dest._row < _loc._row ? -1 : 0);
    int colStep = (dest._col > _loc._col) ? 1 : (dest._col < _loc._col ? -1 : 0);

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

char Rook::getType() const
{
    return _color ? 'R' : 'r';  // R for white, r for black
}