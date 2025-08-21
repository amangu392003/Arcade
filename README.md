# 🕹️ Arcade Project - Developer Documentation

## 📆 Overview

This is a modular C++ arcade project where the core engine dynamically loads games and graphics libraries (.so) at runtime.  
It supports:
- Dynamic switching of games and graphics libraries (SDL2 and Ncurses).
- A common interface for all games (IGame) and all graphics (IDisplay).
- A simple game loop that handles user inputs and updates the screen at 30 FPS.

---

## 📁 Project Structure


.
├── include/               # Interfaces: IGame, IDisplay, GameState
├── src/
│   ├── core/              # Core engine and library loader
│   ├── games/             # Game implementations (snake, pong, pacman, menu)
│   ├── displays/          # Display implementations (ncurses, sdl2)
│   └── main.cpp           # Entry point
├── lib/                   # Compiled .so game and display libraries
├── assets/                # SDL font (for text rendering)
├── Makefile               # Compilation rules


---

## 🔄 How It Works

### 🧠 CoreManager

Located in src/core/src/CoreManager.cpp, this is the heart of the system.

- It loads a graphics .so dynamically via dlopen and dlsym.
- It also loads the first game .so dynamically.
- It runs the main loop:
  - Gets input events (like WASD, q, 2, 3...).
  - Sends input to the game.
  - Renders the game state using the current display.
  - Switches game/display based on input.
  - FPS capped at 30.

### 🔌 Dynamic Loading

In LibraryLoader:
cpp
dlopen()
dlsym()
dlclose()

> This allows us to plug in new games or displays *without recompiling the core*.

### 🧹 IGame Interface

All games (Snake, Pong, etc.) implement this interface. They must define:
- init()
- update(events)
- shutdown()
- getGameObjects() – returns list of objects to render

Each object is a struct with:
cpp
struct GameObject {
    int x, y, sizex, sizey;
    std::string asset, color, text;
    char symbol;
};


### 💻 IDisplay Interface

All display libraries (Ncurses, SDL) implement this interface. They handle:
- Screen drawing
- Getting user input events
- Converting GameObject to screen render

---

## 🔧 Controls

| Key   | Action                      |
|-------|-----------------------------|
| WASD| Move (directional control)  |
| q   | Quit                        |
| 2   | Switch display              |
| 3   | Switch game                 |
| r   | Restart current game        |
| m   | Toggle back to menu         |

---

## 🛠️ How to Compile & Run

bash
make re
./arcade lib/arcade_ncurses.so

Or use lib/arcade_sdl2.so for SDL version (if you have SDL2 installed).

---

## 🧪 Adding a New Game

1. Create a class that inherits from IGame.
2. Implement all required methods (init, update, etc.).
3. Add a createGame() and destroyGame() extern "C" function:
cpp
extern "C" IGame* createGame() { return new MyGame(); }
extern "C" void destroyGame(IGame* game) { delete game; }

4. Compile it as a .so:
bash
g++ -shared -o lib/arcade_mynewgame.so mygame.o


---

## 👀 Tips

- Want to debug? You can std::cout inside the games or displays.
- Keep games simple and stateless to avoid crashy behavior when switching.
- Always use dynamic memory carefully — all games and displays are loaded/unloaded many times.

---