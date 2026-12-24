#pragma once
#include <string>
#include "Piece.h"

#define BOARD_SIZE 8 // squares in every row and column
#define NO_SQUARE -1 // used when there is no en passant square

/*
	The board owns all the pieces (has-a): it creates them, moves them and deletes them.
	It can answer questions about the position (is the path clear? is the king in check?),
	but it doesn't know whose turn it is or which moves are legal - that's Game's job.
*/
class Board
{
public:
	/*
		input: 64 letters from the protocol, from a8 (top left) to h1 (bottom right).
		'#' is an empty square.
	*/
	explicit Board(const std::string& layout);
	// Deletes all the pieces that are still on the board
	~Board();

	// The board holds raw pointers, so copying it would delete the pieces twice
	Board(const Board&) = delete;
	Board& operator=(const Board&) = delete;

	// output: the piece on the square, or nullptr if it's empty
	Piece* getPiece(int x, int y) const;

	/*
		Real move: moves a piece, eats (deletes) whatever is in the target
		and marks the piece as moved. Doesn't check anything.
		input: source square (must have a piece) and target square, both inside the board
	*/
	void movePiece(int srcX, int srcY, int dstX, int dstY);

	/*
		Low level functions for "what if" checks - nothing is deleted.
		takePiece removes a piece from the board and returns it (or nullptr),
		putPiece puts it back on an empty square.
	*/
	Piece* takePiece(int x, int y);
	void putPiece(Piece* piece, int x, int y);

	// Replaces a pawn that reached the last row with a queen of the same color
	void promote(int x, int y);

	/*
		input: two squares on the same row, column or diagonal
		output: true if all the squares between them (not including them) are empty
	*/
	bool isPathClear(int srcX, int srcY, int dstX, int dstY) const;

	// output: true if a piece of the given color attacks the square
	bool isSquareAttacked(int x, int y, bool byWhite) const;

	// output: true if the king of the given color is attacked right now
	bool isInCheck(bool white) const;

	// En passant - the square a pawn just skipped when it moved two squares
	void setEnPassant(int x, int y);
	bool isEnPassant(int x, int y) const;

	// output: the 64 letters of the board in the protocol format
	std::string toString() const;

	// Prints the board to the console with a-h / 1-8 around it (for debugging)
	void print() const;

	// output: true if both coordinates are between 0 and 7
	static bool isInside(int x, int y);

private:
	Piece* _squares[BOARD_SIZE][BOARD_SIZE]; // [y][x], nullptr = empty square
	int _enPassantX;                         // NO_SQUARE if the last move wasn't a double pawn step
	int _enPassantY;

	/*
		Factory - turns a protocol letter into the right piece object.
		input: the letter and the square of the piece
		output: a new piece (the board has to delete it), or nullptr for an empty square
	*/
	static Piece* createPiece(char type, int x, int y);
};
