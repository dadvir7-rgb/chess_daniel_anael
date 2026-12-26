#pragma once
#include "Piece.h"

// Queen - 'Q' / 'q'
class Queen : public Piece
{
public:
	Queen(char type, int x, int y);

	bool isValidMove(int x, int y, const Board& board) const override;
};
