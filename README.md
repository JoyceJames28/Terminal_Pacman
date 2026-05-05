# Terminal Pacman: Hardware-Controlled C++ Maze Game

Terminal Pacman (originally *Maze Runner*) is a text-based action-adventure game built entirely in C++ that runs in the Windows command line. It challenges players to navigate a maze, collect points, and avoid an enemy that dynamically tracks their movements.

To bridge software and hardware, the game includes a custom serial communication implementation that allows the player to be controlled using an Arduino Uno and an analog joystick.

## Tech Stack
- **Language**: C++ (Standard Library + Windows API)
- **Hardware**: Arduino Uno, analog joystick
- **Algorithms**: Breadth-First Search (BFS), bubble sort, linear search
- **Concepts**: Serial port communication, file I/O, vectors

## Game Features & Mechanics
- **Dynamic enemy tracking**: the enemy computes a shortest path to the player in real-time using BFS to navigate around walls.
- **Hardware control**: the Arduino streams direction tokens (`U`, `D`, `L`, `R`) over a USB serial COM port; the C++ game loop reads and parses these tokens each frame.
- **Progressive difficulty**: enemy movement speed increases as the player reaches point milestones (100 and 200 points).
- **Persistent scoreboard**: player high scores are stored in `scoreboard.txt` and the Top 5 are displayed.
- **Life management**: the player has three lives (hearts). On contact with the enemy, a life is lost and the player respawns.

## System Architecture
Data flow:

Joystick → Arduino (reads analog axes) → Serial tokens (`L/R/U/D`) → C++ game loop (reads serial each frame) → terminal rendering + game state updates

### Software Implementation (C++)
- `src/main.cpp`: main game loop. Reads joystick serial input, updates player/enemy state, tracks points/lives, and renders frames.
- `src/pathfinding.cpp`: BFS pathfinding used for enemy pursuit; stores the computed path in a stack-like queue.
- `src/game_map.cpp`: the maze layout and map rendering.
- `src/console.cpp`: Windows console cursor positioning (`go_to_xy`) and screen clearing.
- `src/serial_port.cpp`: Win32 COM-port wrapper used to open/read/write the Arduino serial stream.
- `src/joystick_serial.cpp`: parsing for joystick direction tokens inside raw serial reads.
- `src/scoreboard.cpp`: `scoreboard.txt` file I/O and Top 5 display.

### Hardware Implementation (Arduino)
- `arduino_controller/joystick_controller.ino`: reads analog joystick values, converts them into direction tokens, and prints them over serial at 9600 baud.

## Media & Diagrams

<div align="center">
  <img src="docs/scoreboard_and_opening_screen.png" width="500" alt="Scoreboard and Opening Screen">
  <p><em>Scoreboard displaying the top 5 players and the opening screen.</em></p>
</div>

<div align="center">
  <img src="docs/gameplay.png" width="500" alt="Gameplay Screenshot">
  <p><em>Terminal UI showing the maze, player, enemy, and current score.</em></p>
</div>

<div align="center">
  <img src="docs/arduino_joystick_circuit.png" width="500" alt="Arduino Circuit Diagram">
  <p><em>Hardware schematic of the Arduino Uno and joystick serial controller.</em></p>
</div>

https://github.com/user-attachments/assets/44720e8a-46a2-410f-a089-b105519870e9
<div align="center">
    <p><em>Software Demo: Terminal UI and Game Mechanics in Action</em></p>
</div>

https://github.com/user-attachments/assets/f634189e-c46a-4029-8d7f-94e827f40a4e
<div align="center">
  <p><em>Hardware Demo: Controlling the game with the Arduino Joystick</em></p>
</div>

## How to Run
1. Connect the Arduino Uno + joystick and flash the firmware in `arduino_controller/`.
2. Note the COM port assigned to the Arduino (example: `COM8`) and update the `port` string in `src/main.cpp`.
3. Compile the C++ source code from the repo root.

PowerShell example:

```powershell
g++ -std=c++17 -O2 -Isrc `
  src/main.cpp src/console.cpp src/game_map.cpp src/joystick_serial.cpp `
  src/pathfinding.cpp src/scoreboard.cpp src/serial_port.cpp `
  -o terminal_pacman.exe
```

4. Run the executable:

```powershell
.\terminal_pacman.exe
```

Note: the current implementation uses Windows APIs for console rendering and serial COM ports. If you want to run this on a Raspberry Pi, you’d typically replace `src/serial_port.*` with a Linux `termios` implementation and adjust the port path (e.g., `/dev/ttyACM0`).

## Repository Structure
```
.
├── arduino_controller/
│   └── joystick_controller.ino
├── docs/
│   └── .gitkeep
├── src/
│   ├── console.cpp
│   ├── console.h
│   ├── game_map.cpp
│   ├── game_map.h
│   ├── joystick_serial.cpp
│   ├── joystick_serial.h
│   ├── main.cpp
│   ├── pathfinding.cpp
│   ├── pathfinding.h
│   ├── scoreboard.cpp
│   ├── scoreboard.h
│   ├── serial_port.cpp
│   └── serial_port.h
├── .gitignore
└── scoreboard.txt
```

