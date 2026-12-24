#include "King.h"
#include <cstdlib>

/*
	Constructor - everything is saved in Piece.
	input: protocol letter and the starting square
*/
King::King(char type, int x, int y) : Piece(type, x, y)
{
}

/*
	One square in any direction = the distance on x and on y is at most 1.
	(Game already made sure the target is not the same square.)
	input: target square (the board is not used)
	output: true if the king can move there
*/
bool King::isValidMove(int x, int y, const Board& /*board*/) const
{
	return std::abs(x - _x) <= 1 && std::abs(y - _y) <= 1;
}
