# LED-Cap
Wifey wished for a LED cap, it was expensive... so Fable and i made our own😆

## Flashing

This is a pioarduino project.

1. Open this folder in VS Code with the pioarduino extension.
2. Plug the ESP32-C3 SuperMini in by USB, with the charger unplugged.
3. Press Upload.

The code is in `src/main.cpp`. Pins and wiring are in `WIRING.md`.

The code was written for arduino-esp32 core 3.x. The `platform` line in `platformio.ini` follows the
latest stable release, which may be newer. If the build complains, copy the `platform` line from a
project that already builds for a C3.
