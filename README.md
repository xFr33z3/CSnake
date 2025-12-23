# Snake (terminal)

Tiny terminal snake written in C for macOS/Linux ttys.

## How to play
- Use the arrow keys to start moving and keep steering the snake.
- The snake wraps around the borders instead of dying on walls.
- Eat `#` fruits to grow; hitting your own body ends the game.

## Build and run
- Fast path: `./build_and_run.sh` (uses `cc -O3 main.c -o snake`).
- Manual: `cc -O3 main.c -o snake && ./snake`

Requirements: POSIX-compatible terminal (tested on macOS), a C compiler (`cc`/`gcc`/`clang`), and `termios`/`select` headers (standard on Unix-like systems).

## Project layout
- `main.c` – game loop, rendering, input, and snake logic.
- `build_and_run.sh` – convenience build/run script.

## Notes
- The program switches the terminal to raw mode; if a session looks odd after quitting, run `reset` in your shell.
- Tick speed is fixed in code (`TICK_TIME` in `main.c`); adjust and recompile if you want a faster or slower game.
