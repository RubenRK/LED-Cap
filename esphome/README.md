# The cap as a Home Assistant device

`led-cap.yaml` is the whole firmware. Same wiring as `../WIRING.md`.

1. In the ESPHome add-on: New device, paste `led-cap.yaml`, and put the four lines from
   `secrets.yaml.example` in the add-on's Secrets (the Wi-Fi ones are usually there already).
2. First flash by USB cable. After that it updates over Wi-Fi, when the radio is on.
3. The radio is off at power-up. Hold the button 10 s to switch it on: the pink LEDs blink three times.
   Then Home Assistant finds the cap, and "Radio on at power-up" decides how it starts from then on.

What Home Assistant shows: long, mid and short time, brightness, low-battery cutoff,
battery voltage, time left, Wi-Fi signal, and a switch-off button.
