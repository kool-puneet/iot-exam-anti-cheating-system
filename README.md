# IoT-Based Smart Examination Anti-Cheating System

An ESP32-based, camera-free prototype that monitors a single examination desk using an HC-SR04 ultrasonic sensor and an IR proximity module. The ESP32 exposes sensor readings over HTTP; a browser dashboard converts readings into an explainable suspicion score, displays alerts, and records activity for an invigilator to review.



https://github.com/user-attachments/assets/33841ade-226a-4fda-830f-dc11c45ef810



> **Important:** This prototype is an assistance tool, not an automated cheating detector. Sensor readings can have innocent explanations. The invigilator makes the final decision.

## Features

- ESP32 firmware with an HTTP `/data` endpoint.
- HC-SR04 distance measurement and active-LOW IR proximity detection.
- Browser dashboard with live connection status, score bands, alerts, and an activity log.
- Rule-based score updates and manual review actions.
- No camera and no machine-learning model.

## System architecture

```text
HC-SR04 + IR module
        |
        v
      ESP32  -- HTTP /data (JSON) -->  Browser dashboard
                                         |
                                         v
                               Rule-based suspicion score
                                         |
                            Alerts + activity log + review
````

The firmware returns the latest readings as JSON. The dashboard polls the endpoint every two seconds and performs the scoring in the browser.

## Hardware

| Component | Purpose |
|---|---|
| ESP32 development board | Reads sensors and hosts the HTTP endpoint |
| HC-SR04 ultrasonic sensor | Measures distance in front of the desk |
| IR proximity module | Detects nearby objects / proximity |
| Breadboard and jumper wires | Prototyping and connections |

### Pin connections

| Module | Pin | ESP32 |
|---|---|---|
| HC-SR04 | VCC | 3.3 V (as used in this prototype) |
| HC-SR04 | TRIG | GPIO 5 |
| HC-SR04 | ECHO | GPIO 18 |
| HC-SR04 | GND | GND |
| IR module | VCC | 3.3 V |
| IR module | OUT | GPIO 19 |
| IR module | GND | GND |

**Electrical note:** The HC-SR04 is commonly specified for 5 V operation. This prototype powered it from 3.3 V to avoid feeding a 5 V ECHO signal directly into an ESP32 GPIO. Range and reliability may be reduced. Verify the exact sensor board and signal levels before rebuilding; use a suitable level shifter or voltage divider if powering the module at 5 V.

## Scoring logic implemented in the dashboard

| Condition per poll | Score change |
|---|---:|
| Ultrasonic distance below 20 cm | +6 |
| IR module triggered | +7 |
| Both conditions active together | +5 additional |
| Neither condition active | -6 |

The score is clamped to 0–100. The dashboard classifies 0–39 as Normal, 40–69 as Suspicious, and 70–100 as High Risk. Three rising-edge crossings of 75 trigger the Repeat Offender indicator. These are prototype heuristics and should be calibrated in the intended room.

## Setup

### 1. Configure the ESP32 firmware

1. Open `firmware/esp32_firmware.ino` in Arduino IDE.
2. Copy `firmware/secrets.example.h` to `firmware/secrets.h`.
3. Enter your Wi-Fi SSID and password in `secrets.h`. This file is ignored by Git.
4. Select the correct ESP32 board and serial port, then upload the sketch.
5. Open Serial Monitor at **115200 baud** and note the IP address printed after Wi-Fi connects.

### 2. Configure the dashboard

1. Open `dashboard/index.html` in a text editor.
2. Find `ESP32_URL` near the start of the script.
3. Replace `http://YOUR_ESP32_IP/data` with `http://<ESP32-IP>/data`, using the address printed by the board.
4. Keep `USE_REAL_SENSOR = true` for live hardware data. Set it to `false` to use the built-in demo simulator.
5. Open the HTML file in a browser on a device connected to the same network as the ESP32.

The firmware sends an `Access-Control-Allow-Origin: *` response header for browser requests. If the dashboard cannot connect, check that both devices are on the same network, the IP is correct, and the ESP32 is powered and connected.

## API response

`GET http://<ESP32-IP>/data`

```json
{
  "pir": 0,
  "ultra": 63,
  "ir": 0
}
```

`pir` is currently a constant zero retained in the firmware response for compatibility; the current hardware and dashboard scoring use only `ultra` and `ir`.

## Repository layout

```text
.
├── dashboard/
│   └── index.html
├── firmware/
│   ├── esp32_firmware.ino
│   └── secrets.example.h
├── .gitignore
└── README.md
```

## Current scope and limitations

- The current prototype monitors one desk, not a complete examination hall.
- Ultrasonic and IR readings cannot determine intent and may produce false positives.
- Wi-Fi availability is required for dashboard updates.
- The score is rule-based and is not a probability or proof of misconduct.
- The activity log is held in the browser session; it is not persisted to a central database.

## Future improvements

- Multi-node ESP32 deployment with a central aggregator.
- Persistent event storage and export.
- Calibration tools and configurable thresholds.
- Additional sensing, such as motion or inertial sensing, after validating its usefulness.

## License

No license has been added yet. Add one only after the project contributors agree on the terms.
