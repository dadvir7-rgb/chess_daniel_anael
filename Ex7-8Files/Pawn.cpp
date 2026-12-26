#include "Pawn.h"
#include "Board.h"
#include <cstdlib>

#define WHITE_START_ROW 6 // rank 2
#define BLACK_START_ROW 1 // rank 7

Pawn::Pawn(char type, int x, int y) : Piece(type, x, y)
{
}

bool Pawn::isValidMove(int x, int y, const Board& board) const
{
	int dir = direction();
	bool targetEmpty = board.getPiece(x, y) == nullptr;

	// one step forward
	if (x == _x && y == _y + dir)
	{
		return targetEmpty;
	}

	// two steps - only from the start row, and both squares must be empty
	int startRow = _isWhite ? WHITE_START_ROW : BLACK_START_ROW;
	if (x == _x && y == _y + 2 * dir && _y == startRow)
	{
		return targetEmpty && board.getPiece(_x, _y + dir) == nullptr;
	}

	// diagonal - only to eat
	if (canAttack(x, y, board))
	{
		return !targetEmpty;
	}

	return false;
}

// The two squares diagonally in front of the pawn
bool Pawn::canAttack(int x, int y, const Board& board) const
{
	return abs(x - _x) == 1 && y == _y + direction();
}

// White goes up the board (y gets smaller), black goes down
int Pawn::direction() const
{
	if (_isWhite)
	{
		return -1;
	}
	return 1;
}
