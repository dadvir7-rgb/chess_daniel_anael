#include "King.h"
#include "Board.h"
#include <cstdlib>
#include <cctype>

#define CASTLING_DISTANCE 2 // the king moves two squares when it castles

/*
	Constructor - everything is saved in Piece.
	input: protocol letter and the starting square
*/
King::King(char type, int x, int y) : Piece(type, x, y)
{
}

/*
	A normal king move is one square in any direction.
	If it moves two squares on its row - it's an attempt to castle.
	(Moving into check is checked later by Game, for every piece the same way.)
	input: target square and the board
	output: true if the move is legal for a king
*/
bool King::isValidMove(int x, int y, const Board& board) const
{
	if (canAttack(x, y, board))
	{
		return true;
	}

	return y == _y && std::abs(x - _x) == CASTLING_DISTANCE && canCastle(x, board);
}

/*
	input: a square and the board
	output: true if the square is right next to the king
*/
bool King::canAttack(int x, int y, const Board& /*board*/) const
{
	return std::abs(x - _x) <= 1 && std::abs(y - _y) <= 1;
}

/*
	Castling rules:
	1. The king and the rook didn't move yet in this game.
	2. All the squares between them are empty.
	3. The king is not in check now, and doesn't pass through an attacked square.
	   (The target square is checked by Game, like any other move.)
	input: the target column of the king (on its row) and the board
	output: true if castling is allowed
*/
bool King::canCastle(int x, const Board& board) const
{
	if (_hasMoved)
	{
		return false;
	}

	// The rook is in the corner on the side the king moves to
	int rookX = (x > _x) ? BOARD_SIZE - 1 : 0;
	Piece* rook = board.getPiece(rookX, _y);

	if (rook == nullptr || rook->hasMoved() || rook->isWhite() != _isWhite ||
		std::tolower(static_cast<unsigned char>(rook->getType())) != 'r')
	{
		return false;
	}

	if (!board.isPathClear(_x, _y, rookX, _y))
	{
		return false;
	}

	// The square the king passes over (between the source and the target)
	int middleX = (_x + x) / 2;

	return !board.isSquareAttacked(_x, _y, !_isWhite) &&
		!board.isSquareAttacked(middleX, _y, !_isWhite);
}
