#ifndef QUEEN_H
#define QUEEN_H

#include "Piece.h"

class Queen : public Piece
{
public:
    Queen(bool color, Location loc) : Piece(color, loc)
    {
    }

    // implement move of king
    int isValidMove(Location dest, const Board& board) const override;
    char getType() const override;
};

#endif