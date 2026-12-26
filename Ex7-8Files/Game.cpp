#include "Game.h"

// The first 64 letters are the board, the last one says who starts
Game::Game(const std::string& layout) : _board(layout.substr(0, BOARD_SIZE * BOARD_SIZE))
{
	_isWhiteTurn = (layout[BOARD_SIZE * BOARD_SIZE] == '0');
}

char Game::handleMove(const std::string& move)
{
	int srcX = 0, srcY = 0, dstX = 0, dstY = 0;

	// the move must look like "e2e4", with both squares on the board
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

	// now it's the other player's turn - is he in check?
	if (_board.isInCheck(_isWhiteTurn))
	{
		return CHECK;
	}
	return VALID;
}

// All the checks, in the order of the codes. Doesn't make the move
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

	// polymorphism - every piece knows how it moves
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

// Makes the move for a second, checks our king, and puts everything back
bool Game::leavesKingInCheck(int srcX, int srcY, int dstX, int dstY)
{
	Piece* eaten = _board.takePiece(dstX, dstY);
	Piece* piece = _board.takePiece(srcX, srcY);
	_board.putPiece(piece, dstX, dstY);

	bool inCheck = _board.isInCheck(_isWhiteTurn);

	// back to how it was
	_board.takePiece(dstX, dstY);
	_board.putPiece(piece, srcX, srcY);
	_board.putPiece(eaten, dstX, dstY);

	return inCheck;
}

// The board + whose turn it is, like the protocol
std::string Game::getBoardString() const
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

// "e2" -> x = 4, y = 6
bool Game::parseSquare(char file, char rank, int& x, int& y)
{
	x = file - 'a';
	y = BOARD_SIZE - (rank - '0'); // rank 8 is row 0

	return Board::isInside(x, y);
}
