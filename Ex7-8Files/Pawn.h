#pragma once
#include "Piece.h"

// the pawn - 'P' for white, 'p' for black
class Pawn : public Piece
{
public:
	Pawn(char type, int x, int y);

	bool isValidMove(int x, int y, const Board& board) const override;

	// the pawn moves forward but eats diagonally,
	// so it needs its own canAttack
	bool canAttack(int x, int y, const Board& board) const override;

private:
	int direction() const;
};
