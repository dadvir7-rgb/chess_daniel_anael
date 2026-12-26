#pragma once
#include "Piece.h"

// the knight - 'N' / 'n' (not K, because K is the king)
class Knight : public Piece
{
public:
	Knight(char type, int x, int y);

	bool isValidMove(int x, int y, const Board& board) const override;
};
