#include "Bishop.h"
#include "Board.h"
#include <cstdlib>

Bishop::Bishop(char type, int x, int y) : Piece(type, x, y)
{
}

// on a diagonal you move the same amount left/right and up/down
// (that's why we use abs - the direction doesn't matter)
bool Bishop::isValidMove(int x, int y, const Board& board) const
{
	if (abs(x - _x) != abs(y - _y))
	{
		return false;
	}

	return board.isPathClear(_x, _y, x, y);
}
