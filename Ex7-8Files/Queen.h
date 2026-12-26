#pragma once
#include "Piece.h"

// the queen - 'Q' for white, 'q' for black
class Queen : public Piece
{
public:
	Queen(char type, int x, int y);

	bool isValidMove(int x, int y, const Board& board) const override;
};
