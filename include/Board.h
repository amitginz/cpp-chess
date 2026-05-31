#ifndef BOARD_H
#define BOARD_H

#include <memory>
#include <string>

#include "Piece.h"

class Board
{
private:
    std::unique_ptr<Piece> _board[8][8];
    bool _isWhiteTurn;

public:
    // reset board by string
    Board(std::string boardConfig);
    // copy constructor
    Board(const Board& other);

    // get string of moving  and return result code
    int makeMove(std::string moveStr);

    // help function to check board state
    bool isSquareThreatened(Location loc, bool attackerColor) const;
    Piece* getPieceAt(Location loc) const;

    Location findKing(bool color) const;

    bool isWhiteTurn() const
    {
        return _isWhiteTurn;
    }
};

#endif
