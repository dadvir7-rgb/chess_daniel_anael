#include "Knight.h"
#include <cstdlib>

Knight::Knight(char type, int x, int y) : Piece(type, x, y)
{
}

// the "L": 2 squares one way and 1 the other way.
// the knight jumps over pieces, so no isPathClear here
bool Knight::isValidMove(int x, int y, const Board& board) const
{
	int dx = abs(x - _x);
	int dy = abs(y - _y);

	return (dx == 1 && dy == 2) || (dx == 2 && dy == 1);
}
