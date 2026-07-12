# IoT-Based Gas Leakage Detection and Alert System

A real-time gas leak detection system built using an ESP32 microcontroller and an MQ-5 gas sensor. The system monitors gas levels continuously, triggers local alerts (buzzer + LED) when levels exceed a safe threshold, sends an automated email alert, and serves a live web dashboard showing real-time gas readings.

---

## Features

- **Real-time gas monitoring** via MQ-5 sensor, sampled every 2 seconds
- **Local alerts** — buzzer and LED activate immediately when gas exceeds the safety threshold
- **Automated email alerts** sent via SMTP when a leak is detected
- **Live web dashboard** — view current gas levels from any browser on the same network, with automatic color-coded warnings

---

## Hardware Components

| Component | Purpose |
|---|---|
| ESP32 Dev Module | Main microcontroller with Wi-Fi & GPIO |
| MQ-5 Gas Sensor | Detects combustible gases (LPG, Methane) |
| Buzzer | Audible alert on gas detection |
| LED | Visual alert indicator |
| Resistor (1kΩ) | Protects LED from excess current |
| Jumper Wires + Breadboard | Circuit assembly |

## Wiring

| Component Pin | Connects To (ESP32) | Notes |
|---|---|---|
| MQ-5 VCC | 5V | Sensor power |
| MQ-5 GND | GND | Common ground |
| MQ-5 A0 | GPIO 35 | Analog gas reading |
| Buzzer + | GPIO 26 | Sound trigger |
| Buzzer − | GND | Common ground |
| LED + | GPIO 33 (via 1kΩ resistor) | Visual trigger |
| LED − | GND | Common ground |

---

## Project Structure

```
gas-leakage-detector/
├── esp32-firmware/
│   ├── gas_leakage_detector.ino
│   ├── secrets.example.h     # Template — copy to secrets.h and fill in your own values
│   └── secrets.h             # Your actual credentials (git-ignored, never pushed)
├── web-interface/
│   └── index.html
└── README.md
```

---

## Setup Instructions

### 1. Hardware
Wire the components according to the table above.

### 2. Credentials setup (required before uploading)
1. In `esp32-firmware/`, copy `secrets.example.h` and rename the copy to `secrets.h`
2. Open `secrets.h` and fill in:
   - Your Wi-Fi network name and password
   - Your email address
   - A Gmail App Password (not your regular Gmail password) for sending alerts — see https://support.google.com/accounts/answer/185833

`secrets.h` is listed in `.gitignore` and will never be committed to this repository.

### 3. Upload firmware
1. Open `gas_leakage_detector.ino` in the Arduino IDE
2. Install required libraries: `ESPAsyncWebServer`, `ESP_Mail_Client`
3. Select your ESP32 board and port
4. Upload

### 4. View the dashboard
Once connected, the ESP32 prints its IP address to the Serial Monitor. Visit that IP address in any browser on the same network to see the live dashboard.

---

## Security Note

This project originally had Wi-Fi and email credentials hardcoded directly in the firmware file. They have been moved into a separate `secrets.h` file that is excluded from version control via `.gitignore`, following standard practice for handling credentials in public repositories.

---

## License

This project is available for educational and portfolio purposes.
