#include "MoveAdvisor.h"

#include <climits>
#include <iostream>
#include <string>

#include "Board.h"
#include "Piece.h"

std::string MoveAdvisor::locationToString(Location loc)  // static
{
    char col = 'a' + loc._col;  // 0 -> 'a', 1 -> 'b', ...
    char row = '1' + loc._row;  // 0 -> '1', 1 -> '2', ..., 7 -> '8'

    std::string s = "";
    s += col;
    s += row;
    return s;
}

void MoveAdvisor::recommendMoves(const Board& board, int depth)
{
    // clean queue from early compute-to start fresh
    while (!_pqueue.empty())
    {
        _pqueue.poll();
    }

    // find who is the current player
    // bool currentPlayerColor = board.isWhiteTurn();
    this->_originalPlayerColor = board.isWhiteTurn();

    // first loop: go for all pieces if current player-iterate through each square
    for (int row = 0; row < 8; ++row)
    {
        for (int col = 0; col < 8; ++col)
        {
            Location src = {col, row};
            Piece* piece = board.getPieceAt(src);
            // if we found piece and it belong to our player
            if (piece != nullptr && piece->getColor() == this->_originalPlayerColor)
            {
                for (int destRow = 0; destRow < 8; ++destRow)
                {
                    for (int destCol = 0; destCol < 8; ++destCol)
                    {
                        Location dest = {destCol, destRow};
                        // if the piece can make this move cause it is valid move-using isValidMove
                        if (piece->isValidMove(dest, board) == 0)
                        {
                            Board simulateBoard = board;
                            // convert from location to a string for makeMove function
                            std::string srcStr = locationToString(src);
                            std::string destStr = locationToString(dest);
                            int makeResult = simulateBoard.makeMove(srcStr + destStr);
                            // skip moves rejected by makeMove (e.g. self-check)
                            if (makeResult != 0 && makeResult != 1) continue;
                            // CALL minmax recursive function to get score for that play
                            int moveScore = this->minimax(simulateBoard, depth, false);

                            ChessMove move = {src, dest, moveScore};
                            // keep only the 3 best moves in the queue at all times
                            _pqueue.push(move);
                            if (_pqueue.size() > 3)
                                _pqueue.pollWorst();
                        }
                    }
                }
            }
        }
    }
    // store top 3 moves — operator<< will print them
    _topMoves.clear();
    for (int i = 0; i < 3 && !_pqueue.empty(); ++i)
    {
        _topMoves.push_back(_pqueue.top());
        _pqueue.poll();
    }
}

std::ostream& operator<<(std::ostream& os, const MoveAdvisor& advisor)
{
    os << "Top moves:" << std::endl;
    for (int i = 0; i < (int)advisor._topMoves.size(); ++i)
    {
        const ChessMove& move = advisor._topMoves[i];
        os << (i + 1) << ". "
           << MoveAdvisor::locationToString(move.src)
           << MoveAdvisor::locationToString(move.dest)
           << " (score: " << move.score << ")" << std::endl;
    }
    return os;
}
int MoveAdvisor::getPieceValue(const Piece* piece)
{
    char t = std::tolower(piece->getType());
    if (t == 'p') return 10;
    if (t == 'n' || t == 'b') return 30;
    if (t == 'r') return 50;
    if (t == 'q') return 90;
    if (t == 'k') return 900;
    return 0;
}

int MoveAdvisor::evaluateBoard(const Board& board)
{
    int score = 0;
    bool myColor = this->_originalPlayerColor;

    for (int row = 0; row < 8; ++row)
    {
        for (int col = 0; col < 8; ++col)
        {
            Location loc = {col, row};
            Piece* piece = board.getPieceAt(loc);
            if (piece == nullptr) continue;

            int pieceValue = getPieceValue(piece);

            if (piece->getColor() == myColor)
            {
                score += pieceValue;

                // danger: our piece is threatened by any enemy piece
                if (board.isSquareThreatened(loc, !myColor))
                {
                    score -= (pieceValue / 2);
                }

                // bonus: our piece threatens a stronger enemy piece
                for (int eRow = 0; eRow < 8; ++eRow)
                {
                    for (int eCol = 0; eCol < 8; ++eCol)
                    {
                        Location enemyLoc = {eCol, eRow};
                        Piece* enemy = board.getPieceAt(enemyLoc);
                        if (enemy == nullptr || enemy->getColor() == myColor) continue;

                        int enemyValue = getPieceValue(enemy);
                        if (enemyValue > pieceValue && piece->isValidMove(enemyLoc, board) == 0)
                        {
                            score += enemyValue / 4;  // bonus for threatening a stronger piece
                        }
                    }
                }
            }
            else
            {
                score -= pieceValue;  // enemy piece subtracts from our score
            }
        }
    }
    return score;
}

int MoveAdvisor::minimax(const Board& board, int depth, bool isMaximizingPlayer)
{
    // stop condition (we get to the leaves of the game)
    if (depth == 0)
    {
        return evaluateBoard(board);
    }

    // find whos turn it is in simulateboard
    bool isWhiteTurn = board.isWhiteTurn();

    // code split to two ways
    if (isMaximizingPlayer)
    {
        int maxEval = INT_MIN;  // start from minmmum value

        // run all over the borad to find our pieces
        for (int row = 0; row < 8; ++row)
        {
            for (int col = 0; col < 8; ++col)
            {
                Location src = {col, row};
                Piece* piece = board.getPieceAt(src);

                // if there is piece in squere, same color of player right now
                if (piece != nullptr && piece->getColor() == isWhiteTurn)
                {
                    // run all over destiny of possibility squre
                    for (int destRow = 0; destRow < 8; ++destRow)
                    {
                        for (int destCol = 0; destCol < 8; ++destCol)
                        {
                            Location dest = {destCol, destRow};

                            // check if move is valid using the func
                            if (piece->isValidMove(dest, board) == 0)
                            {
                                // copy the board using copy constructor
                                Board simulatedBoard = board;

                                // convert to string  the play and makemove on simulateboard
                                std::string moveStr = "";
                                moveStr += (char)('a' + src._col);
                                moveStr += (char)('1' + src._row);
                                moveStr += (char)('a' + dest._col);
                                moveStr += (char)('1' + dest._row);
                                int makeResult = simulatedBoard.makeMove(moveStr);
                                // skip moves rejected by makeMove (e.g. self-check)
                                if (makeResult != 0 && makeResult != 1) continue;

                                // recursive call -going one depth down (depth-1)
                                // if the player doesn't max ->flase ,give turn to the enemy
                                int eval = minimax(simulatedBoard, depth - 1, false);

                                // keep highest score that coming back from call
                                maxEval = std::max(maxEval, eval);
                            }
                        }
                    }
                }
            }
        }
        return maxEval;  // return the highest score we can achive
    }
    else
    {
        int minEval = INT_MAX;  // start from highest int we can get
        // run all over the borad to find our pieces
        for (int row = 0; row < 8; ++row)
        {
            for (int col = 0; col < 8; ++col)
            {
                Location src = {col, row};
                Piece* piece = board.getPieceAt(src);

                // if there is a piece. and it in the same color of player in the turn right now
                if (piece != nullptr && piece->getColor() == isWhiteTurn)
                {
                    // run all over destiny squre in the game
                    for (int destRow = 0; destRow < 8; ++destRow)
                    {
                        for (int destCol = 0; destCol < 8; ++destCol)
                        {
                            Location dest = {destCol, destRow};

                            // check if apponent move is valid
                            if (piece->isValidMove(dest, board) == 0)
                            {
                                // copy to board temporarly
                                Board simulatedBoard = board;

                                // create string and make the move if the aponnent on the board
                                std::string moveStr = "";
                                moveStr += (char)('a' + src._col);
                                moveStr += (char)('1' + src._row);
                                moveStr += (char)('a' + dest._col);
                                moveStr += (char)('1' + dest._row);
                                int makeResult = simulatedBoard.makeMove(moveStr);
                                // skip moves rejected by makeMove (e.g. self-check)
                                if (makeResult != 0 && makeResult != 1) continue;

                                // recursive call (depth-1) -going one depth down

                                // if the player maximize the play ->true ,return turn to us
                                int eval = minimax(simulatedBoard, depth - 1, true);

                                // keep min value (worst for us, best for the apponent)
                                minEval = std::min(minEval, eval);
                            }
                        }
                    }
                }
            }
        }
        // return the minimize damge that the apponent can do actually
        return minEval;
    }

}  // close all minmax function