# Chess - Daniel & Anael

Chess project in C++ (Backend). The graphics (`chessGraphics.exe`, written in C#) talk to our code through a named pipe (`Pipe.h`).

## Running
Open `Ex7-8Files/Chess.sln` in Visual Studio 2022 and run it (Ctrl+F5).
If `chessGraphics.exe` is not open yet, the program opens it by itself and connects to it.
Every move and its answer code are also printed in the console.

If it still can't connect, it asks in the console:
`0` try again, `1` exit, `2` play in the console (moves like `e2e4`, `quit` to exit).

## Structure
| File | Role |
|------|------|
| `uml.png` | Class diagram |
| `main.cpp` | Connects to the graphics, passes the moves to `Game` and sends back the answer code |
| `Game` | Whose turn it is, all the checks of a move (codes 0-7), check and checkmate |
| `Board` | Owns the 64 squares and the pieces, path checks, "is this square attacked" |
| `Piece` | Abstract base class - every piece implements `isValidMove` |
| `Rook`, `Knight`, `Bishop`, `Queen`, `King`, `Pawn` | The movement rules of each piece |
| `Pipe.h`, `stdafx.*`, `targetver.h`, `chessGraphics.exe` | Provided with the project |

## Answer codes
| Code | Meaning |
|------|---------|
| 0 | Legal move |
| 1 | Legal move, the other player is in check |
| 2 | No piece of the current player in the source square |
| 3 | The current player has a piece in the target square |
| 4 | The move would put the current player in check |
| 5 | Square outside the board / wrong format |
| 6 | The piece can't move like that |
| 7 | Source and target are the same square |
| 8 | Checkmate - the game is over |

## What works
- [x] All the pieces move and eat correctly (the pawn: one step, two from the start, eats diagonally)
- [x] Check (code 1), and a player can't put himself in check (code 4)
- [x] Bonus: checkmate (code 8) - check, and the other player has no legal move
- [x] On Linux (GitHub tests) only the answer codes are printed

The other bonuses (castling, en passant, promotion) are not part of this version.
# chess_daniel_anael
