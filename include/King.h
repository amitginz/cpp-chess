#ifndef KING_H
#define KING_H

#include "Piece.h"

class King : public Piece
{
public:
    King(bool color, Location loc) : Piece(color, loc)
    {
    }

    // implement move of king
    int isValidMove(Location dest, const Board& board) const override;
    char getType() const override;
};

#endif