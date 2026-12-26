#pragma once
#include <string>
#include "Piece.h"

#define BOARD_SIZE 8

// the board keeps the 64 squares and owns the pieces on them
// (it creates them and it deletes them)
class Board
{
public:
	Board(const std::string& layout);
	~Board();

	Piece* getPiece(int x, int y) const;

	// moves a piece. if something is on the target, it gets eaten
	void movePiece(int srcX, int srcY, int dstX, int dstY);

	// take a piece off the board or put it back, without deleting it.
	// Game uses these to try a move and undo it
	Piece* takePiece(int x, int y);
	void putPiece(Piece* piece, int x, int y);

	// is everything between the source and the target empty?
	bool isPathClear(int srcX, int srcY, int dstX, int dstY) const;

	bool isSquareAttacked(int x, int y, bool byWhite) const;
	bool isInCheck(bool white) const;

	std::string toString() const;
	void print() const;

	static bool isInside(int x, int y);

private:
	Piece* _squares[BOARD_SIZE][BOARD_SIZE]; // [row][column], nullptr = empty square

	static Piece* createPiece(char type, int x, int y);
};
