# RetroSnake 🐍

A classic Snake game built for ESP32-C3 SuperMini with an SH1106 OLED display and analog joystick.

![Arduino](https://img.shields.io/badge/Arduino-00979D?style=flat&logo=arduino&logoColor=white)
![ESP32](https://img.shields.io/badge/ESP32-C3-blue)

## Hardware Requirements

| Component | Specification |
|-----------|---------------|
| Microcontroller | ESP32-C3 SuperMini |
| Display | SH1106 OLED 128x64 (I2C) |
| Input | Analog Joystick with button |

## Pin Configuration

| Function | Pin |
|----------|-----|
| I2C SDA | GPIO 8 |
| I2C SCL | GPIO 9 |
| Joystick Y-Axis | GPIO 0 |
| Joystick X-Axis | GPIO 1 |
| Joystick Button | GPIO 3 |

## Dependencies

Install these libraries via Arduino Library Manager:

- [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library)
- [Adafruit SH110X](https://github.com/adafruit/Adafruit_SH110x)
- Wire (built-in)

## Features

- 🎮 Smooth joystick controls
- 📈 Progressive difficulty (speed increases as you eat)
- 🏆 Score tracking
- 🔄 Press joystick button to restart
- 📺 4x4 pixel block size for retro aesthetic

## How to Play

1. **Upload** the sketch to your ESP32-C3
2. **Move** the snake using the joystick
3. **Eat** the food (hollow squares) to grow and score points
4. **Avoid** hitting walls or yourself
5. **Press** the joystick button to restart after game over

## Joystick Calibration

The code is calibrated for a joystick where:
- **Up** = Low analog value (~5)
- **Down** = High analog value (~4095)
- **Right** = Low analog value (~5)
- **Left** = High analog value (~4095)

If your joystick behaves differently, adjust the thresholds in the `readJoystick()` function.

## Circuit Diagram

```
ESP32-C3 SuperMini
       │
       ├── GPIO 8 (SDA) ──── OLED SDA
       ├── GPIO 9 (SCL) ──── OLED SCL
       ├── GPIO 0 ────────── Joystick VRy
       ├── GPIO 1 ────────── Joystick VRx
       ├── GPIO 3 ────────── Joystick SW
       ├── 3.3V ──────────── OLED VCC, Joystick +5V
       └── GND ───────────── OLED GND, Joystick GND
```

## License

MIT License - Feel free to modify and share!

## Contributing

Pull requests are welcome. For major changes, please open an issue first.