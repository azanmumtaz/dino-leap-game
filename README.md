# Dino Leap Game

An endless runner game built in C++ using the **Allegro 5** library as a first-semester **Programming Fundamentals** project.

## Features
- **Player Name Entry:** Enter your name at startup (defaults to `Player` if left blank).
- **Endless Runner Gameplay:** Jump over incoming obstacles of randomized widths (`30`–`79` px) spawning every 1.5 seconds at 60 FPS.
- **Progressive Difficulty:** Obstacle speed increases by 30% (`speed_multiplier += 0.3`) every 15 seconds.
- **Persistent High Scores:** Saves and loads sorted high scores to/from `highscores.txt`, displaying the top score during gameplay.

## Controls
| Key | Action |
| --- | --- |
| `Enter` | Confirm player name on the start screen |
| `Backspace` | Edit player name on the start screen |
| `Space` | Jump |
| `R` | Restart after Game Over |

## Project Structure
- `main.cpp` — Game loop, physics, collision detection, rendering, and high-score persistence.
- `Project1.dev` — Dev-C++ project configuration.
- `highscores.txt` — Saved player high scores.

## Building & Running
This project was developed with **Dev-C++** and **Allegro 5.2** (C++11).

1. Install **Allegro 5.2** and **Dev-C++** (or MinGW-w64 `g++` with C++11 support).
2. Update the include/library paths in `Project1.dev` if your Allegro installation is not at `D:\allegro`.
3. Link against Allegro 5 (`allegro_monolith-5.2` or `allegro`, `allegro_primitives`, `allegro_font`, `allegro_ttf`).
4. Build and run `Project1.exe` with the required Allegro 5.2 DLLs available in the executable directory or `PATH`.
