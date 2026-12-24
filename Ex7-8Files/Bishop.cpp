#include "Bishop.h"
#include "Board.h"
#include <cstdlib>

/*
	Constructor - everything is saved in Piece.
	input: protocol letter and the starting square
*/
Bishop::Bishop(char type, int x, int y) : Piece(type, x, y)
{
}

/*
	On a diagonal the distance on x and the distance on y are the same.
	input: target square and the board
	output: true if the bishop can move there
*/
bool Bishop::isValidMove(int x, int y, const Board& board) const
{
	if (std::abs(x - _x) != std::abs(y - _y))
	{
		return false; // not a diagonal
	}

	return board.isPathClear(_x, _y, x, y);
}
