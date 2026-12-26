#include "Bishop.h"
#include "Board.h"
#include <cstdlib>

Bishop::Bishop(char type, int x, int y) : Piece(type, x, y)
{
}

// Diagonal: it goes the same distance on x and on y
bool Bishop::isValidMove(int x, int y, const Board& board) const
{
	if (abs(x - _x) != abs(y - _y))
	{
		return false;
	}

	return board.isPathClear(_x, _y, x, y);
}
