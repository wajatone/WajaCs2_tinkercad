# 💣 CS2 Bomb – Arduino Project

A small Arduino-based recreation of the iconic C4 bomb from **Counter-Strike 2**, built with electronic components and programmed in C++.

The project recreates some of the bomb's most recognizable features, including a numeric keypad, an LCD display, sound effects and a countdown timer.

## 🎮 Features

- **LCD Display:** Shows the bomb's status and countdown.
- **Numeric Keypad:** Allows the user to enter the defusal code.
- **Defusal Code:** Enter `7355608` to defuse the bomb.
- **Countdown:** A timer that speeds up as it approaches zero.
- **Buzzer:** Provides audio feedback and countdown sounds.
- **LED Indicator:** Displays the bomb's current state.
- **Input Handling:** Supports deleting entered digits and restarting the input.

## 🔧 Components

The project uses the following electronic components:

| Component | Purpose |
|---|---|
| Arduino | Main controller |
| LCD Display | Visual interface |
| 4x4 Keypad | User input |
| LED | Visual feedback |
| Piezo Buzzer | Audio feedback |
| Resistors | Circuit protection |
| Breadboard | Circuit assembly |
| Jumper Wires | Connections |

## 🔌 Hardware Setup

The project uses the following pin configuration:

### LCD Display
| LCD Pin | Arduino Pin |
|---|---|
| RS | A1 |
| E | A0 |
| D4 | 5 |
| D5 | 4 |
| D6 | 3 |
| D7 | 2 |

### Keypad
| Keypad Pins | Arduino Pins |
|---|---|
| Rows | 6, 7, 8, 9 |
| Columns | 10, 11, 12, 13 |

*LED and buzzer connections depend on the final circuit configuration.*

## 💻 Software

The project is programmed in **C++** using the Arduino framework.

### Libraries
- `LiquidCrystal.h` – LCD control.
- `Keypad.h` – Matrix keypad input.

## 🚀 Getting Started

1. Clone or download this repository.
2. Open the Arduino sketch in the Arduino IDE.
3. Connect the components according to the pin configuration.
4. Select your Arduino board and its corresponding COM port.
5. Upload the sketch.
6. Enjoy your little CS2-inspired project!

## 🛠️ Future Improvements

Some ideas for future versions:

- Improve the LCD interface.
- Add more sound effects.
- Implement additional visual feedback.
- Improve the input system.
- Build a custom enclosure for the electronics.

## 👨‍💻 Author

**Wajatone (Yeray)**

A personal electronics and programming project inspired by Counter-Strike 2.

---

*Made with Arduino, C++ and a lot of jumper wires.*
