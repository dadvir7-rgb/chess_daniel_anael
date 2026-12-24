#pragma once
#include "Piece.h"

/*
	Bishop - 'B' (white) / 'b' (black).
	Moves on the diagonals, any number of squares, can't jump over pieces.
*/
class Bishop : public Piece
{
public:
	// input: 'B' or 'b', and the starting square
	Bishop(char type, int x, int y);

	// output: true if the target is on a diagonal and the path is empty
	bool isValidMove(int x, int y, const Board& board) const override;
};
