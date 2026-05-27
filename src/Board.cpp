#include "Board.h"

#include "Bishop.h"
#include "King.h"
#include "Knight.h"
#include "Pawn.h"
#include "Queen.h"
#include "Rook.h"
Board::Board(std::string boardConfig)
{
    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            char pieceChar = boardConfig.at(row * 8 + col);
            Location currentLoc = {col, row};
            if (pieceChar == 'r')
            {
                _board[row][col] = std::make_unique<Rook>(false, currentLoc);  // false = black
            }
            else if (pieceChar == 'R')
            {
                _board[row][col] = std::make_unique<Rook>(true, currentLoc);  // true = white
            }
            else if (pieceChar == 'k')
            {
                _board[row][col] = std::make_unique<King>(false, currentLoc);  // false = black
            }
            else if (pieceChar == 'K')
            {
                _board[row][col] = std::make_unique<King>(true, currentLoc);  // true = white
            }
            else if (pieceChar == 'q')
            {
                _board[row][col] = std::make_unique<Queen>(false, currentLoc);  // false = black
            }
            else if (pieceChar == 'Q')
            {
                _board[row][col] = std::make_unique<Queen>(true, currentLoc);  // true = white
            }
            else if (pieceChar == 'n')
            {
                _board[row][col] = std::make_unique<Knight>(false, currentLoc);  // false = black
            }
            else if (pieceChar == 'N')
            {
                _board[row][col] = std::make_unique<Knight>(true, currentLoc);  // true = white
            }
            else if (pieceChar == 'p')
            {
                _board[row][col] = std::make_unique<Pawn>(false, currentLoc);  // false = black
            }
            else if (pieceChar == 'P')
            {
                _board[row][col] = std::make_unique<Pawn>(true, currentLoc);  // true = white
            }
            else if (pieceChar == 'b')
            {
                _board[row][col] = std::make_unique<Bishop>(false, currentLoc);  // false = black
            }
            else if (pieceChar == 'B')
            {
                _board[row][col] = std::make_unique<Bishop>(true, currentLoc);  // true = white
            }
            else
            {
                _board[row][col] = nullptr;
            }
        }
    }
    // set turn by 65 char in string
    if (boardConfig.size() > 64)
        _isWhiteTurn = (boardConfig[64] == '0');
    else
        _isWhiteTurn = true;
}

Piece* Board::getPieceAt(Location loc) const
{
    if (loc._row < 0 || loc._row > 7 || loc._col < 0 || loc._col > 7)
        return nullptr;
    return _board[loc._row][loc._col].get();  // row and then col
}

int Board::makeMove(std::string moveStr)
{
    // extract src and dest from moveStr
    int col_src = moveStr[0] - 'a';
    int row_src = moveStr[1] - '1';

    int col_dest = moveStr[2] - 'a';
    int row_dest = moveStr[3] - '1';

    Location src = {col_src, row_src};
    Location dest = {col_dest, row_dest};

    Piece* piece_src = getPieceAt(src);
    Piece* piece_dest = getPieceAt(dest);

    // early check
    if (piece_src == nullptr)
    {
        return 2;
    }

    // try to move apponenet tool
    if (piece_src->getColor() != _isWhiteTurn)
    {
        return 3;
    }

    // there tool in destination
    if (piece_dest != nullptr && piece_dest->getColor() == _isWhiteTurn)
    {
        return 4;
    }
    // check if tool move is leagal
    int toolResult = piece_src->isValidMove(dest, *this);
    if (toolResult != 0)
    {
        return 6;  // play isn't leagal
    }

    //(Simulation) --make temp move
    // save tool in destination for reconst
    std::unique_ptr<Piece> eatenPiece = std::move(_board[dest._row][dest._col]);
    // move tool from source to dest
    _board[dest._row][dest._col] = std::move(_board[src._row][src._col]);
    _board[src._row][src._col] = nullptr;
    // update local piece place
    Location originalLoc = src;
    _board[dest._row][dest._col]->setLocation(dest);

    // check self chese
    // find king location (_isWhiteTurn -black or white)
    Location kingLoc = findKing(_isWhiteTurn);

    if (isSquareThreatened(kingLoc, _isWhiteTurn))
    {
        //(undo play)
        _board[src._row][src._col] = std::move(_board[dest._row][dest._col]);
        _board[src._row][src._col]->setLocation(originalLoc);
        _board[dest._row][dest._col] = std::move(eatenPiece);

        return 8;  // play leave king in chese
    }

    // confirm validation of play and end
    // check if play will make chese for apponent
    bool opponentColor = !_isWhiteTurn;
    Location opponentKingLoc = findKing(opponentColor);
    int finalResponse = 0;  // LEGAL_MOVE

    if (isSquareThreatened(opponentKingLoc, opponentColor))
    {
        finalResponse = 1;  // LEGAL_MOVE_CHECK
    }

    _isWhiteTurn = !_isWhiteTurn;  //  switch turn
    return finalResponse;
}

Location Board::findKing(bool color) const
{
    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            Piece* p = getPieceAt({c, r});

            // find tool in right color -by polymorphisem

            // use get type() and getColor -by kind of king
            if (p != nullptr && p->getColor() == color &&
                (p->getType() == 'K' || p->getType() == 'k'))
            {
                Location kingPos;
                kingPos._col = c;
                kingPos._row = r;
                return kingPos;
            }
        }
    }
    return {-1, -1};
}

bool Board::isSquareThreatened(Location loc, bool colorOfKing) const
{
    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            Piece* p = _board[r][c].get();

            if (p != nullptr && p->getColor() != colorOfKing)
            {
                if (p->isValidMove(loc, *this) == 0)
                {
                    return true;
                }
            }
        }
    }
    return false;
}

Board::Board(const Board& other)
{
    // 1. העתקת שדות פשוטים
    this->_isWhiteTurn = other._isWhiteTurn;

    // 2. העתקה עמוקה של הכלים
    for (int row = 0; row < 8; ++row)
    {
        for (int col = 0; col < 8; ++col)
        {
            Piece* originalPiece = other._board[row][col].get();  // או getPieceAt

            if (originalPiece == nullptr)
            {
                this->_board[row][col] = nullptr;
            }
            else
            {
                bool color = originalPiece->getColor();
                Location loc = {col, row};
                char type = originalPiece->getType();

                // בודקים איזה סוג כלי זה ומייצרים עותק חדש שלו בזיכרון
                if (type == 'P' || type == 'p')
                {
                    this->_board[row][col] = std::make_unique<Pawn>(color, loc);
                }
                else if (type == 'N' || type == 'n')
                {
                    this->_board[row][col] = std::make_unique<Knight>(color, loc);
                }
                else if (type == 'K' || type == 'k')
                {
                    this->_board[row][col] = std::make_unique<King>(color, loc);
                }
                else if (type == 'Q' || type == 'q')
                {
                    this->_board[row][col] = std::make_unique<Queen>(color, loc);
                }
                else if (type == 'B' || type == 'b')
                {
                    this->_board[row][col] = std::make_unique<Bishop>(color, loc);
                }
                else if (type == 'R' || type == 'r')
                {
                    this->_board[row][col] = std::make_unique<Rook>(color, loc);
                }
            }
        }
    }
}