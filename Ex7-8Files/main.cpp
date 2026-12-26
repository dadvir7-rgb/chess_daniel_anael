#include "Pipe.h"
#include "Game.h"
#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <fstream>

using namespace std;

void playWithGraphics(Game& game, Pipe& pipe);

#ifdef _WIN32
bool openGraphics();
void playInConsole(Game& game);
#endif

int main()
{
	Game game;
	Pipe pipe;
	bool isConnected = pipe.connect(); // on Linux it's always true

// the tests on GitHub run on Linux and want to see only the codes,
// so everything else is only for Windows
#ifdef _WIN32
	// the graphics are closed - open them and wait a bit
	if (!isConnected && openGraphics())
	{
		cout << "Opening chessGraphics.exe..." << endl;

		for (int i = 0; i < 20 && !isConnected; i++) // 20 * 0.5 sec = 10 sec
		{
			this_thread::sleep_for(chrono::milliseconds(500));
			isConnected = pipe.connect();
		}
	}

	string answer;
	while (!isConnected)
	{
		cout << "Can't connect to the graphics" << endl;
		cout << "0 - try again, 1 - exit, 2 - play in the console" << endl;
		cin >> answer;

		if (answer == "0")
		{
			cout << "Trying to connect again..." << endl;
			this_thread::sleep_for(chrono::milliseconds(5000));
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

// send the board, then answer every move until "quit"
void playWithGraphics(Game& game, Pipe& pipe)
{
	char msgToGraphics[BUFFER_SIZE] = { 0 };

#ifdef _WIN32
	// the graphics need the board at the start (the tests don't)
	strcpy_s(msgToGraphics, game.getBoardString().c_str());
	pipe.sendMessageToGraphics(msgToGraphics);
#endif

	string msgFromGraphics = pipe.getMessageFromGraphics();

	// "" = the input ended / the graphics were closed
	while (msgFromGraphics != "quit" && msgFromGraphics != "")
	{
		msgToGraphics[0] = game.handleMove(msgFromGraphics);
		msgToGraphics[1] = '\0';
		pipe.sendMessageToGraphics(msgToGraphics);

#ifdef _WIN32
		game.printBoard();
		if (game.isOver())
		{
			cout << "Checkmate!" << endl;
		}
#endif

		msgFromGraphics = pipe.getMessageFromGraphics();
	}
}

#ifdef _WIN32
// opens chessGraphics.exe, false if we didn't find it
bool openGraphics()
{
	// from Visual Studio we are in the project folder
	if (ifstream("chessGraphics.exe"))
	{
		system("start \"\" chessGraphics.exe");
		return true;
	}

	// running Chess.exe from x64\Debug - the graphics are 2 folders up
	if (ifstream("..\\..\\chessGraphics.exe"))
	{
		system("start \"\" /D ..\\.. chessGraphics.exe");
		return true;
	}

	return false;
}

// without the graphics - this is how we tested at the start
void playInConsole(Game& game)
{
	string move;

	game.printBoard();
	cout << "Move (like e2e4, quit to exit): ";

	while (cin >> move && move != "quit")
	{
		cout << game.handleMove(move) << endl;
		game.printBoard();

		if (game.isOver())
		{
			cout << "Checkmate!" << endl;
			return;
		}
		cout << "Move (like e2e4, quit to exit): ";
	}
}
#endif
