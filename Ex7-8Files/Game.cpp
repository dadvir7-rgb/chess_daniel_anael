#include "Game.h"

#define MOVE_LENGTH 4 // source square + target square, for example "e2e4"

/*
	Constructor - splits the layout: the first 64 letters are the board, the last one is the turn.
	input: 65 letters, same format as START_LAYOUT
*/
Game::Game(const std::string& layout) :
	_board(layout.substr(0, BOARD_SIZE * BOARD_SIZE)),
	_isWhiteTurn(layout[BOARD_SIZE * BOARD_SIZE] == '0')
{
}

/*
	Handles one move from the player:
	1. turns "e2e4" into coordinates (code 5 if it can't)
	2. runs all the checks (codes 2, 3, 4, 6, 7)
	3. makes the move and passes the turn
	4. checks if the other player is now in check (1)
	input: the move, for example "e2e4"
	output: answer code from MoveCode
*/
char Game::handleMove(const std::string& move)
{
	int srcX = 0, srcY = 0, dstX = 0, dstY = 0;

	// Code 5 - wrong length or a square outside the board.
	// The length is checked first, so move[0]-move[3] are safe to read
	if (move.length() != MOVE_LENGTH ||
		!parseSquare(move[0], move[1], srcX, srcY) ||
		!parseSquare(move[2], move[3], dstX, dstY))
	{
		return INVALID_INDEX;
	}

	char code = checkMove(srcX, srcY, dstX, dstY);
	if (code != VALID)
	{
		return code;
	}

	_board.movePiece(srcX, srcY, dstX, dstY);
	_isWhiteTurn = !_isWhiteTurn;

	// Now _isWhiteTurn is the other player - is their king attacked?
	return _board.isInCheck(_isWhiteTurn) ? CHECK : VALID;
}

/*
	Runs the checks in the order of the protocol. Every check relies on the
	ones before it (for example, we look at the piece only after we know it's there).
	input: source and target squares (inside the board)
	output: VALID if the move is legal, otherwise the error code
*/
char Game::checkMove(int srcX, int srcY, int dstX, int dstY)
{
	// Code 7 - the piece has to actually move
	if (srcX == dstX && srcY == dstY)
	{
		return SAME_SQUARE;
	}

	// Code 2 - empty square, or a piece of the other player
	Piece* piece = _board.getPiece(srcX, srcY);
	if (piece == nullptr || piece->isWhite() != _isWhiteTurn)
	{
		return NO_PIECE_IN_SOURCE;
	}

	// Code 3 - a player can't eat their own piece
	Piece* target = _board.getPiece(dstX, dstY);
	if (target != nullptr && target->isWhite() == _isWhiteTurn)
	{
		return OWN_PIECE_IN_TARGET;
	}

	// Code 6 - polymorphism: every piece checks its own movement rules
	if (!piece->isValidMove(dstX, dstY, _board))
	{
		return ILLEGAL_MOVE;
	}

	// Code 4 - a player can't leave their own king in check
	if (leavesKingInCheck(srcX, srcY, dstX, dstY))
	{
		return SELF_CHECK;
	}

	return VALID;
}

/*
	"What if" - moves the piece for a moment, checks the king and moves everything back.
	Nothing is deleted, the eaten piece is only taken off the board and then returned.
	input: a move that already passed the other checks
	output: true if the king of the current player would be in check
*/
bool Game::leavesKingInCheck(int srcX, int srcY, int dstX, int dstY)
{
	Piece* eaten = _board.takePiece(dstX, dstY);
	Piece* piece = _board.takePiece(srcX, srcY);
	_board.putPiece(piece, dstX, dstY);

	bool inCheck = _board.isInCheck(_isWhiteTurn);

	// Back to how it was
	_board.takePiece(dstX, dstY);
	_board.putPiece(piece, srcX, srcY);
	_board.putPiece(eaten, dstX, dstY);

	return inCheck;
}

/*
	Describes the current state of the game in the protocol format.
	input: none
	output: 65 letters - the board + '0' for white's turn or '1' for black's turn
*/
std::string Game::getBoardString() const
{
	return _board.toString() + (_isWhiteTurn ? '0' : '1');
}

/*
	Prints the board (only used on Windows, see main).
	input: none
	output: none
*/
void Game::printBoard() const
{
	_board.print();
}

/*
	Converts a square from the protocol to board coordinates, for example "a1" -> x = 0, y = 7.
	input: file letter and rank digit
	output: x, y (by reference), and true if the square is inside the board
*/
bool Game::parseSquare(char file, char rank, int& x, int& y)
{
	x = file - 'a';                // 'a' -> 0, 'h' -> 7
	y = BOARD_SIZE - (rank - '0'); // rank 8 is row 0 (top of the board)

	return Board::isInside(x, y);
}
