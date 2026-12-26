#pragma once
#include <string>
#include "Board.h"

// The starting board from the protocol. The last letter: '0' = white starts
#define START_LAYOUT "rnbqkbnrpppppppp################################PPPPPPPPRNBQKBNR0"

// The answer codes we send back after every move
#define VALID '0'
#define CHECK '1'               // valid, and the other player is in check
#define NO_PIECE_IN_SOURCE '2'
#define OWN_PIECE_IN_TARGET '3'
#define SELF_CHECK '4'          // the move would leave your own king in check
#define INVALID_INDEX '5'
#define ILLEGAL_MOVE '6'
#define SAME_SQUARE '7'

// Knows whose turn it is and decides if a move is legal
class Game
{
public:
	Game(const std::string& layout = START_LAYOUT);

	// Gets a move like "e2e4" and returns the answer code
	char handleMove(const std::string& move);

	std::string getBoardString() const;
	void printBoard() const;

private:
	Board _board;
	bool _isWhiteTurn;

	char checkMove(int srcX, int srcY, int dstX, int dstY);
	bool leavesKingInCheck(int srcX, int srcY, int dstX, int dstY);

	static bool parseSquare(char file, char rank, int& x, int& y);
};
