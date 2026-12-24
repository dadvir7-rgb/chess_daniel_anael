#pragma once
#include <string>
#include "Board.h"

/*
	Starting board from the protocol: 64 squares + whose turn it is ('0' = white starts).
	White is at the bottom, the queen is on the left of the king.
*/
#define START_LAYOUT "rnbqkbnrpppppppp################################PPPPPPPPRNBQKBNR0"

// Answer codes after every move (from the protocol)
enum MoveCode : char
{
	VALID = '0',                // legal move, it was made and the turn passed
	CHECK = '1',                // legal move, and now the other player is in check
	NO_PIECE_IN_SOURCE = '2',   // no piece of the current player in the source square
	OWN_PIECE_IN_TARGET = '3',  // the current player already has a piece in the target
	SELF_CHECK = '4',           // after the move the current player would be in check
	INVALID_INDEX = '5',        // not in the "e2e4" format, or a square outside the board
	ILLEGAL_MOVE = '6',         // the piece can't move like that
	SAME_SQUARE = '7',          // the source and the target are the same square
	CHECKMATE = '8'             // legal move, and it's checkmate - the game is over
};

/*
	Runs the game: holds the board and the turn and checks every move.
	Game doesn't read or print anything by itself - main passes it the moves
	(from the Frontend or from the console) and sends back the answers.
*/
class Game
{
public:
	/*
		input: 65 letters - the board + whose turn it is (same format as START_LAYOUT).
		A different layout is handy for testing a specific situation.
	*/
	explicit Game(const std::string& layout = START_LAYOUT);

	/*
		Checks a move and, if it's legal, makes it and passes the turn.
		input: move in the protocol format, for example "e2e4"
		output: answer code from MoveCode
	*/
	char handleMove(const std::string& move);

	// output: the board in the protocol format - 64 squares + whose turn it is
	std::string getBoardString() const;

	// output: true after a checkmate
	bool isOver() const;

	// Prints the board to the console (for debugging)
	void printBoard() const;

private:
	Board _board;      // the squares and the pieces
	bool _isWhiteTurn; // true = white plays now, false = black
	bool _isOver;      // true after a checkmate

	/*
		All the checks of a move, without making it.
		Not const - it moves the piece for a moment to see if the king is safe.
		input: source and target squares (already inside the board)
		output: VALID or one of the error codes
	*/
	char checkMove(int srcX, int srcY, int dstX, int dstY);

	// output: true if after this move the king of the current player is in check
	bool leavesKingInCheck(int srcX, int srcY, int dstX, int dstY);

	// Makes a move that passed all the checks (including castling, en passant, promotion)
	void makeMove(int srcX, int srcY, int dstX, int dstY);

	// output: true if the current player has at least one legal move
	bool hasLegalMove();

	// output: true if the move is a pawn eating en passant
	bool isEnPassantMove(int srcX, int srcY, int dstX, int dstY) const;

	/*
		Converts a square like "e2" to board coordinates.
		input: file letter ('a'-'h') and rank digit ('1'-'8')
		output: x, y - the coordinates (returned by reference)
		        return value - false if the square is outside the board
	*/
	static bool parseSquare(char file, char rank, int& x, int& y);
};
