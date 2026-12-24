#pragma once
#include "Piece.h"

/*
	Queen - 'Q' (white) / 'q' (black).
	Moves like a rook and like a bishop together.
*/
class Queen : public Piece
{
public:
	// input: 'Q' or 'q', and the starting square
	Queen(char type, int x, int y);

	// output: true if the target is on a straight line or a diagonal and the path is empty
	bool isValidMove(int x, int y, const Board& board) const override;
};
