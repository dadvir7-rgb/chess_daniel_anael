#include "Pawn.h"
#include "Board.h"
#include <cstdlib>

#define WHITE_START_ROW 6 // that's rank 2
#define BLACK_START_ROW 1 // that's rank 7

Pawn::Pawn(char type, int x, int y) : Piece(type, x, y)
{
}

bool Pawn::isValidMove(int x, int y, const Board& board) const
{
	int dir = direction();
	bool targetEmpty = board.getPiece(x, y) == nullptr;

	// one step forward - only if nobody is there
	if (x == _x && y == _y + dir)
	{
		return targetEmpty;
	}

	// two steps - only on the first move,
	// and both squares have to be empty
	int startRow = _isWhite ? WHITE_START_ROW : BLACK_START_ROW;
	if (x == _x && y == _y + 2 * dir && _y == startRow)
	{
		return targetEmpty && board.getPiece(_x, _y + dir) == nullptr;
	}

	// diagonal - only when there is something to eat
	if (canAttack(x, y, board))
	{
		return !targetEmpty;
	}

	return false;
}

// the pawn attacks the two squares diagonally in front of it,
// even when they are empty (that matters for check)
bool Pawn::canAttack(int x, int y, const Board& board) const
{
	return abs(x - _x) == 1 && y == _y + direction();
}

// white walks up the board (y gets smaller), black walks down
int Pawn::direction() const
{
	if (_isWhite)
	{
		return -1;
	}
	return 1;
}
