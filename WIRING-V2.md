# Wiring, version 2 (plan, not built yet)

Board: ESP32-C3 SuperMini. Firmware: `esphome/led-cap-v2.yaml`.

| Function | Pin | Wiring | Against v1 |
|---|---|---|---|
| Brim LEDs, data | **GPIO5** | pin → 330 Ω → Din of the 4-LED piece | new, where the first red LED sat |
| Button (momentary) | GPIO3 | to GND, internal pull-up. Also the wake pin. | same |
| Strip switch | GPIO10 | to the PWM pad of the dual D4184 module | same |
| Battery sense | GPIO4 | cell+ → 100k → pin → 100k → switched GND, 100 nF pin → GND | same |
| Free now | 0, 1, 6, 7, 20, 21 | | were indicator LEDs |

Brim LEDs, power: +5V pad → the C3's **3V3** pin, GND → switched GND. They stay powered while the
main strip is off. Din is the end the arrows on the strip point away from.

C3 supply, as v1 ended up: cell+ → 1N5819 → C3 5V pin, and boost 5 V → 1N5819 → the same pin.
The second diode is the one that cured the flicker.

LED order, counted from the data wire: 1, 2, 3 = time, 4 = battery. Wire coming in from the other
side? Set `led_flip: 'true'` instead of turning the strip around.

## Bench test, before the box is final

Four LEDs on 3V3, GND and GPIO5 are enough, powered by USB, cell disconnected.

1. Power up: three red LEDs. LED 4 may be dark or show nonsense without a cell.
2. Hold the button 2 seconds: LED 1 and 2 turn yellow. Green instead of red in step 1 means
   `led_order: RGB`.
3. Nothing lit, or random colours: try `led_chipset: SK6812`.
4. LED 4 blinks red five times and everything goes dark: the open battery pin read as a flat cell.
   Connect the divider and a cell, with USB unplugged.
5. Hold 5 seconds for the radio, set "Stage time" to 1 minute in Home Assistant, click down to
   one red LED, and wait a minute for the countdown and the "done" show.

## Status, 1 January 2027

- Compiles for the C3 with ESPHome 2026.12.3 (843 kB, 46 % of the app space).
- The timer, button, battery and light logic was run on a computer with a pretend LED strip and a
  pretend battery: click cycle, fade, countdown, done show, radio hold, low battery, 30 minute limit.
- **Never run on hardware.** Open: LED type and colour order (guessed from a photo), 3.3 V on the
  LEDs, the brightness under a real brim, LEDs staying dark while the C3 sleeps, wake by click.
