#include "Queen.h"
#include "Board.h"
#include <cstdlib>

/*
	Constructor - everything is saved in Piece.
	input: protocol letter and the starting square
*/
Queen::Queen(char type, int x, int y) : Piece(type, x, y)
{
}

/*
	The rook part: same row or same column.
	The bishop part: same distance on x and on y.
	input: target square and the board
	output: true if the queen can move there
*/
bool Queen::isValidMove(int x, int y, const Board& board) const
{
	bool straight = (x == _x || y == _y);
	bool diagonal = (std::abs(x - _x) == std::abs(y - _y));

	if (!straight && !diagonal)
	{
		return false;
	}

	return board.isPathClear(_x, _y, x, y);
}
