#include "Pipe.h"
#include "Game.h"
#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <fstream>

#define QUIT "quit"

void playWithGraphics(Game& game, Pipe& pipe);

#ifdef _WIN32
bool openGraphics();
void playInConsole(Game& game);
#endif

int main()
{
	Game game;
	Pipe pipe;
	bool isConnected = pipe.connect(); // on Linux this is always true

// everything that is only for Windows is inside #ifdef _WIN32,
// because the tests on GitHub run on Linux and expect only the codes
#ifdef _WIN32
	// the graphics are not open - open them and wait a bit
	if (!isConnected && openGraphics())
	{
		std::cout << "Opening chessGraphics.exe..." << std::endl;

		for (int i = 0; i < 20 && !isConnected; i++) // up to 10 seconds
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(500));
			isConnected = pipe.connect();
		}
	}

	std::string answer;
	while (!isConnected)
	{
		std::cout << "Can't connect to the graphics" << std::endl;
		std::cout << "0 - try again, 1 - exit, 2 - play in the console" << std::endl;
		std::cin >> answer;

		if (answer == "0")
		{
			std::cout << "Trying to connect again..." << std::endl;
			std::this_thread::sleep_for(std::chrono::milliseconds(5000));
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

// Sends the board, then answers every move until "quit"
void playWithGraphics(Game& game, Pipe& pipe)
{
	char msgToGraphics[BUFFER_SIZE] = { 0 };

#ifdef _WIN32
	// the graphics need the starting board (the tests don't want it)
	strcpy_s(msgToGraphics, game.getBoardString().c_str());
	pipe.sendMessageToGraphics(msgToGraphics);
#endif

	std::string msgFromGraphics = pipe.getMessageFromGraphics();

	// empty = the input ended or the graphics were closed
	while (msgFromGraphics != QUIT && msgFromGraphics != "")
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
// Opens chessGraphics.exe. Returns false if we can't find it
bool openGraphics()
{
	// from Visual Studio we run in the project folder
	if (std::ifstream("chessGraphics.exe"))
	{
		system("start \"\" chessGraphics.exe");
		return true;
	}

	// if Chess.exe is run from x64\Debug, the graphics are two folders up
	if (std::ifstream("..\\..\\chessGraphics.exe"))
	{
		system("start \"\" /D ..\\.. chessGraphics.exe");
		return true;
	}

	return false;
}

// Playing without the graphics - this is how we tested at the start
void playInConsole(Game& game)
{
	std::string move;

	game.printBoard();
	std::cout << "Move (e.g. e2e4, quit to exit): ";

	while (std::cin >> move && move != QUIT)
	{
		std::cout << game.handleMove(move) << std::endl;
		game.printBoard();
		std::cout << "Move (e.g. e2e4, quit to exit): ";
	}
}
#endif
