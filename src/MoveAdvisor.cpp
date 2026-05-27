#include "MoveAdvisor.h"

#include <iostream>
#include <string>

#include "Board.h"
#include "Piece.h"

std::string MoveAdvisor::locationToString(Location loc)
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
                            simulateBoard.makeMove(srcStr + destStr);
                            // CALL minmax recursive function to get score for that play
                            int moveScore = this->minimax(simulateBoard, depth - 1, false);

                            ChessMove move = {src, dest, moveScore};
                            // save the play in the priority queue
                            _pqueue.push(move);
                        }
                    }
                }
            }
        }
    }
    // print three best play to do(By the priority queue)
    std::cout << "Top moves:" << std::endl;
    for (int i = 1; i <= 3 && !_pqueue.empty(); ++i)
    {
        ChessMove bestMove = _pqueue.top();
        _pqueue.poll();

        std::string bestSrcStr = locationToString(bestMove.src);
        std::string bestDestStr = locationToString(bestMove.dest);
        // print in the right format
        std::cout << i << ". " << bestSrcStr << bestDestStr << " (score: " << bestMove.score << ")"
                  << std::endl;
    }
}
// a help function to evulate the board in his state right now
int MoveAdvisor::evaluateBoard(const Board& board)
{
    int score = 0;

    // find who is the lead player that start the turn
    // if game is based on that color is posotive,keep the same color
    bool myColor = this->_originalPlayerColor;

    for (int row = 0; row < 8; ++row)
    {
        for (int col = 0; col < 8; ++col)
        {
            Location loc = {col, row};
            Piece* piece = board.getPieceAt(loc);
            // is square is free there is no what to calculate
            if (piece == nullptr)
            {
                continue;
            }

            // deteminate value of the tool
            int pieceValue = 0;
            char type = piece->getType();

            // make bigletter to lower letter
            char lowerType = std::tolower(type);
            // value of each piece in chees game
            if (lowerType == 'p')
            {
                pieceValue = 10;
            }

            else if (lowerType == 'n' || lowerType == 'b')
            {
                pieceValue = 30;
            }

            else if (lowerType == 'r')
            {
                pieceValue = 50;
            }

            else if (lowerType == 'q')
            {
                pieceValue = 90;
            }

            else if (lowerType == 'k')
            {
                pieceValue = 900;
            }

            // add or subtract according to the color of the piece
            if (piece->getColor() == myColor)
            {
                score += pieceValue;  // my piece ->add to value
                // if my piece is threatened by the rival
                // check if attcking piece isn't my color
                if (board.isSquareThreatened(loc, !myColor))
                {
                    score -= (pieceValue / 2);  // decrease half of piece value cause he in denger
                }
            }
            else
            {
                score -= pieceValue;  // piece of rival -subtract the score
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
                                simulatedBoard.makeMove(moveStr);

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
                                simulatedBoard.makeMove(moveStr);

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