#include "Rook.h"
#include "Board.h"

/*
	Constructor - a rook has no fields of its own, so everything is passed to Piece.
	input: protocol letter and the starting square
*/
Rook::Rook(char type, int x, int y) : Piece(type, x, y)
{
}

/*
	A rook moves along its row or its column, any number of squares,
	but it can't jump - every square between the source and the target must be empty.
	(The target itself is checked by Game: empty or an enemy piece.)
	input: target square (different from the current one) and the board
	output: true if the line is straight and the path is empty
*/
bool Rook::isValidMove(int x, int y, const Board& board) const
{
	// In a straight line at least one of the coordinates stays the same
	if (x != _x && y != _y)
	{
		return false; // not a straight line
	}

	return board.isPathClear(_x, _y, x, y);
}
