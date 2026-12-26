#pragma once
#include "Piece.h"

// Bishop - 'B' / 'b'
class Bishop : public Piece
{
public:
	Bishop(char type, int x, int y);

	bool isValidMove(int x, int y, const Board& board) const override;
};
