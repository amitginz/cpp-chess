#include "Knight.h"

#include "Board.h"
#include "Piece.h"
int Knight::isValidMove(Location dest, const Board& board) const
{
    int rowDiff = std::abs(dest._row - _loc._row);
    int colDiff = std::abs(dest._col - _loc._col);
    Piece* targetpiece = board.getPieceAt(dest);
    // L move
    if ((rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2))
    {
        if (targetpiece == nullptr)
        {
            return 0;  // we allready checked if there is player there
        }
        if (targetpiece->getColor() == this->_color)
        {
            return 6;  // blocked -we cant lend on our pieace
        }
        return 0;  // piece of our enemy -we can eat
    }

    return 6;  // illeagal knight move
}

char Knight::getType() const
{
    return _color ? 'N' : 'n';  // N for white, n for black
}