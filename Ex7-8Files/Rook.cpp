#include "Rook.h"
#include "Board.h"

Rook::Rook(char type, int x, int y) : Piece(type, x, y)
{
}

// Straight line (same row or same column), and nothing in the way
bool Rook::isValidMove(int x, int y, const Board& board) const
{
	if (x != _x && y != _y)
	{
		return false;
	}

	return board.isPathClear(_x, _y, x, y);
}
