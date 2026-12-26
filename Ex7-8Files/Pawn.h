#pragma once
#include "Piece.h"

// Pawn - 'P' / 'p'
class Pawn : public Piece
{
public:
	Pawn(char type, int x, int y);

	bool isValidMove(int x, int y, const Board& board) const override;

	// a pawn moves forward but eats diagonally, so it needs its own version
	bool canAttack(int x, int y, const Board& board) const override;

private:
	int direction() const;
};
