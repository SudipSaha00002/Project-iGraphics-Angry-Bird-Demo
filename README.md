# 🎯 ANGRY BIRDS using iGraphics

A lightweight, engaging 2D **Angry Birds** clone built in **C++** using the **iGraphics** library (OpenGL utility). The game features realistic projectile motion physics, an interactive menu, sound effects, a lives system, and local high-score tracking.

---

## 🎮 Gameplay & Physics
This game simulates projectile motion under gravity to hit targets. 
* **Projectile Physics:** Uses standard kinematic equations ($x = v \cdot \cos(\theta) \cdot t$ and $y = x \cdot \tan(\theta) - \frac{g \cdot x^2}{2 \cdot v^2 \cdot \cos^2(\theta)}$) to compute the flight path of the bird.
* **Target:** A pig (`pig_happy.bmp`) spawns randomly on the screen. Hit the pig to score points!
* **Lives System:** You start with **3 hearts**. Missing the target or launching out of bounds costs you a life.
* **Sound Effects:** Immersive background music and custom audio triggers for hit events.

---

## 🕹️ How to Play

### Controls
| Key / Input | Action |
| :--- | :--- |
| **`Spacebar`** | Launch the bird 🚀 |
| **`Up Arrow` / `Left Arrow`** | Increase launch angle 📐 |
| **`Down Arrow` / `Right Arrow`** | Decrease launch angle 📐 |
| **`Mouse Click`** | Click to dynamically set the launch angle towards the cursor 🖱️ |
| **`R`** | Restart the game after game over 🔄 |
| **`M`** | Return to the Main Menu 🏠 |

---

## 🚀 How to Run

### Requirements
1. **Code::Blocks IDE** (or any C++ IDE configured for iGraphics/OpenGL).
2. **OpenGL/GLUT libraries** set up in your compiler search paths.
3. Windows OS (uses `<windows.h>` and `<Mmsystem.h>` for sound functions).

### Setup Steps
1. Download this repository as a `.zip` file and extract it on your device.
2. Open the project folder in Code::Blocks.
3. Double-click the **`IGraphics.cbp`** project file to load it.
4. Build and run the project (`F9` in Code::Blocks).

---

## 📺 Demonstration

Click the image below to watch the gameplay and features walkthrough on YouTube:

[![Youtube Demo Link](http://img.youtube.com/vi/ZqUVQ5qt6Zo/0.jpg)](https://youtu.be/ZqUVQ5qt6Zo "Angry Birds iGraphics Demo Video")

---

## ✨ Features

### 🏡 1. Main Menu
An interactive start screen allowing you to transition between launching the game, viewing the scoreboard, or exiting.

### 🏹 2. Projectile Launching & Physics
Adjust the launch trajectory using your mouse or keyboard controls and watch the bird follow a mathematically precise gravity curve.

### 🐖 3. Target Collision & Respawning
Collision detection registers when you successfully hit the pig. When hit, the pig plays a sound effect (`pig_dead.wav`), scores a point, and respawns at a random position.

### 🏆 4. Scoreboard & Persistence
Tracks your current game score and updates the local high score, which is written to and read from `highScore.txt`.

### 🔊 5. Dynamic Sound Effects
Background music loops seamlessly on the main menu, pausing during gameplay, with custom sound cues on hits and game states.

---

## 🤝 Support & Acknowledgements
If this project helped you learn `iGraphics`, C++, or physics implementation in games, please feel free to drop a ⭐ star on this repository!

*Thank you for visiting!*
