# 🎮 Tic Tac Toe SDL3

A modern, cross-platform **Tic Tac Toe (3x3)** game built from scratch using **C++** and the **SDL3 (Simple DirectMedia Layer)** graphics library. The project utilizes clean Object-Oriented Programming (OOP) design and incorporates the **Minimax AI Algorithm** for an unbeatable single-player experience.

---

## ✨ Features

- 👥 **Player vs Player (PvP):** Play locally with a friend on the same machine.
- 🤖 **Player vs Computer (PvE):** Challenge an intelligent AI powered by the **Minimax Algorithm** (The computer plays perfectly; it can only result in an AI win or a draw).
- 🎨 **Asset-Based Rendering:** Utilizes custom textures (`X.png` and `O.png`) and true-type fonts (`font.ttf`) for a polished visual style.
- 📊 **In-Game Scoreboard:** Tracks and continuously updates scores for both sides at the top of the window.
- 🌟 **Win Highlights:** Automatically colors and highlights the winning 3-cell combination when a match ends.
- 🖥️ **Interactive Hover UI:** A clean, responsive main menu with mouse hover indicators and buttons.
- ⌨️ **Quick Keyboard Shortcuts:** Reset the game instantly or return to the main menu seamlessly.

---

## 🛠️ Built With

- **Language:** C++ (Standard C++17 or higher recommended)
- **Graphics Framework:** [SDL3](https://github.com/libsdl-org/SDL)
- **Font Rendering:** [SDL3_ttf](https://github.com/libsdl-org/SDL_ttf)
- **Core AI Logic:** Recursive Minimax decision tree.

---

## 📂 Directory Structure

```text
TicTacToeSDL3/
│
├── public/                 # Game public and textures
│   ├── font.ttf            # Custom TrueType font
│   ├── X.png               # X player texture piece
│   └── O.png               # O player texture piece
│
├── src/                    # All C++ source headers and implementations
│   ├── main.cpp            # Application entryway
│   ├── Game.cpp / Game.h   # Core Game Engine loop, event pollers, and states
│   ├── Board.cpp / Board.h # Grid matrix logic, move validation, and victory checking
│   ├── AI.cpp / AI.h       # Minimax artificial intelligence algorithms
│   └── UI.cpp / UI.h       # Text rendering utility wraps
│
├── screenshots/            # Repository visual references
│   ├── menu.png            # Main menu interface
│   ├── pvp.png             # Player vs Player gameplay screenshot
│   └── pvc.png             # Player vs Computer gameplay screenshot
│
├── README.md               # Documentation guide
└── .gitignore              # Files to exclude from Git tracking

```

---

## 🎮 How to Play

### Controls

* **Main Menu:** Move your **Mouse** to highlight options. **Left-click** to select a game mode or exit.
* **Gameplay Grid:** **Left-click** inside any empty square to place your piece (X or O).
* **Shortcuts:**
* Press `R` to restart the current match (keeps cumulative score intact).
* Press `ESC` to abandon the match and safely return to the Main Menu.



---

## 📸 Screenshots

### Main Menu

### Player vs Player

### Player vs Computer

---

## 🚀 Build and Run

### Prerequisites

Ensure your environment variable paths are set up with **SDL3** and **SDL3_ttf** development libraries.

### Compilation

Open your terminal inside the root directory and compile using `g++`:

```bash
g++ src/*.cpp -lSDL3 -lSDL3_ttf -o game

```

### Running the Executable

```bash
./game

```

---

## 📄 License & Contribution

This repository is tailored for educational purposes to demonstrate game loop structures and AI tree graphs in C++. Pull Requests to scale the matrix size (e.g., 5x5 Caro) or introduce audio channels are highly welcome!

```

```