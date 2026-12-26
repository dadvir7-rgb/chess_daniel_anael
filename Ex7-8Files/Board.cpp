#include "Board.h"
#include "Rook.h"
#include "King.h"
#include "Queen.h"
#include "Bishop.h"
#include "Knight.h"
#include "Pawn.h"
#include <iostream>
#include <cctype>

#define EMPTY_SQUARE '#'

// layout = 64 letters, from a8 (top left) to h1 (bottom right)
Board::Board(const std::string& layout)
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

// Returns nullptr if the square is empty or outside the board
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

	delete eaten; // nothing happens if the target was empty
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

// Used by the rook, the bishop and the queen
bool Board::isPathClear(int srcX, int srcY, int dstX, int dstY) const
{
	// which way to walk: -1, 0 or 1
	int stepX = 0;
	int stepY = 0;

	if (dstX > srcX) stepX = 1;
	if (dstX < srcX) stepX = -1;
	if (dstY > srcY) stepY = 1;
	if (dstY < srcY) stepY = -1;

	int x = srcX + stepX;
	int y = srcY + stepY;

	// stop before the target - there can be an enemy there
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

// Does any piece of this color attack the square?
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
				continue; // a piece doesn't attack its own square
			}
			if (piece->canAttack(x, y, *this))
			{
				return true;
			}
		}
	}

	return false;
}

// Finds the king and checks if the other side attacks it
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

	return false; // no king on the board
}

// The board as 64 letters (like the protocol)
std::string Board::toString() const
{
	std::string result = "";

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

// For debugging in the console
void Board::print() const
{
	std::string layout = toString();

	std::cout << std::endl;
	for (int y = 0; y < BOARD_SIZE; y++)
	{
		std::cout << BOARD_SIZE - y << "  ";
		for (int x = 0; x < BOARD_SIZE; x++)
		{
			std::cout << layout[y * BOARD_SIZE + x] << ' ';
		}
		std::cout << std::endl;
	}
	std::cout << "   a b c d e f g h" << std::endl << std::endl;
}

bool Board::isInside(int x, int y)
{
	return x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE;
}

// Makes the right piece from a letter of the protocol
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
		return nullptr; // '#' = empty square
	}
}
