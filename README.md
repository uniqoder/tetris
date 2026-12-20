
# Tetris

A terminal-based Tetris game written in C++.

## Features

- Classic Tetris-style gameplay in the terminal
- Keyboard controls for moving, rotating, speeding up, and dropping pieces
- Score and cleared-line tracking
- Adjustable falling speed
- Pause, restart, and quit options
- Inset, seamless, and ASCII block themes

## Controls

| Action | Key |
|---|---|
| Move Left | `A` |
| Move Right | `D` |
| Rotate | `W` |
| Soft Drop | `S` |
| Hard Drop | `Space` |
| Decrease speed | `[` |
| Increase speed | `]` |
| Pause / Unpause | `P` |
| Restart | `R` |
| Quit | `X` |
| Scale Up | `+` |
| Scale Down | `-` |
| Cycle block theme | `T` |

## Build
### Run from Releases

You can get a pre-built binary from [releases](https://github.com/uniqoder/tetris/releases), or run it directly using a single command.

```Powershell
irm https://raw.githubusercontent.com/uniqoder/tetris/main/install.ps1 | iex
```

### Build from Source

This project uses CMake.

```bash
cmake -S . -B build
cmake --build build
```

Run the generated executable from the build directory.

## Gameplay

The objective is to arrange falling pieces to complete horizontal lines. Completed lines are cleared, and the score increases. The game ends when a new piece cannot be placed on the board.

## Requirements

- A C++ compiler
- CMake
- A terminal that supports the game's rendering output