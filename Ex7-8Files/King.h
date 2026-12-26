#pragma once
#include "Piece.h"

// the king - 'K' for white, 'k' for black
class King : public Piece
{
public:
	King(char type, int x, int y);

	bool isValidMove(int x, int y, const Board& board) const override;
};
