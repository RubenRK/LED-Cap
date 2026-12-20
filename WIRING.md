# Wiring, as built (20 December 2026)

Board: ESP32-C3 SuperMini. Code: `src/main.cpp`, a pioarduino project (written for arduino-esp32 core 3.x).

| Function | Pin | Wiring |
|---|---|---|
| Button (momentary) | GPIO3 | to GND, internal pull-up. Also the wake pin. |
| Strip switch | GPIO10 | to the PWM pad of the dual D4184 MOSFET module |
| Battery sense | GPIO4 | cell+ → 100k → pin → 100k → switched GND, 100 nF pin → GND |
| Timer LED, 10 min | GPIO5 | 3V3 → LED → 10k → pin (lit when the pin is LOW) |
| Timer LED, 20 min | GPIO6 | same |
| Timer LED, 30 min | GPIO7 | same |
| Charge LED, 25 % | GPIO0 | same |
| Charge LED, 50 % | GPIO1 | same |
| Charge LED, 75 % | GPIO21 | same |
| Charge LED, 100 % | GPIO20 | same |

Power: 1S LiPo with its own protection board → 5 V boost and charge module → latching push-button
toggle in the negative line → MOSFET module and ESP32. The battery divider's lower leg sits on the
switched side, so it draws nothing when the cap is off.

## How it behaves

- Power on: 30 minutes straight away.
- Click: 30 → 20 → 10 → off. Each click restarts the timer.
- After a session it sleeps. A click wakes it for another 30 minutes.
- Below 3.3 V on the cell it fades out, blinks the 25 % LED five times and sleeps.

## Status

Syntax-checked only. Not compiled for the C3 and not run on hardware yet.

Open points to check on the bench:

- The pink charge LEDs may be very dim on 3.3 V through 10k.
- Wake from deep sleep relies on the internal pull-up. If it wakes by itself, add 10k from GPIO3 to 3V3.
- Do not have the charger and a USB cable on the C3 plugged in together with the switch off: the two grounds bridge the switch.
