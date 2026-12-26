#include "Game.h"

using namespace std;

// the first 64 letters are the board,
// and the one after them says who plays first
Game::Game(const string& layout) : _board(layout.substr(0, BOARD_SIZE * BOARD_SIZE))
{
	_isWhiteTurn = (layout[BOARD_SIZE * BOARD_SIZE] == '0');
	_isOver = false;
}

char Game::handleMove(const string& move)
{
	int srcX = 0, srcY = 0, dstX = 0, dstY = 0;

	if (move.length() != 4)
	{
		return INVALID_INDEX;
	}
	if (!parseSquare(move[0], move[1], srcX, srcY) || !parseSquare(move[2], move[3], dstX, dstY))
	{
		return INVALID_INDEX;
	}

	char code = checkMove(srcX, srcY, dstX, dstY);
	if (code != VALID)
	{
		return code;
	}

	_board.movePiece(srcX, srcY, dstX, dstY);
	_isWhiteTurn = !_isWhiteTurn;

	// the turn already passed, so now we look at the other player
	if (_board.isInCheck(_isWhiteTurn))
	{
		// he is in check - can he get out of it?
		// if he has no legal move at all, it's mate
		if (!hasLegalMove())
		{
			_isOver = true;
			return CHECKMATE;
		}
		return CHECK;
	}

	return VALID;
}

// all the checks of one move, in the order of the codes.
// it only checks - it doesn't move anything for real
char Game::checkMove(int srcX, int srcY, int dstX, int dstY)
{
	if (srcX == dstX && srcY == dstY)
	{
		return SAME_SQUARE;
	}

	Piece* piece = _board.getPiece(srcX, srcY);
	if (piece == nullptr || piece->isWhite() != _isWhiteTurn)
	{
		return NO_PIECE_IN_SOURCE;
	}

	Piece* target = _board.getPiece(dstX, dstY);
	if (target != nullptr && target->isWhite() == _isWhiteTurn)
	{
		return OWN_PIECE_IN_TARGET;
	}

	// here the piece itself decides (each piece has its own isValidMove)
	if (!piece->isValidMove(dstX, dstY, _board))
	{
		return ILLEGAL_MOVE;
	}

	if (leavesKingInCheck(srcX, srcY, dstX, dstY))
	{
		return SELF_CHECK;
	}

	return VALID;
}

// the easiest way to know if a move puts us in check:
// make it for a second, look at our king, and put everything back
bool Game::leavesKingInCheck(int srcX, int srcY, int dstX, int dstY)
{
	Piece* eaten = _board.takePiece(dstX, dstY);
	Piece* piece = _board.takePiece(srcX, srcY);
	_board.putPiece(piece, dstX, dstY);

	bool inCheck = _board.isInCheck(_isWhiteTurn);

	// put everything back like it was
	_board.takePiece(dstX, dstY);
	_board.putPiece(piece, srcX, srcY);
	_board.putPiece(eaten, dstX, dstY);

	return inCheck;
}

// is there any move that is ok for the player whose turn it is?
// we just try every piece of his to every square.
// it's a lot of loops, but the computer doesn't care :)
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
						return true; // found one - that's enough, it's not mate
					}
				}
			}
		}
	}

	return false;
}

string Game::getBoardString() const
{
	if (_isWhiteTurn)
	{
		return _board.toString() + '0';
	}
	return _board.toString() + '1';
}

void Game::printBoard() const
{
	_board.print();
}

bool Game::isOver() const
{
	return _isOver;
}

// turns "e2" into x = 4, y = 6.
// returns false if the square is not on the board
bool Game::parseSquare(char file, char rank, int& x, int& y)
{
	x = file - 'a';
	y = BOARD_SIZE - (rank - '0'); // upside down: rank 8 is row 0

	return Board::isInside(x, y);
}
