#pragma once
#include "Piece.h"

/*
	King - 'K' (white) / 'k' (black).
	Moves one square to every direction, and can also castle (two squares to the side).
*/
class King : public Piece
{
public:
	// input: 'K' or 'k', and the starting square
	King(char type, int x, int y);

	/*
		One square in any direction, or castling.
		input: target square and the board
		output: true if the king can move there
	*/
	bool isValidMove(int x, int y, const Board& board) const override;

	/*
		The king attacks only the squares around it (castling is not an attack).
		This also stops an endless loop: castling asks which squares are attacked,
		and the enemy king could ask the same question back.
	*/
	bool canAttack(int x, int y, const Board& board) const override;

private:
	// output: true if the king can castle to the target square (x = 2 or 6)
	bool canCastle(int x, const Board& board) const;
};
