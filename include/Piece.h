#ifndef PIECE_H
#define PIECE_H

#include <iostream>
#include <string>

// forword decleration
class Board;
struct Location
{
    int _col;
    int _row;
};

class Piece
{
protected:  // for other classes can use the fields of class
    bool _color;
    Location _loc;

public:
    // constructor with color and location
    Piece(bool color, Location loc) : _color(color), _loc(loc)
    {
    }

    virtual ~Piece() = default;
    // pure virtual function
    virtual int isValidMove(Location dest, const Board& board) const = 0;
    // getters
    bool getColor() const
    {
        return _color;
    }
    virtual char getType() const = 0;
    virtual void setLocation(Location loc)
    {
        _loc = loc;
    }
};

#endif