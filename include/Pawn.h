#ifndef PAWN_H
#define PAWN_H

#include "Piece.h"

class Pawn : public Piece
{
public:
    Pawn(bool color, Location loc) : Piece(color, loc)
    {
    }

    // implement move of king
    int isValidMove(Location dest, const Board& board) const override;
    char getType() const override;
};

#endif