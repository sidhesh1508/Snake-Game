<<<<<<< HEAD
# Snake Game with BFS Pathfinding
![Snake game demo](Docs/snakegame.gif)

A grid-based Snake game written in C++ using Raylib. The player can control the snake manually or turn on automatic movement, which uses Breadth-First Search (BFS) to find a route to the fruit.

## Features

- Move the snake with the arrow keys or WASD.
- Collect fruit to increase your score and grow the snake.
- Show or hide the route to the fruit.
- Let the snake automatically follow the route.
- Restart the game after losing or filling the board.

## Controls

| Key | Action |
|---|---|
| Arrow keys or WASD | Move the snake |
| P | Show or hide the route |
| F | Turn automatic movement on or off |
| R | Restart the game |

## Pathfinding

The game uses Breadth-First Search to look through neighboring grid cells and find a route from the snake’s head to the fruit. It avoids the snake’s body where possible. Press **P** to display the route or **F** to make the snake follow it automatically.

## Requirements

- C++ compiler
- Raylib
- Visual Studio project files are included

Open `project1.vcxproj` in Visual Studio. If Raylib is installed in a different location, update the project’s Raylib include and library paths in the project settings.

## Project Files

- `main.cpp` — starts the game
- `Snake.h` — declares the Snake class and game data
- `Snake.cpp` — contains the game logic, drawing, and BFS pathfinding
- `project1.vcxproj` — Visual Studio project file
=======
!\[Snake game demo](Docs/memorygame.gif)



>>>>>>> 152bf2f (Add snake gameplay GIF to README)
