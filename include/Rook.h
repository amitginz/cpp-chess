#ifndef ROOK_H
#define ROOK_H

#include <memory>
#include <string>

#include "Piece.h"

class Rook : public Piece
{
public:
    // use piece constructor for pass data
    Rook(bool color, Location loc) : Piece(color, loc)
    {
    }

    // implement function for rock
    int isValidMove(Location dest, const Board& board) const override;
    char getType() const override;
};
#endif