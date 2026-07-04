# 🎮 ESP32 RGB Battle Game

An interactive **ESP32-powered reaction time game** where two players compete by responding to randomly illuminated RGB LED targets. The project combines embedded systems, hardware design, real-time programming, and a Wi-Fi web interface to create a fast-paced competitive experience.

---

## ✨ Features

* 🎯 Two-player reaction battle
* 🌈 Individually addressable WS2812B RGB LEDs
* ⚡ Real-time reaction time measurement
* 🔊 Audio feedback using buzzer
* 📺 16×2 LCD score display (Parallel Interface)
* 📡 Built-in Wi-Fi Access Point with browser-based control panel
* 🎮 Multiple game modes

  * Classic Mode
  * Hardcore Mode
  * Whac-A-Mole Mode
  * Demo Mode
* 📊 Live statistics and accuracy tracking
* 🏆 Automatic winner detection

---

## 🛠 Hardware Used

| Component                      | Quantity    |
| ------------------------------ | ----------- |
| ESP32-WROOM Development Board  | 1           |
| WS2812B RGB LED Strip          | 192 LEDs    |
| Push Buttons                   | 12          |
| 16×2 LCD Display               | 1           |
| Active Buzzer                  | 1           |
| Custom 5V Power Supply         | 1           |
| LM7805 Voltage Regulator       | 1           |
| 230V–12V Step-down Transformer | 1           |
| Capacitors & Diodes            | As Required |

---

## 💻 Software & Libraries

* Arduino IDE
* FastLED
* WiFi Library
* WebServer Library
* LiquidCrystal Library

---

## 🎮 Game Modes

### Classic Mode

* Two-player competitive gameplay
* Fastest total reaction time wins
* No penalties for wrong button presses

### Hardcore Mode

* Same gameplay as Classic Mode
* Configurable time penalty for incorrect button presses

### Whac-A-Mole Mode

* Single-player mode
* Random targets appear continuously
* Tracks accuracy and average reaction time

### Demo Mode

* Fully automated gameplay demonstration
* Useful for exhibitions and testing

---

## 🌐 Wi-Fi Web Interface

The ESP32 creates its own Wi-Fi Access Point.

Features include:

* Start a new game
* Select game mode
* Configure number of rounds
* Set Hardcore penalty time
* Monitor live game statistics
* Restart or stop the game remotely

---

## ⚙️ How It Works

1. ESP32 initializes all GPIO pins.
2. A random LED target is illuminated.
3. Player presses the corresponding button.
4. Reaction time is recorded.
5. LEDs and buzzer provide immediate feedback.
6. Turns alternate until all rounds are completed.
7. Final scores, accuracy, and winner are displayed.

---

## 📁 Project Structure

```
ESP32_RGB_BATTLE_GAME/
│
├── src/
│   └── ESP32_RGB_BATTLE_GAME.ino
│
├── images/
│   ├── architecture.png
│   ├── circuit.png
│   ├── prototype.jpg
│   └── gameplay.jpg
│
├── docs/
│   └── Project_Report.pdf
│
├── LICENSE
└── README.md
```

---

## 🚀 Getting Started

### 1. Clone the repository

```bash
git clone https://github.com/yourusername/ESP32_RGB_BATTLE_GAME.git
```

### 2. Install Required Libraries

Install the following through the Arduino Library Manager:

* FastLED
* LiquidCrystal

The following libraries are included with the ESP32 Arduino core:

* WiFi
* WebServer

### 3. Upload the Code

* Select your ESP32 board.
* Choose the correct COM port.
* Upload the sketch.

### 4. Connect to the Game

After booting:

1. Connect to the Wi-Fi network:

```
Reaction_Game
```

Password:

```
password123
```

2. Open the IP address displayed in the Serial Monitor (typically `192.168.4.1`) in your web browser.

3. Configure the game and start playing.

---

## 📸 Project Gallery

Add screenshots or photos here.

```
images/
├── prototype.jpg
├── gameplay.jpg
├── architecture.png
├── circuit.png
```

Example:

* Final Hardware Prototype
* Circuit Assembly
* Web Interface
* System Architecture
* RGB Gameplay

---

## 📈 Future Improvements

* Mobile application support
* Online multiplayer mode
* Leaderboard with EEPROM storage
* OLED/TFT display support
* Bluetooth gameplay
* Difficulty levels
* Sound effects and animations
* Rechargeable battery operation

---

## 🤝 Contributing

Contributions are welcome!

1. Fork the repository
2. Create a feature branch

```bash
git checkout -b feature-name
```

3. Commit your changes

```bash
git commit -m "Added new feature"
```

4. Push your branch

```bash
git push origin feature-name
```

5. Open a Pull Request

---

## 📜 License

This project is released under the MIT License.

---

## 👨‍💻 Author

**Aadi Jain**

If you found this project useful, consider giving the repository a ⭐ on GitHub!
