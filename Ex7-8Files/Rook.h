#pragma once
#include "Piece.h"

/*
	Rook - 'R' (white) / 'r' (black).
	Inherits the letter, color and position from Piece and adds only its own movement rule.
*/
class Rook : public Piece
{
public:
	// input: 'R' or 'r', and the starting square
	Rook(char type, int x, int y);

	/*
		Moves in a straight line (row or column) any number of squares, can't jump over pieces.
		input: target square and the board (to check that the path is empty)
		output: true if the rook can move there
	*/
	bool isValidMove(int x, int y, const Board& board) const override;
};
