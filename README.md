# Terminal Rover

Terminal Rover is a C++ terminal game. Pilot a rover across a 15×15 grid, avoid traps, and find the hidden goal. Each round places the goal and 40 traps at random. The rover can see tiles up to two moves away.

## Build and run

Run these commands in a Linux terminal with `g++` installed. On Windows, use a WSL terminal.

```bash
g++ -std=c++17 main.cpp -o terminal-rover
./terminal-rover
```

## Controls

| Key | Action |
| --- | --- |
| Arrow keys or WASD | Move the rover |
| `q` | End the round |
| `y` | Start a new round at the replay prompt |
| `n` | Quit at the replay prompt |

Keys work without pressing Enter.

## Map legend

| Symbol | Meaning |
| --- | --- |
| `R` | Rover |
| `X` | Trap |
| `G` | Goal |
| `.` | Clear tile |
| `?` | Tile outside the rover's current view |

Reaching the goal wins the round. Hitting a trap ends it. The game displays your move count at the end of each round.
