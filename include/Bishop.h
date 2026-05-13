#ifndef BISHOP_H
#define BISHOP_H

#include "Piece.h"

class Bishop : public Piece
{
public:
    Bishop(bool color, Location loc) : Piece(color, loc)
    {
    }

    // implement move of king
    int isValidMove(Location dest, const Board& board) const override;
    char getType() const override;
};

#endif