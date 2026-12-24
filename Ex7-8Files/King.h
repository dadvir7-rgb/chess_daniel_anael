#pragma once
#include "Piece.h"

/*
	King - 'K' (white) / 'k' (black).
	Moves one square to every direction.
	(Moving into check is not checked here - Game checks it for every piece the same way.)
*/
class King : public Piece
{
public:
	// input: 'K' or 'k', and the starting square
	King(char type, int x, int y);

	/*
		input: target square and the board
		output: true if the target is right next to the king
	*/
	bool isValidMove(int x, int y, const Board& board) const override;
};
