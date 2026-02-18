# 🧠 Mastermind - 2-Player Console Game in C

## 📌 Overview
An advanced, interactive 2-player implementation of the Mastermind code-breaking game written in C. Unlike basic random-number generators, this version requires Player 1 to set a 5-digit secret code while Player 2 attempts to crack it. The project showcases solid understanding of game logic, array manipulation, and persistent data storage via File I/O.

## 🚀 Key Features
* **Two Difficulty Levels:**
  * *Beginner*: Ensures all 5 digits are unique (validated strictly by the engine).
  * *Expert*: Allows repeated digits, significantly increasing the difficulty.
* **Strategic 'Joker' System:** A custom-built hint system triggered after 9 failed attempts. The player must strategically trade their remaining attempts to either reveal a specific position (-3 attempts) or eliminate a digit (-5 attempts).
* **Persistent High Scores (File I/O):** Uses C file handling to automatically track, update, and save the best score in `meilleur_score.txt`, while keeping a log of all games in `historique.txt`.
* **Dynamic Array Validation:** Real-time evaluation of the guess to accurately distinguish between "well-placed" and "misplaced" digits without double-counting.

## 🛠️ Technologies & Concepts
* **Language:** Standard C
* **Core Concepts:** Control Structures, Pointers, Multi-dimensional Logic, and File Handling (`FILE *`).
* **Libraries:** `<stdio.h>`, `<stdlib.h>`

## ⚙️ Compilation & Execution
To play this game on a Linux terminal (e.g., Kali Linux or Ubuntu):

**1. Compile the source code:**
   ```bash

      gcc mastermind.c -o mastermind
  ```
**2.Run the executable:**
```bash
./mastermind
```

**Note: Ensure the executable has write permissions in its directory so it can create and update the score files**

## 🎓 About the Developer
**Developed by Youssef El Karkoubi, a Computer Science student at ESTC (Casablanca Higher School of Technology).
My focus is on Cybersecurity, Low-Level Programming (C, 8086 Assembly), and creating secure, logic-driven applications.**