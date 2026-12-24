/*
	Chess project - entry point of the program.
	main connects to the Frontend (chessGraphics.exe) through the pipe,
	passes every move to Game and sends the answer back.

	On Linux (the automatic tests on GitHub) Pipe doesn't use a real pipe:
	getMessageFromGraphics reads from cin and sendMessageToGraphics prints to cout.
	That's why every extra print here is inside #ifdef _WIN32 - the tests expect
	to see only the answer codes.
*/
#include "Pipe.h"
#include "Game.h"
#include <iostream>
#include <string>
#include <thread>
#include <chrono>

#define QUIT_COMMAND "quit"
#define RETRY_DELAY_MS 5000

void playWithGraphics(Game& game, Pipe& pipe);
#ifdef _WIN32
void playInConsole(Game& game);
#endif

int main()
{
	Game game;
	Pipe pipe;
	bool isConnected = pipe.connect(); // always true on Linux

#ifdef _WIN32
	std::string answer;
	while (!isConnected)
	{
		std::cout << "Can't connect to the graphics (run chessGraphics.exe first)" << std::endl;
		std::cout << "0 - try again, 1 - exit, 2 - play in the console" << std::endl;
		std::cin >> answer;

		if (answer == "0")
		{
			std::cout << "Trying to connect again..." << std::endl;
			std::this_thread::sleep_for(std::chrono::milliseconds(RETRY_DELAY_MS));
			isConnected = pipe.connect();
		}
		else if (answer == "2")
		{
			playInConsole(game);
			return 0;
		}
		else
		{
			return 0;
		}
	}
#endif

	playWithGraphics(game, pipe);
	pipe.close();

	return 0;
}

/*
	The protocol with the Frontend:
	1. At the start we send the board (65 letters + NULL).
	2. The Frontend sends a move ("e2e4"), we answer with a code (1 letter + NULL).
	3. Until the Frontend sends "quit".
	input: the game and a connected pipe
	output: none
*/
void playWithGraphics(Game& game, Pipe& pipe)
{
	char msgToGraphics[BUFFER_SIZE] = { 0 };

#ifdef _WIN32
	// The tests on Linux don't expect the starting board, only the codes
	strcpy_s(msgToGraphics, game.getBoardString().c_str());
	pipe.sendMessageToGraphics(msgToGraphics);
#endif

	std::string msgFromGraphics = pipe.getMessageFromGraphics();
	// Empty = the input ended (on Linux) or the pipe was closed
	while (msgFromGraphics != QUIT_COMMAND && !msgFromGraphics.empty())
	{
		msgToGraphics[0] = game.handleMove(msgFromGraphics);
		msgToGraphics[1] = '\0';
		pipe.sendMessageToGraphics(msgToGraphics);

#ifdef _WIN32
		game.printBoard();
#endif

		msgFromGraphics = pipe.getMessageFromGraphics();
	}
}

#ifdef _WIN32
/*
	Playing without the Frontend - what we used to check the code before
	the graphics were connected (the guidelines recommend to start in the console).
	input: the game
	output: none
*/
void playInConsole(Game& game)
{
	std::string move;

	game.printBoard();
	std::cout << "Move (e.g. e2e4, quit to exit): ";
	while (std::cin >> move && move != QUIT_COMMAND)
	{
		std::cout << game.handleMove(move) << std::endl;
		game.printBoard();

		if (game.isOver())
		{
			std::cout << "Checkmate!" << std::endl;
			return;
		}
		std::cout << "Move (e.g. e2e4, quit to exit): ";
	}
}
#endif
