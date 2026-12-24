#pragma once

class Board; // forward declaration - Board.h includes Piece.h, so we can't include it back (circular include)

/*
	Abstract base class for every chess piece.
	A piece knows what it is, which side it belongs to and where it stands.
	Each concrete piece decides by itself which moves are legal for it.

	Coordinates:
		x = column, 0..7  ->  'a'..'h'
		y = row,    0..7  ->  rank 8..1 (row 0 is the top of the board, black's side)
*/
class Piece
{
public:
	// input: protocol letter (its case sets the color) and the starting square
	Piece(char type, int x, int y);
	// Virtual, because Board deletes the pieces through a Piece* pointer
	virtual ~Piece() = default;

	// output: the protocol letter of the piece
	char getType() const;
	// output: true if the piece is white, false if it is black
	bool isWhite() const;
	// output: the column of the piece (0-7)
	int getX() const;
	// output: the row of the piece (0-7)
	int getY() const;
	// output: true if the piece already moved in this game (needed for castling)
	bool hasMoved() const;

	// Updates the piece after the board put it on a new square
	void setPosition(int x, int y);
	// Called by the board after a real move (not after a "what if" check)
	void setMoved();

	/*
		Checks only the piece's own movement rules (for example: rook = straight line).
		The general rules (indexes, same square, own piece in the target) are checked
		by Game before this function is called, so a piece doesn't need to repeat them.
		input: target square and the board (for pieces that need to check their path)
		output: true if this piece is allowed to move there
	*/
	virtual bool isValidMove(int x, int y, const Board& board) const = 0;

	/*
		Checks if the piece threatens a square (used to find check).
		For most pieces it is exactly the same as a move, so this is the default.
		Pawn and King override it (pawn moves forward but eats diagonally,
		and the king's castling is not an attack).
		input: the square and the board
		output: true if the piece attacks the square
	*/
	virtual bool canAttack(int x, int y, const Board& board) const;

protected:
	char _type;     // letter from the protocol - upper case = white, lower case = black
	bool _isWhite;  // set once in the constructor, according to _type
	int _x;         // column, 0-7
	int _y;         // row, 0-7
	bool _hasMoved; // false until the first real move
};
