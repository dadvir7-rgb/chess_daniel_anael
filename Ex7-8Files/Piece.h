#pragma once

class Board; // we can't include Board.h here, because Board.h includes this file

// The base class of all the pieces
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

	// Every piece checks its own way of moving
	virtual bool isValidMove(int x, int y, const Board& board) const = 0;

	// Can the piece eat on this square? (used to find check)
	virtual bool canAttack(int x, int y, const Board& board) const;

protected:
	char _type;    // the letter of the piece - capital letter = white
	bool _isWhite;
	int _x;        // column: 0 = a ... 7 = h
	int _y;        // row: 0 = rank 8 (top) ... 7 = rank 1 (bottom)
};
