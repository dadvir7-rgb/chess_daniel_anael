#pragma once
#include "Piece.h"

// the bishop - 'B' for white, 'b' for black
class Bishop : public Piece
{
public:
	Bishop(char type, int x, int y);

	bool isValidMove(int x, int y, const Board& board) const override;
};
