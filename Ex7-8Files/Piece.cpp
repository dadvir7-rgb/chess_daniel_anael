#include "Piece.h"
#include <cctype>

/*
	Constructor - saves the letter and the square of the piece.
	input: protocol letter of the piece and its starting square
	The color comes straight from the letter, so there is no way for them to disagree.
*/
Piece::Piece(char type, int x, int y) :
	_type(type), _isWhite(std::isupper(static_cast<unsigned char>(type)) != 0),
	_x(x), _y(y), _hasMoved(false)
{
}

/*
	Getter for the letter of the piece.
	input: none
	output: the protocol letter, for example 'R' or 'r'
*/
char Piece::getType() const
{
	return _type;
}

/*
	Checks which side the piece belongs to.
	input: none
	output: true if the piece is white, false if it is black
*/
bool Piece::isWhite() const
{
	return _isWhite;
}

/*
	Getter for the column of the piece.
	input: none
	output: 0-7, where 0 is file 'a'
*/
int Piece::getX() const
{
	return _x;
}

/*
	Getter for the row of the piece.
	input: none
	output: 0-7, where 0 is rank 8 (top of the board)
*/
int Piece::getY() const
{
	return _y;
}

/*
	input: none
	output: true if the piece made at least one real move
*/
bool Piece::hasMoved() const
{
	return _hasMoved;
}

/*
	Updates the square saved in the piece. It does not change the board itself,
	so only Board should call it (otherwise the two would not match).
	input: the new column and row
	output: none
*/
void Piece::setPosition(int x, int y)
{
	_x = x;
	_y = y;
}

/*
	Marks that the piece moved. Separate from setPosition, because Game also
	moves pieces just to check "what if" (and then moves them back).
	input: none
	output: none
*/
void Piece::setMoved()
{
	_hasMoved = true;
}

/*
	Default: a piece attacks every square it can move to.
	input: the square and the board
	output: true if the piece attacks the square
*/
bool Piece::canAttack(int x, int y, const Board& board) const
{
	return isValidMove(x, y, board);
}
