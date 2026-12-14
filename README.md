# FSPA Robot Dog Lessons (`FSPA-Robot-Dog-Lessons`)

Standalone lesson plan repository for **FSPA Dev Studio**, built to test multi-pack loading via GitHub Lesson URL and teach kids robotics kinematics, sound synthesis, and wireless hardware APIs with an ESP32 Quadruped Robot Dog.

## Loading in FSPA Dev Studio

1. Push the contents of this folder to a GitHub repository (for example `https://github.com/futurespacepioneers/FSPA-Robot-Dog-Lessons`).
2. Open **FSPA Dev Studio** -> **Step 2: Load Lesson Plans from GitHub** (or **Updates & Lesson Packs** in the top bar).
3. Paste the GitHub repository URL and click **Check & Load GitHub Lessons**.
4. Pick **Robot Dog • Maker-ESP32 (C++)** or **Robot Dog • Maker-ESP32 (MicroPython)** in Step 3.

## Hardware Pinout (Maker-ESP32)

| Actuator / Sensor | GPIO Pin | Notes |
| --- | --- | --- |
| Front-Left Leg Servo (`LEG_FL_PIN`) | `26` | 50 Hz PWM, `500-2400 us` |
| Front-Right Leg Servo (`LEG_FR_PIN`) | `33` | 50 Hz PWM, `500-2400 us` |
| Back-Left Leg Servo (`LEG_BL_PIN`) | `25` | 50 Hz PWM, `500-2400 us` |
| Back-Right Leg Servo (`LEG_BR_PIN`) | `32` | 50 Hz PWM, `500-2400 us` |
| Mouth / Jaw Servo (`JAW_PIN`) | `27` | Closed `25°`, Open `130°` |
| Piezo Buzzer / Speaker (`BUZZER_PIN`) | `13` | Bark frequency sweep (`580 Hz -> 260 Hz`) |
| NeoPixel Eyes (`LED_PIN`) | `16` | 4-LED expressive status eyes |

## Curriculum Overview

1. **Mission Setup & Servo Power Safety** — Board core, drivers, USB connection, and `ESP32Servo` + `Adafruit_NeoPixel` libraries.
2. **Stand & Sit Leg Kinematics** — Center all 4 leg servos (`90°`) and animate sitting (`setLegs(65, 115, 145, 35)`).
3. **Walking Gait (Diagonal Trot)** — Synchronize diagonal leg pairs (`FL+BR` then `FR+BL`) to walk forward and sit down.
4. **Mouth Servo & Barking Sounds** — Attach the 5th jaw servo (`GPIO 27`) and sweep `tone()` on `GPIO 13` while flashing cyan NeoPixel eyes.
5. **Wireless Robot Dog API** — Host `/api/dog/action`, `/api/status`, `/api/estop`, and `/ws` WebSocket over Wi-Fi + `mysatellite.local`.
6. **Live Robot Dog Control Deck** — Launch the bundled Robot Dog Web Panel inside FSPA Dev Studio to command Stand, Sit, Walk, Bark, and E-Stop live.

## Licensing

- Lesson plans & documentation: **CC BY-NC-SA 4.0**
- Code templates & snippets: **MIT**
