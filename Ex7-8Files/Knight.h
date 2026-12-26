#pragma once
#include "Piece.h"

// Knight - 'N' / 'n' (K is taken by the king)
class Knight : public Piece
{
public:
	Knight(char type, int x, int y);

	bool isValidMove(int x, int y, const Board& board) const override;
};
