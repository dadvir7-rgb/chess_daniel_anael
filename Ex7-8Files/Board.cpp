#include "Board.h"
#include "Rook.h"
#include "King.h"
#include "Queen.h"
#include "Bishop.h"
#include "Knight.h"
#include "Pawn.h"
#include <iostream>
#include <cctype>

using namespace std;

#define EMPTY_SQUARE '#'

// layout is the 64 letters from the protocol.
// it starts at a8 (top left) and ends at h1
Board::Board(const string& layout)
{
	for (int y = 0; y < BOARD_SIZE; y++)
	{
		for (int x = 0; x < BOARD_SIZE; x++)
		{
			char letter = layout[y * BOARD_SIZE + x];
			_squares[y][x] = createPiece(letter, x, y);
		}
	}
}

Board::~Board()
{
	for (int y = 0; y < BOARD_SIZE; y++)
	{
		for (int x = 0; x < BOARD_SIZE; x++)
		{
			delete _squares[y][x];
		}
	}
}

// gives back nullptr if the square is empty,
// and also if someone asks about a square outside the board
Piece* Board::getPiece(int x, int y) const
{
	if (!isInside(x, y))
	{
		return nullptr;
	}
	return _squares[y][x];
}

void Board::movePiece(int srcX, int srcY, int dstX, int dstY)
{
	Piece* piece = takePiece(srcX, srcY);
	Piece* eaten = takePiece(dstX, dstY);

	delete eaten; // if the target was empty it's nullptr, and delete does nothing
	putPiece(piece, dstX, dstY);
}

Piece* Board::takePiece(int x, int y)
{
	Piece* piece = _squares[y][x];
	_squares[y][x] = nullptr;
	return piece;
}

void Board::putPiece(Piece* piece, int x, int y)
{
	_squares[y][x] = piece;

	if (piece != nullptr)
	{
		piece->setPosition(x, y);
	}
}

// the rook, the bishop and the queen all use this one,
// so we wrote it once here instead of 3 times
bool Board::isPathClear(int srcX, int srcY, int dstX, int dstY) const
{
	// which way do we walk? -1, 0 or 1 on each side
	int stepX = 0;
	int stepY = 0;

	if (dstX > srcX) stepX = 1;
	if (dstX < srcX) stepX = -1;
	if (dstY > srcY) stepY = 1;
	if (dstY < srcY) stepY = -1;

	int x = srcX + stepX;
	int y = srcY + stepY;

	// we stop one square before the target,
	// because the target is allowed to have an enemy on it
	while (x != dstX || y != dstY)
	{
		if (_squares[y][x] != nullptr)
		{
			return false;
		}
		x += stepX;
		y += stepY;
	}

	return true;
}

// can any piece of this color eat on (x, y)?
// we use it to know if a king is in check
bool Board::isSquareAttacked(int x, int y, bool byWhite) const
{
	for (int row = 0; row < BOARD_SIZE; row++)
	{
		for (int col = 0; col < BOARD_SIZE; col++)
		{
			Piece* piece = _squares[row][col];

			if (piece == nullptr || piece->isWhite() != byWhite)
			{
				continue;
			}
			if (col == x && row == y)
			{
				continue; // a piece can't attack the square it stands on
			}
			if (piece->canAttack(x, y, *this))
			{
				return true;
			}
		}
	}

	return false;
}

// first we look for the king,
// then we ask if the other color attacks his square
bool Board::isInCheck(bool white) const
{
	char king = white ? 'K' : 'k';

	for (int y = 0; y < BOARD_SIZE; y++)
	{
		for (int x = 0; x < BOARD_SIZE; x++)
		{
			if (_squares[y][x] != nullptr && _squares[y][x]->getType() == king)
			{
				return isSquareAttacked(x, y, !white);
			}
		}
	}

	return false; // no king? can happen in our tests, so no check
}

// turns the board back into 64 letters, same as the protocol
string Board::toString() const
{
	string result = "";

	for (int y = 0; y < BOARD_SIZE; y++)
	{
		for (int x = 0; x < BOARD_SIZE; x++)
		{
			if (_squares[y][x] == nullptr)
			{
				result += EMPTY_SQUARE;
			}
			else
			{
				result += _squares[y][x]->getType();
			}
		}
	}

	return result;
}

// prints the board in the black window.
// it helped us a lot when something didn't work
void Board::print() const
{
	string layout = toString();

	cout << endl;
	for (int y = 0; y < BOARD_SIZE; y++)
	{
		cout << BOARD_SIZE - y << "  ";
		for (int x = 0; x < BOARD_SIZE; x++)
		{
			cout << layout[y * BOARD_SIZE + x] << ' ';
		}
		cout << endl;
	}
	cout << "   a b c d e f g h" << endl << endl;
}

bool Board::isInside(int x, int y)
{
	return x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE;
}

// gets a letter and makes the right piece.
// want a new piece? just add a case here
Piece* Board::createPiece(char type, int x, int y)
{
	switch (tolower(type))
	{
	case 'r':
		return new Rook(type, x, y);
	case 'n':
		return new Knight(type, x, y);
	case 'b':
		return new Bishop(type, x, y);
	case 'q':
		return new Queen(type, x, y);
	case 'k':
		return new King(type, x, y);
	case 'p':
		return new Pawn(type, x, y);
	default:
		return nullptr; // '#' means an empty square
	}
}
