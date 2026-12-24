# Chess - Daniel & Anael

Chess project in C++ (Backend). The graphics (`chessGraphics.exe`, written in C#) talk to our code through a named pipe (`Pipe.h`).

## Running
1. **First** run `Ex7-8Files/chessGraphics.exe` (double click) - the board window opens.
2. Then open `Ex7-8Files/Chess.sln` in Visual Studio 2022 and run it (Ctrl+F5).
3. Play in the graphics window - every move and its answer code are also printed in the console.

If `Chess.exe` was started before the graphics, it can't connect and asks in the console:
`0` try again (open the graphics and then type 0), `1` exit, `2` play in the console (moves like `e2e4`, `quit` to exit).

## Structure
| File | Role |
|------|------|
| `uml.png` | Class diagram |
| `main.cpp` | Connects to the graphics, passes the moves to `Game` and sends back the answer code |
| `Game` | Whose turn it is, all the checks of a move (codes 0-7), check |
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

## What works
- [x] All the pieces move and eat correctly (the pawn: one step, two from the start, eats diagonally)
- [x] Check (code 1), and a player can't put himself in check (code 4)
- [x] On Linux (GitHub tests) only the answer codes are printed

The bonuses (checkmate, castling, en passant, promotion) are not part of this version.
