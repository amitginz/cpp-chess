#ifndef KNIGHT_H
#define KNIGHT_H

#include "Piece.h"

class Knight : public Piece
{
public:
    Knight(bool color, Location loc) : Piece(color, loc)
    {
    }

    // implement move of king
    int isValidMove(Location dest, const Board& board) const override;
    char getType() const override;
};

#endif