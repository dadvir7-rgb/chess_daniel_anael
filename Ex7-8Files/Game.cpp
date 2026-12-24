#include "Game.h"
#include <cstdlib>
#include <cctype>

#define MOVE_LENGTH 4 // source square + target square, for example "e2e4"

/*
	Constructor - splits the layout: the first 64 letters are the board, the last one is the turn.
	input: 65 letters, same format as START_LAYOUT
*/
Game::Game(const std::string& layout) :
	_board(layout.substr(0, BOARD_SIZE * BOARD_SIZE)),
	_isWhiteTurn(layout[BOARD_SIZE * BOARD_SIZE] == '0'),
	_isOver(false)
{
}

/*
	Handles one move from the player:
	1. turns "e2e4" into coordinates (code 5 if it can't)
	2. runs all the checks (codes 2, 3, 4, 6, 7)
	3. makes the move and passes the turn
	4. checks if the other player is now in check (1) or checkmate (8)
	input: the move, for example "e2e4"
	output: answer code from MoveCode
*/
char Game::handleMove(const std::string& move)
{
	int srcX = 0, srcY = 0, dstX = 0, dstY = 0;

	// Code 5 - wrong length or a square outside the board.
	// The length is checked first, so move[0]-move[3] are safe to read
	if (move.length() != MOVE_LENGTH ||
		!parseSquare(move[0], move[1], srcX, srcY) ||
		!parseSquare(move[2], move[3], dstX, dstY))
	{
		return INVALID_INDEX;
	}

	char code = checkMove(srcX, srcY, dstX, dstY);
	if (code != VALID)
	{
		return code;
	}

	makeMove(srcX, srcY, dstX, dstY);
	_isWhiteTurn = !_isWhiteTurn;

	// Now _isWhiteTurn is the other player - is their king attacked?
	if (_board.isInCheck(_isWhiteTurn))
	{
		// In check and no move saves the king = checkmate
		if (!hasLegalMove())
		{
			_isOver = true;
			return CHECKMATE;
		}
		return CHECK;
	}

	return VALID;
}

/*
	Runs the checks in the order of the protocol. Every check relies on the
	ones before it (for example, we look at the piece only after we know it's there).
	input: source and target squares (inside the board)
	output: VALID if the move is legal, otherwise the error code
*/
char Game::checkMove(int srcX, int srcY, int dstX, int dstY)
{
	// Code 7 - the piece has to actually move
	if (srcX == dstX && srcY == dstY)
	{
		return SAME_SQUARE;
	}

	// Code 2 - empty square, or a piece of the other player
	Piece* piece = _board.getPiece(srcX, srcY);
	if (piece == nullptr || piece->isWhite() != _isWhiteTurn)
	{
		return NO_PIECE_IN_SOURCE;
	}

	// Code 3 - a player can't eat their own piece
	Piece* target = _board.getPiece(dstX, dstY);
	if (target != nullptr && target->isWhite() == _isWhiteTurn)
	{
		return OWN_PIECE_IN_TARGET;
	}

	// Code 6 - polymorphism: every piece checks its own movement rules
	if (!piece->isValidMove(dstX, dstY, _board))
	{
		return ILLEGAL_MOVE;
	}

	// Code 4 - a player can't leave their own king in check
	if (leavesKingInCheck(srcX, srcY, dstX, dstY))
	{
		return SELF_CHECK;
	}

	return VALID;
}

/*
	"What if" - moves the piece for a moment, checks the king and moves everything back.
	Nothing is deleted, the eaten piece is only taken off the board and then returned.
	input: a move that already passed the other checks
	output: true if the king of the current player would be in check
*/
bool Game::leavesKingInCheck(int srcX, int srcY, int dstX, int dstY)
{
	// In en passant the eaten pawn is not on the target, it's next to the source
	int eatenX = dstX;
	int eatenY = isEnPassantMove(srcX, srcY, dstX, dstY) ? srcY : dstY;

	Piece* eaten = _board.takePiece(eatenX, eatenY);
	Piece* piece = _board.takePiece(srcX, srcY);
	_board.putPiece(piece, dstX, dstY);

	bool inCheck = _board.isInCheck(_isWhiteTurn);

	// Back to how it was
	_board.takePiece(dstX, dstY);
	_board.putPiece(piece, srcX, srcY);
	_board.putPiece(eaten, eatenX, eatenY);

	return inCheck;
}

/*
	Makes the move on the board. Most moves are just movePiece, but there are 3 special ones:
	castling (the rook moves too), en passant (the eaten pawn is not on the target)
	and promotion (a pawn on the last row becomes a queen).
	input: a legal move
	output: none
*/
void Game::makeMove(int srcX, int srcY, int dstX, int dstY)
{
	char type = static_cast<char>(std::tolower(static_cast<unsigned char>(_board.getPiece(srcX, srcY)->getType())));

	if (isEnPassantMove(srcX, srcY, dstX, dstY))
	{
		delete _board.takePiece(dstX, srcY);
	}

	// Castling - the king moves two squares and the rook jumps to the other side of it
	if (type == 'k' && std::abs(dstX - srcX) == 2)
	{
		int rookX = (dstX > srcX) ? BOARD_SIZE - 1 : 0;
		int newRookX = (srcX + dstX) / 2; // the square the king passed over
		_board.movePiece(rookX, srcY, newRookX, srcY);
	}

	_board.movePiece(srcX, srcY, dstX, dstY);

	// A pawn that moved two squares can be eaten en passant, but only in the next move
	if (type == 'p' && std::abs(dstY - srcY) == 2)
	{
		_board.setEnPassant(srcX, (srcY + dstY) / 2);
	}
	else
	{
		_board.setEnPassant(NO_SQUARE, NO_SQUARE);
	}

	if (type == 'p' && (dstY == 0 || dstY == BOARD_SIZE - 1))
	{
		_board.promote(dstX, dstY);
	}
}

/*
	Tries every piece of the current player to every square of the board.
	64 * 64 checks at most - small enough for a chess board.
	input: none
	output: true as soon as one legal move is found
*/
bool Game::hasLegalMove()
{
	for (int srcY = 0; srcY < BOARD_SIZE; srcY++)
	{
		for (int srcX = 0; srcX < BOARD_SIZE; srcX++)
		{
			Piece* piece = _board.getPiece(srcX, srcY);
			if (piece == nullptr || piece->isWhite() != _isWhiteTurn)
			{
				continue;
			}

			for (int dstY = 0; dstY < BOARD_SIZE; dstY++)
			{
				for (int dstX = 0; dstX < BOARD_SIZE; dstX++)
				{
					if (checkMove(srcX, srcY, dstX, dstY) == VALID)
					{
						return true;
					}
				}
			}
		}
	}

	return false;
}

/*
	A pawn that moves diagonally to an empty square can only be eating en passant
	(Pawn::isValidMove doesn't allow it in any other case).
	input: a move
	output: true if it's en passant
*/
bool Game::isEnPassantMove(int srcX, int srcY, int dstX, int dstY) const
{
	Piece* piece = _board.getPiece(srcX, srcY);

	return piece != nullptr &&
		std::tolower(static_cast<unsigned char>(piece->getType())) == 'p' &&
		srcX != dstX && _board.getPiece(dstX, dstY) == nullptr;
}

/*
	Describes the current state of the game in the protocol format.
	input: none
	output: 65 letters - the board + '0' for white's turn or '1' for black's turn
*/
std::string Game::getBoardString() const
{
	return _board.toString() + (_isWhiteTurn ? '0' : '1');
}

/*
	input: none
	output: true if the game ended with checkmate
*/
bool Game::isOver() const
{
	return _isOver;
}

/*
	Prints the board (only used on Windows, see main).
	input: none
	output: none
*/
void Game::printBoard() const
{
	_board.print();
}

/*
	Converts a square from the protocol to board coordinates, for example "a1" -> x = 0, y = 7.
	input: file letter and rank digit
	output: x, y (by reference), and true if the square is inside the board
*/
bool Game::parseSquare(char file, char rank, int& x, int& y)
{
	x = file - 'a';                // 'a' -> 0, 'h' -> 7
	y = BOARD_SIZE - (rank - '0'); // rank 8 is row 0 (top of the board)

	return Board::isInside(x, y);
}
