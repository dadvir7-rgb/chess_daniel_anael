#include "Pawn.h"
#include "Board.h"
#include <cstdlib>

#define WHITE_START_ROW 6 // rank 2
#define BLACK_START_ROW 1 // rank 7

/*
	Constructor - everything is saved in Piece.
	input: protocol letter and the starting square
*/
Pawn::Pawn(char type, int x, int y) : Piece(type, x, y)
{
}

/*
	The three kinds of pawn moves:
	1. One square forward - only to an empty square.
	2. Two squares forward - only from the starting row, and both squares are empty.
	3. One square diagonally forward - only to eat (an enemy piece, or en passant).
	input: target square and the board
	output: true if the pawn can move there
*/
bool Pawn::isValidMove(int x, int y, const Board& board) const
{
	int dir = direction();
	int startRow = _isWhite ? WHITE_START_ROW : BLACK_START_ROW;
	bool targetEmpty = (board.getPiece(x, y) == nullptr);

	// Forward on the same column
	if (x == _x)
	{
		if (y == _y + dir)
		{
			return targetEmpty;
		}
		if (y == _y + 2 * dir && _y == startRow)
		{
			return targetEmpty && board.getPiece(_x, _y + dir) == nullptr;
		}
		return false;
	}

	// Diagonal - must eat something
	if (canAttack(x, y, board))
	{
		return !targetEmpty || board.isEnPassant(x, y);
	}

	return false;
}

/*
	input: a square and the board
	output: true if the square is one step forward and one to the side
*/
bool Pawn::canAttack(int x, int y, const Board& /*board*/) const
{
	return std::abs(x - _x) == 1 && y == _y + direction();
}

/*
	Row 0 is the top of the board (black's side), so white goes "down" in y.
	input: none
	output: -1 for white, 1 for black
*/
int Pawn::direction() const
{
	return _isWhite ? -1 : 1;
}
