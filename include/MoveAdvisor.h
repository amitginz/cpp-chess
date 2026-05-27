#ifndef MOVEADVISOR_H
#define MOVEADVISOR_H
#include "MyPriorityQueue.h"
#include "Piece.h"

class Board;  // Forward declaration
struct ChessMove
{
    Location src;   // from where
    Location dest;  // to where
    int score;      // score that algorythem calculate for the move
};

struct MyChessComparator
{
    // use Struct ChessMove with score atribute
    bool operator()(const ChessMove& a, const ChessMove& b) const
    {
        // we want that best score would be with best priority in queue
        return a.score > b.score;
    }
};

class MoveAdvisor
{
public:
    MoveAdvisor()
    {
    }
    // main function to call before each mpve to calculate and print the moves
    void recommendMoves(const Board& board, int depth);

    // algorythem to calculate next move in chess board
    int minimax(const Board& board, int depth, bool isMaximizingPlayer);

    std::string locationToString(Location loc);

    int evaluateBoard(const Board& board);

private:
    // priority queue use my comperator
    MyPriorityQueue<ChessMove, MyChessComparator> _pqueue;
    bool _originalPlayerColor;
};

#endif