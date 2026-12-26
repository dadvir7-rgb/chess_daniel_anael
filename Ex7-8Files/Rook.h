#pragma once
#include "Piece.h"

// Rook - 'R' / 'r'
class Rook : public Piece
{
public:
	Rook(char type, int x, int y);

	bool isValidMove(int x, int y, const Board& board) const override;
};
