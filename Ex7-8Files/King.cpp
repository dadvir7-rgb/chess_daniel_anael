#include "King.h"
#include <cstdlib>

King::King(char type, int x, int y) : Piece(type, x, y)
{
}

// one square to any side, that's it.
// walking into check is checked in Game, not here
bool King::isValidMove(int x, int y, const Board& board) const
{
	return abs(x - _x) <= 1 && abs(y - _y) <= 1;
}
