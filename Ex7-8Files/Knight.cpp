#include "Knight.h"
#include <cstdlib>

/*
	Constructor - everything is saved in Piece.
	input: protocol letter and the starting square
*/
Knight::Knight(char type, int x, int y) : Piece(type, x, y)
{
}

/*
	"L" = two squares one way and one square the other way.
	There is no path to check, because the knight jumps.
	input: target square (the board is not used)
	output: true if the knight can move there
*/
bool Knight::isValidMove(int x, int y, const Board& /*board*/) const
{
	int dx = std::abs(x - _x);
	int dy = std::abs(y - _y);

	return (dx == 1 && dy == 2) || (dx == 2 && dy == 1);
}
