#include "Queen.h"
#include "Board.h"
#include <cstdlib>

Queen::Queen(char type, int x, int y) : Piece(type, x, y)
{
}

// Like a rook or like a bishop
bool Queen::isValidMove(int x, int y, const Board& board) const
{
	bool straight = (x == _x || y == _y);
	bool diagonal = (abs(x - _x) == abs(y - _y));

	if (!straight && !diagonal)
	{
		return false;
	}

	return board.isPathClear(_x, _y, x, y);
}
