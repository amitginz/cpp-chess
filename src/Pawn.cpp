#include "Pawn.h"

#include "Board.h"

int Pawn::isValidMove(Location dest, const Board& board) const
{
    // direction is important
    int rowDiff = dest._row - _loc._row;
    int colDiff = std::abs(dest._col - _loc._col);

    //
    int direction = _color ? 1 : -1;
    int startRow = _color ? 1 : 6;  // start row by color

    // move forward
    if (colDiff == 0 && rowDiff == direction)
    {
        if (board.getPieceAt(dest) == nullptr)
        {
            return 0;  // leagal-move to empty squre
        }
        return 6;  // blocked -pawn cant eat straight
    }

    // move forword-double step
    if (colDiff == 0 && rowDiff == 2 * direction && _loc._row == startRow)
    {
        Location middleStep = {_loc._col, _loc._row + direction};
        if (board.getPieceAt(dest) == nullptr && board.getPieceAt(middleStep) == nullptr)
        {
            return 0;  // legal -two moves is ok
        }
        return 6;  // two moves isn't avilable
    }

    // eat in diagonal
    if (colDiff == 1 && rowDiff == direction)
    {
        if (board.getPieceAt(dest) != nullptr)
        {
            // board allready empty -our apponent made it clear
            return 0;  //
        }
        return 6;  // pawn can't move diagonal to empty squre
    }

    return 6;  // any other case isn't good togo
}

char Pawn::getType() const
{
    return _color ? 'P' : 'p';  // P for white, p for black
}