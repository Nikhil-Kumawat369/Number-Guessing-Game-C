# Number Guessing Game C

Number Guessing Game C is a terminal-based number guessing game written in C. Players can guess a randomly generated number in the fixed classic range or configure a non-negative custom range.

## Features

- Classic mode guesses a number from 1 to 100 and tracks the fewest attempts as a local high score.
- Custom mode uses a player-selected range and does not update the high score.
- Both modes report whether each guess is too high or too low and reject guesses outside the active range.
- The main menu provides a settings option to erase the saved classic-mode high score.
- Player names are displayed during the game and at the end of a round.

## Project Structure

```text
.
|-- include/                 # Header declarations
|   |-- file_io.h             # High-score persistence interface
|   |-- game.h                # Game mode and random number interfaces
|   |-- string_fun.h          # Input and string helper interfaces
|   `-- ui_fun.h              # Menu and prompt interfaces
|-- src/                      # C implementation files
|   |-- file_io.c             # Reads, writes, and deletes the high-score file
|   |-- game.c                # Number generation and game modes
|   |-- main.c                # Program entry point
|   |-- string_fun.c          # Input and string helpers
|   `-- ui_fun.c              # Menu, settings, and player prompts
|-- .gitignore                # Ignores the executable and local high-score file
|-- LICENSE                   # MIT License
`-- README.md                 # Project documentation
```

## Prerequisites

- GCC or another C compiler that supports the standard C library.
- A terminal for running the compiled program.

No third-party libraries are required.

## Build and Run

From the repository root, compile the source files with GCC.

Windows PowerShell:

```powershell
gcc -std=c11 -Wall -Wextra -Iinclude src\main.c src\game.c src\ui_fun.c src\string_fun.c src\file_io.c -o game.exe
.\game.exe
```

macOS or Linux:

```sh
gcc -std=c11 -Wall -Wextra -Iinclude src/main.c src/game.c src/ui_fun.c src/string_fun.c src/file_io.c -o game
./game
```

## Usage

Choose an option from the menu: `1` starts classic mode, `2` starts custom mode, `3` opens high-score settings, and `4` exits. Classic mode asks for a name and accepts guesses from 1 through 100. Custom mode asks for a name and a minimum and maximum; the minimum must be non-negative and less than the maximum.

The program creates or updates `High_Score.txt` in the current working directory when a classic-mode run sets a new record. The settings option can delete this file. Custom-mode results are not saved.

## License

This project is distributed under the MIT License. See [LICENSE](LICENSE) for the license text.
