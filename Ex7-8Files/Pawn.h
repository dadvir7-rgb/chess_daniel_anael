#pragma once
#include "Piece.h"

/*
	Pawn - 'P' (white) / 'p' (black).
	The only piece that moves differently from how it eats, and can't go back.
	White goes up the board (y gets smaller), black goes down.
*/
class Pawn : public Piece
{
public:
	// input: 'P' or 'p', and the starting square
	Pawn(char type, int x, int y);

	/*
		One square forward, two from the starting row, or one diagonal to eat
		(including en passant).
		input: target square and the board
		output: true if the pawn can move there
	*/
	bool isValidMove(int x, int y, const Board& board) const override;

	// A pawn attacks only the two squares diagonally in front of it
	bool canAttack(int x, int y, const Board& board) const override;

private:
	// output: -1 for white (up the board), 1 for black (down)
	int direction() const;
};
