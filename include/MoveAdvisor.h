#ifndef MOVEADVISOR_H
#define MOVEADVISOR_H
#include <ostream>
#include <vector>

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
    // computes top 3 moves and stores them; call operator<< to print
    void recommendMoves(const Board& board, int depth);

    // algorythem to calculate next move in chess board
    int minimax(const Board& board, int depth, bool isMaximizingPlayer);

    static std::string locationToString(Location loc);
    static int getPieceValue(const Piece* piece);

    int evaluateBoard(const Board& board);

    friend std::ostream& operator<<(std::ostream& os, const MoveAdvisor& advisor);

private:
    // priority queue use my comperator
    MyPriorityQueue<ChessMove, MyChessComparator> _pqueue;
    bool _originalPlayerColor;
    std::vector<ChessMove> _topMoves;  // stores top 3 after recommendMoves
};

#endif