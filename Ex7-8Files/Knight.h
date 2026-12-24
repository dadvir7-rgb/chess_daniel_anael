#pragma once
#include "Piece.h"

/*
	Knight - 'N' (white) / 'n' (black). ('K' is already the king)
	Moves in an "L" shape and is the only piece that can jump over others.
*/
class Knight : public Piece
{
public:
	// input: 'N' or 'n', and the starting square
	Knight(char type, int x, int y);

	// output: true if the target is an "L" away (the board isn't needed - it jumps)
	bool isValidMove(int x, int y, const Board& board) const override;
};
