// Chess – Graphical engine entry point
// -----------------------------------------------------------------------
// DO NOT MODIFY THIS FILE (except lines marked below).
// Your chess logic goes in separate files (Board.h/.cpp, Piece.h/.cpp, etc.)
// -----------------------------------------------------------------------
#include <ios>     // מומלץ גם בשביל std::streamsize
#include <limits>  // 👈 הוסף את השורה הזו כדי לפתור את השגיאה

#include "Board.h"
#include "Chess.h"
#include "MoveAdvisor.h"
int main()
{
    // You may change this string to test specific board positions.
    // Each character represents one square, left-to-right, top-to-bottom.
    // Capital = white piece, small = black piece, '#' = empty square.
    // Pieces: R/r=Rook  N/n=Knight  B/b=Bishop  Q/q=Queen  K/k=King  P/p=Pawn
    std::string board = "RNBQKBNRPPPPPPPP################################pppppppprnbqkbnr";

    Chess chess(board);

    /*
     * MoveResult values your logic must return:
     *
     *  Illegal moves:
     *   MoveResult::NO_PIECE_AT_SOURCE   – no piece at source square
     *   MoveResult::OPPONENT_PIECE       – source piece belongs to the opponent
     *   MoveResult::OWN_PIECE_AT_DEST    – destination occupied by your own piece
     *   MoveResult::ILLEGAL_MOVE         – movement pattern illegal (or path blocked)
     *   MoveResult::LEAVES_KING_IN_CHECK – move would leave your own king in check
     *
     *  Legal moves:
     *   MoveResult::LEGAL_MOVE           – legal move (normal)
     *   MoveResult::LEGAL_MOVE_CHECK     – legal move that puts the opponent in check
     */

    // (מחוץ ללולאה) יצירת היועץ והגדרת עומק קטן (למשל 2) כדי שהחישוב יהיה מהיר מאוד
    MoveAdvisor advisor;
    int depth = 2;

    Board myBoard(board);
    std::string move = chess.getInput();

    while (move != "exit")
    {
        // קריאה רגילה לפונקציה המצוינת שלך
        int res = myBoard.makeMove(move);
        MoveResult codeResponse;

        // manual switch from my code to the graphic engine
        switch (res)
        {
            case 0:
                codeResponse = MoveResult::LEGAL_MOVE;
                break;
            case 1:
                codeResponse = MoveResult::LEGAL_MOVE_CHECK;
                break;
            case 2:
                codeResponse = MoveResult::NO_PIECE_AT_SOURCE;
                break;
            case 3:
                codeResponse = MoveResult::OPPONENT_PIECE;
                break;
            case 4:
                codeResponse = MoveResult::OWN_PIECE_AT_DEST;
                break;
            case 6:
                codeResponse = MoveResult::ILLEGAL_MOVE;
                break;
            case 8:
                codeResponse = MoveResult::LEAVES_KING_IN_CHECK;
                break;
            default:
                codeResponse = MoveResult::ILLEGAL_MOVE;
                break;
        }

        // this command clean the terminal and repaint the board
        chess.setCodeResponse(codeResponse);

        // return the advisor only if we make leagal moves
        if (res == 0 || res == 1)
        {
            std::cout << "\n=====================================" << std::endl;
            advisor.recommendMoves(myBoard, depth);
            std::cout << "=====================================\n" << std::endl;

            // wait to press enter and show the print of my recommend moves
            // make the terminal to wait for press enter
            std::cout << "Press ENTER to continue to the next turn...";
            // clear input errors
            std::cin.clear();
            // clean the buffer
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            // wait for enter press from the user
            std::cin.get();
        }

        // program would be stable -will wait to enter from the user
        move = chess.getInput();
    }

    std::cout << "\nGoodbye!\n";
    return 0;
}
