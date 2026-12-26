#pragma once

// we only write the name here and not #include "Board.h",
// because Board.h already includes this file (it would go in a circle)
class Board;

// every piece inherits from this class.
// you can't make a "Piece" by itself, only a real piece
class Piece
{
public:
	Piece(char type, int x, int y);
	virtual ~Piece() = default;

	char getType() const;
	bool isWhite() const;
	int getX() const;
	int getY() const;

	void setPosition(int x, int y);

	// each piece writes its own rules here
	virtual bool isValidMove(int x, int y, const Board& board) const = 0;

	// can the piece eat on this square? (we use it to find check)
	virtual bool canAttack(int x, int y, const Board& board) const;

protected:
	char _type;    // the letter, like in the protocol
	bool _isWhite;
	int _x;        // column: 0 = a ... 7 = h
	int _y;        // row: 0 = rank 8 (top) ... 7 = rank 1 (bottom)
};
