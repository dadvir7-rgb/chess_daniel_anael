# Chess - Daniel & Anael

Chess project in C++ (Backend). The graphics (`chessGraphics.exe`, written in C#) talk to our code through a named pipe (`Pipe.h`).

## Running
1. Run `Ex7-8Files/chessGraphics.exe`.
2. Open `Ex7-8Files/Chess.sln` in Visual Studio 2022 and run it (Ctrl+F5).
3. Play in the graphics window.

Without the graphics the program asks what to do: `0` try again, `1` exit, `2` play in the console (type moves like `e2e4`, `quit` to exit).

## Structure
| File | Role |
|------|------|
| `uml.png` | Class diagram |
| `main.cpp` | Connects to the graphics, passes the moves to `Game` and sends back the answer code |
| `Game` | Whose turn it is, all the checks of a move (codes 0-8), check and checkmate |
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
| 8 | Checkmate |

## What works
- [x] All the pieces move and eat correctly
- [x] Check, and a player can't put himself in check
- [x] Checkmate (bonus)
- [x] Castling (bonus) - type the king's move (e1g1); the backend moves the rook too
- [x] En passant (bonus)
- [x] Promotion to a queen (bonus) - not supported by the graphics
- [x] On Linux (GitHub tests) only the answer codes are printed

> The graphics only move the piece from the source to the target, so after castling / en passant / promotion
> the screen may not show the rook, the eaten pawn or the new queen. The backend keeps the real board.
