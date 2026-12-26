#include "Knight.h"
#include <cstdlib>

Knight::Knight(char type, int x, int y) : Piece(type, x, y)
{
}

// "L" shape: 2 and 1. The knight jumps, so we don't check the path
bool Knight::isValidMove(int x, int y, const Board& board) const
{
	int dx = abs(x - _x);
	int dy = abs(y - _y);

	return (dx == 1 && dy == 2) || (dx == 2 && dy == 1);
}
