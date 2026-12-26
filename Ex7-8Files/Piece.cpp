#include "Piece.h"
#include <cctype>

Piece::Piece(char type, int x, int y)
{
	_type = type;
	_isWhite = isupper(type); // capital = white, small = black
	_x = x;
	_y = y;
}

char Piece::getType() const
{
	return _type;
}

bool Piece::isWhite() const
{
	return _isWhite;
}

int Piece::getX() const
{
	return _x;
}

int Piece::getY() const
{
	return _y;
}

// the board calls this after it moves the piece,
// so the piece always knows where it is
void Piece::setPosition(int x, int y)
{
	_x = x;
	_y = y;
}

// most pieces eat the same way they move.
// only the pawn is different (see Pawn.cpp)
bool Piece::canAttack(int x, int y, const Board& board) const
{
	return isValidMove(x, y, board);
}
