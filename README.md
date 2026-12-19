
# OLED Flappy Bird

A simple Flappy Bird-inspired game built using Arduino and a 128×64 OLED display.

The game recreates the basic mechanics of Flappy Bird on a small monochrome screen. Control the bird using a physical push button, avoid incoming obstacles, and try to achieve the highest score possible.

## ✨ Features

- **OLED Graphics:** Runs on a 128×64 SSD1306 monochrome OLED display.
- **Bird Physics:** Implements basic gravity and upward flap movement.
- **Obstacle Generation:** Pipes move across the screen and respawn when they leave the display.
- **Collision Detection:** Detects collisions between the bird and pipes.
- **Score System:** Tracks the player's score.
- **Progressive Difficulty:** Increases pipe speed as the score grows.
- **Restart Mechanism:** Resets the game when the bird collides with an obstacle or reaches the ground.
- **Serial Input:** Supports an additional flap input through the serial monitor.

## 🛠️ Hardware & Technologies

### Hardware

- Arduino-compatible microcontroller
- 128×64 SSD1306 OLED display
- Push button
- Jumper wires
- Breadboard (optional)

### Libraries

- `Wire.h` – I2C communication.
- `Adafruit_GFX.h` – Graphics drawing functions.
- `Adafruit_SSD1306.h` – SSD1306 OLED display control.

## 🎮 Controls

| Input | Action |
|---|---|
| Push Button (Pin 13) | Flap the bird |
| Serial Monitor (`e`) | Additional flap input |

## ⚙️ Hardware Connections

### OLED Display (I2C)

| OLED Pin | Arduino |
|---|---|
| VCC | 3.3V / 5V (depending on module) |
| GND | GND |
| SDA | SDA |
| SCL | SCL |

### Push Button

| Button Connection | Arduino |
|---|---|
| One terminal | Digital Pin 13 |
| Other terminal | GND or appropriate logic level |

**Note:** The current code uses `INPUT`, so the button circuit needs an appropriate pull-up or pull-down resistor. Alternatively, configure `INPUT_PULLUP` and adjust the button logic.

## 🧠 How It Works

### 1. Bird Physics

The bird is represented using a structure containing its position and dimensions.

Gravity continuously pulls the bird downward.

When the button is pressed, the bird moves upward using the flap power value.

### 2. Pipe Movement

Pipes are represented using their position, width, and height.

Each update moves the pipe towards the left side of the screen.

When a pipe leaves the display, it is repositioned on the right side.

### 3. Collision Detection

The game uses rectangular collision detection.

It checks whether the bird's bounding rectangle overlaps with the pipe's bounding rectangle.

If a collision occurs, the game restarts.

### 4. Scoring System

The score increases when the bird reaches the pipe's scoring position.

The pipe speed also increases as the score reaches multiples of five, making the game progressively harder.

### 5. Display Rendering

The Adafruit SSD1306 library is used to draw:

- The bird.
- Moving pipes.
- Ground line.
- Scoreboard.

The display is refreshed continuously to create the animation.

## 📁 Project Structure

```text
OLED-FLAPPY-BIRD/
│
├── flappy_bird.ino
└── README.md
```

## 🚀 Getting Started

### 1. Install Arduino IDE

Download and install the Arduino IDE.

### 2. Install Required Libraries

From Arduino IDE Library Manager, install:

- Adafruit SSD1306
- Adafruit GFX Library

The Wire library is generally included with the Arduino platform.

### 3. Connect the Hardware

Connect the OLED display through I2C and the push button to digital pin 13.

### 4. Upload the Code

- Open the `.ino` file.
- Select your Arduino board.
- Select the correct COM port.
- Upload the program.

### 5. Play

Once uploaded, the game starts on the OLED display.

Press the button to flap and avoid the pipes!

## 🔧 Game Configuration

| Parameter | Value |
|---|---:|
| Display Resolution | 128 × 64 |
| Bird Size | 7 × 7 pixels |
| Pipe Width | 20 pixels |
| Gravity | 2 |
| Flap Power | 4 |
| Initial Pipe Speed | 1 |
| Button Pin | 13 |
| OLED I2C Address | 0x3C |

## 🔮 Possible Future Improvements

- Randomized pipe gaps.
- Proper start and game-over screens.
- High-score storage using EEPROM.
- Improved bird animation.
- Sound effects using a buzzer.
- Difficulty selection.
- Better button debouncing.
- Non-blocking game loop using `millis()`.
- Multiple obstacle patterns.

## 📌 Project Goal

This project explores embedded game development using Arduino and OLED displays.

It combines basic physics simulation, collision detection, graphical rendering, hardware input, and game-state management in a resource-constrained environment.

---

**Built with Arduino and Adafruit SSD1306.**
