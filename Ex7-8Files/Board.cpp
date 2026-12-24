#include "Board.h"
#include "Rook.h"
#include "King.h"
#include "Queen.h"
#include "Bishop.h"
#include "Knight.h"
#include "Pawn.h"
#include <iostream>
#include <cctype>

#define EMPTY_SQUARE '#' // how the protocol marks a square without a piece

/*
	Constructor - builds the board from a string and creates all the pieces.
	input: 64 letters, row after row, from a8 to h1
*/
Board::Board(const std::string& layout) : _enPassantX(NO_SQUARE), _enPassantY(NO_SQUARE)
{
	for (int y = 0; y < BOARD_SIZE; y++)
	{
		for (int x = 0; x < BOARD_SIZE; x++)
		{
			// The string is one long line, so row y starts at index y * BOARD_SIZE
			_squares[y][x] = createPiece(layout[y * BOARD_SIZE + x], x, y);
		}
	}
}

/*
	Destructor - the board created the pieces with new, so it is the one that deletes them.
*/
Board::~Board()
{
	for (int y = 0; y < BOARD_SIZE; y++)
	{
		for (int x = 0; x < BOARD_SIZE; x++)
		{
			delete _squares[y][x]; // delete on nullptr does nothing
		}
	}
}

/*
	Finds the piece on a square. The piece still belongs to the board - do not delete it.
	input: column and row
	output: the piece, or nullptr if the square is empty or outside the board
*/
Piece* Board::getPiece(int x, int y) const
{
	return isInside(x, y) ? _squares[y][x] : nullptr;
}

/*
	Moves a piece and eats whatever is in the target. Does not check that the move is legal.
	input: source square (must have a piece) and target square, different from each other
	output: none
*/
void Board::movePiece(int srcX, int srcY, int dstX, int dstY)
{
	Piece* piece = takePiece(srcX, srcY);

	delete takePiece(dstX, dstY); // the eaten piece (or nothing)
	putPiece(piece, dstX, dstY);

	piece->setMoved();
}

/*
	Removes a piece from the board without deleting it.
	input: the square
	output: the piece that was there, or nullptr
*/
Piece* Board::takePiece(int x, int y)
{
	Piece* piece = _squares[y][x];
	_squares[y][x] = nullptr;
	return piece;
}

/*
	Puts a piece on a square (the square should be empty).
	input: the piece and the square
	output: none
*/
void Board::putPiece(Piece* piece, int x, int y)
{
	_squares[y][x] = piece;
	if (piece != nullptr)
	{
		piece->setPosition(x, y); // the piece also saves its own square
	}
}

/*
	Promotion - we always choose a queen (the strongest piece).
	Note: the Frontend doesn't support it, so there the pawn will still look like a pawn.
	input: the square of the pawn
	output: none
*/
void Board::promote(int x, int y)
{
	Piece* pawn = takePiece(x, y);
	char queenType = pawn->isWhite() ? 'Q' : 'q';

	delete pawn;
	_squares[y][x] = new Queen(queenType, x, y);
	_squares[y][x]->setMoved();
}

/*
	Walks from the source to the target, one square at a time, and looks for a piece in the way.
	Works for straight lines and diagonals (rook, bishop, queen).
	input: source and target squares
	output: true if every square between them is empty
*/
bool Board::isPathClear(int srcX, int srcY, int dstX, int dstY) const
{
	// One square in the direction of the target: -1, 0 or 1 on each axis
	int stepX = (dstX > srcX) - (dstX < srcX);
	int stepY = (dstY > srcY) - (dstY < srcY);

	// Start one square after the source, so the piece doesn't block itself
	int currX = srcX + stepX;
	int currY = srcY + stepY;
	// Stop before the target - the target may hold an enemy piece
	while (currX != dstX || currY != dstY)
	{
		if (_squares[currY][currX] != nullptr)
		{
			return false; // something is in the way
		}

		currX += stepX;
		currY += stepY;
	}

	return true;
}

/*
	Goes over all the pieces of one side and asks each of them if it attacks the square.
	input: the square, and the color of the attacker
	output: true if at least one piece attacks it
*/
bool Board::isSquareAttacked(int x, int y, bool byWhite) const
{
	for (int row = 0; row < BOARD_SIZE; row++)
	{
		for (int col = 0; col < BOARD_SIZE; col++)
		{
			Piece* piece = _squares[row][col];

			if (piece != nullptr && piece->isWhite() == byWhite &&
				!(col == x && row == y) && piece->canAttack(x, y, *this))
			{
				return true;
			}
		}
	}

	return false;
}

/*
	Finds the king of the given color and checks if the other side attacks it.
	input: the color of the king
	output: true if the king is in check (false if there is no king, e.g. in test boards)
*/
bool Board::isInCheck(bool white) const
{
	char kingType = white ? 'K' : 'k';

	for (int y = 0; y < BOARD_SIZE; y++)
	{
		for (int x = 0; x < BOARD_SIZE; x++)
		{
			if (_squares[y][x] != nullptr && _squares[y][x]->getType() == kingType)
			{
				return isSquareAttacked(x, y, !white);
			}
		}
	}

	return false;
}

/*
	Saves the square a pawn skipped. Every move overwrites it, so en passant
	is possible only right after the double step.
	input: the square, or NO_SQUARE, NO_SQUARE to clear it
	output: none
*/
void Board::setEnPassant(int x, int y)
{
	_enPassantX = x;
	_enPassantY = y;
}

/*
	input: a square
	output: true if a pawn can eat en passant by moving to this square
*/
bool Board::isEnPassant(int x, int y) const
{
	return x == _enPassantX && y == _enPassantY;
}

/*
	Turns the board back into the protocol format (the opposite of the constructor).
	input: none
	output: 64 letters, from a8 to h1
*/
std::string Board::toString() const
{
	std::string result;

	for (int y = 0; y < BOARD_SIZE; y++)
	{
		for (int x = 0; x < BOARD_SIZE; x++)
		{
			result += _squares[y][x] ? _squares[y][x]->getType() : EMPTY_SQUARE;
		}
	}

	return result;
}

/*
	Prints the board to the console, with rank numbers on the left and file letters below.
	input: none
	output: none
*/
void Board::print() const
{
	std::string layout = toString();

	std::cout << std::endl;
	for (int y = 0; y < BOARD_SIZE; y++)
	{
		std::cout << BOARD_SIZE - y << "  "; // rank number
		for (int x = 0; x < BOARD_SIZE; x++)
		{
			std::cout << layout[y * BOARD_SIZE + x] << ' ';
		}
		std::cout << std::endl;
	}
	std::cout << "   a b c d e f g h" << std::endl << std::endl;
}

/*
	Checks that a square exists on the board.
	input: column and row
	output: true if both are between 0 and 7
*/
bool Board::isInside(int x, int y)
{
	return x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE;
}

/*
	Creates the right object for a letter. A new kind of piece needs a new case here.
	input: protocol letter and the square of the piece
	output: a new piece, or nullptr if the letter is not a known piece
*/
Piece* Board::createPiece(char type, int x, int y)
{
	// Lower case, so 'R' and 'r' reach the same case (Piece sets the color by itself)
	switch (std::tolower(static_cast<unsigned char>(type)))
	{
	case 'r': return new Rook(type, x, y);
	case 'k': return new King(type, x, y);
	case 'q': return new Queen(type, x, y);
	case 'b': return new Bishop(type, x, y);
	case 'n': return new Knight(type, x, y);
	case 'p': return new Pawn(type, x, y);
	default:  return nullptr; // '#' - empty square
	}
}
