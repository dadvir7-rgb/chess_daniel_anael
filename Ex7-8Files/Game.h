#pragma once
#include <string>
#include "Board.h"

// the board at the start of the game.
// the last letter is whose turn it is (0 = white)
#define START_LAYOUT "rnbqkbnrpppppppp################################PPPPPPPPRNBQKBNR0"

// the codes we send back to the graphics
#define VALID '0'
#define CHECK '1'
#define NO_PIECE_IN_SOURCE '2'
#define OWN_PIECE_IN_TARGET '3'
#define SELF_CHECK '4'
#define INVALID_INDEX '5'
#define ILLEGAL_MOVE '6'
#define SAME_SQUARE '7'
#define CHECKMATE '8'

class Game
{
public:
	Game(const std::string& layout = START_LAYOUT);

	// gets a move like "e2e4", makes it if it's ok, and returns the code
	char handleMove(const std::string& move);

	std::string getBoardString() const;
	void printBoard() const;
	bool isOver() const;

private:
	Board _board;
	bool _isWhiteTurn;
	bool _isOver; // becomes true after mate

	char checkMove(int srcX, int srcY, int dstX, int dstY);
	bool leavesKingInCheck(int srcX, int srcY, int dstX, int dstY);
	bool hasLegalMove();

	static bool parseSquare(char file, char rank, int& x, int& y);
};
