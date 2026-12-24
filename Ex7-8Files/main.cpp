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
#define START_WAIT_MS 500  // time between connection attempts after opening the graphics
#define START_ATTEMPTS 20  // 20 * 0.5 = up to 10 seconds for the graphics to open

void playWithGraphics(Game& game, Pipe& pipe);
#ifdef _WIN32
void playInConsole(Game& game);
bool openGraphics();
#endif

int main()
{
	Game game;
	Pipe pipe;
	bool isConnected = pipe.connect(); // always true on Linux

#ifdef _WIN32
	// The graphics are not open yet - open them ourselves and wait until they're ready
	if (!isConnected && openGraphics())
	{
		std::cout << "Opening chessGraphics.exe..." << std::endl;
		for (int i = 0; i < START_ATTEMPTS && !isConnected; i++)
		{
			std::this_thread::sleep_for(std::chrono::milliseconds(START_WAIT_MS));
			isConnected = pipe.connect();
		}
	}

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
	Starts chessGraphics.exe. From Visual Studio the program runs in the project folder,
	where the graphics are. Running Chess.exe straight from x64\Debug, they're two folders up.
	input: none
	output: true if the graphics were started
*/
bool openGraphics()
{
	// The folders to look in - the graphics also run from their own folder
	const char* folders[] = { ".\\", "..\\..\\", "..\\" };

	for (const char* folder : folders)
	{
		std::string path = std::string(folder) + "chessGraphics.exe";
		if (GetFileAttributesA(path.c_str()) == INVALID_FILE_ATTRIBUTES)
		{
			continue; // not in this folder
		}

		STARTUPINFOA startup = { sizeof(startup) };
		PROCESS_INFORMATION process = { 0 };
		if (CreateProcessA(path.c_str(), NULL, NULL, NULL, FALSE, 0, NULL, folder, &startup, &process))
		{
			// We don't wait for it, so the handles are not needed
			CloseHandle(process.hProcess);
			CloseHandle(process.hThread);
			return true;
		}
	}

	return false;
}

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
		std::cout << "Move (e.g. e2e4, quit to exit): ";
	}
}
#endif
