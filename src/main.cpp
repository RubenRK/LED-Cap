// main.cpp, timer sketch v3  (ESP32-C3 SuperMini, pioarduino, arduino-esp32 core 3.x)
// v3, SUN 2026-12-20: matches the module as Ruben built it. All seven LEDs hang on 3V3 and are
// switched on the low side (pin LOW = lit). No external pull-up on the button.
// Power toggle on = 30 min straight away. Button click: 30 -> 20 -> 10 -> off (and wakes it again).
// 3 red LEDs show the time left to choose from, 4 pink LEDs show the charge.
// STATUS: syntax-checked only. NOT COMPILED for the C3, NOT RUN ON HARDWARE.
#include <Arduino.h>
#include "esp_sleep.h"

// ---- pins ----
const int PIN_BUTTON  = 3;                // button to GND, internal pull-up. Wake pin (GPIO0..5 only).
const int PIN_GATE    = 10;               // strip MOSFET gate via 100R, 100k gate -> GND
const int PIN_VBAT    = 4;                // cell+ -> 100k -> pin -> 100k -> GND, 100nF pin -> GND
const int PIN_RED[3]  = {5, 6, 7};        // 10, 20, 30 min. Active LOW: 3V3 -> LED -> 10k -> pin
const int PIN_PINK[4] = {0, 1, 21, 20};   // 25, 50, 75, 100 %. Active LOW, same wiring

// ---- settings ----
const uint8_t  MODE_MINUTES[3] = {30, 20, 10};   // first click, second click, third click
const uint8_t  MAX_DUTY_PCT    = 100;            // brightness cap for the strip
const uint32_t SOFT_MS         = 1000;           // fade in / fade out
const uint32_t PWM_FREQ_HZ     = 1000;
const uint8_t  PWM_BITS        = 10;
const float    VBAT_DIVIDER    = 2.0f;           // 100k / 100k
const uint32_t VBAT_CUTOFF_MV  = 3300;           // stop below this, measured under load
const uint32_t VBAT_CHECK_MS   = 10000;
const uint32_t SOC_MV[3]       = {3500, 3700, 3900};  // 2, 3 and 4 pink LEDs from these voltages up

const uint32_t PWM_MAX  = (1u << PWM_BITS) - 1;
const uint32_t DUTY_TOP = PWM_MAX * MAX_DUTY_PCT / 100;

void setDuty(uint32_t d) { ledcWrite(PIN_GATE, d); }

void ramp(uint32_t from, uint32_t to) {
  const int steps = 50;
  for (int i = 1; i <= steps; i++) {
    setDuty(from + (int32_t)(to - from) * i / steps);
    delay(SOFT_MS / steps);
  }
}

void showMode(int leds) {                 // 3 = 30 min, 2 = 20 min, 1 = 10 min, 0 = dark
  for (int i = 0; i < 3; i++) digitalWrite(PIN_RED[i], i < leds ? LOW : HIGH);
}

void showCharge(int leds) {               // 0..4 pink LEDs
  for (int i = 0; i < 4; i++) digitalWrite(PIN_PINK[i], i < leds ? LOW : HIGH);
}

int chargeLeds(uint32_t mv) {
  int leds = 1;
  for (int i = 0; i < 3; i++) if (mv >= SOC_MV[i]) leds = i + 2;
  return leds;
}

uint32_t readBatteryMv() {
  uint32_t sum = 0;
  for (int i = 0; i < 16; i++) sum += analogReadMilliVolts(PIN_VBAT);
  return (uint32_t)((sum / 16) * VBAT_DIVIDER);
}

bool buttonDown() { return digitalRead(PIN_BUTTON) == LOW; }
void waitForRelease() { while (buttonDown()) delay(10); delay(50); }

bool clicked() {                          // true once per press, after the button is let go
  if (!buttonDown()) return false;
  delay(30);
  if (!buttonDown()) return false;
  waitForRelease();
  return true;
}

void lowBatteryBlink() {                  // last pink LED blinks five times
  showCharge(0);
  for (int i = 0; i < 5; i++) {
    digitalWrite(PIN_PINK[0], LOW);  delay(150);
    digitalWrite(PIN_PINK[0], HIGH); delay(150);
  }
}

void goToSleep() {
  setDuty(0);
  showMode(0);
  showCharge(0);
  waitForRelease();
  for (int i = 0; i < 3; i++) pinMode(PIN_RED[i], INPUT);    // let go of the LEDs, so none can glow in sleep
  for (int i = 0; i < 4; i++) pinMode(PIN_PINK[i], INPUT);
  pinMode(PIN_BUTTON, INPUT_PULLUP);      // the wake pin must not float while asleep
  esp_deep_sleep_enable_gpio_wakeup(1ULL << PIN_BUTTON, ESP_GPIO_WAKEUP_GPIO_LOW);
  esp_deep_sleep_start();
}

void setup() {
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  for (int i = 0; i < 3; i++) { digitalWrite(PIN_RED[i], HIGH);  pinMode(PIN_RED[i], OUTPUT); }   // HIGH first: no flash at boot
  for (int i = 0; i < 4; i++) { digitalWrite(PIN_PINK[i], HIGH); pinMode(PIN_PINK[i], OUTPUT); }
  showMode(0);
  showCharge(0);
  analogReadResolution(12);
  ledcAttach(PIN_GATE, PWM_FREQ_HZ, PWM_BITS);
  setDuty(0);

  // Any start runs 30 minutes: the power toggle (fresh power-up) or a click (wake from sleep).

  uint32_t mv = readBatteryMv();
  if (mv < VBAT_CUTOFF_MV) { lowBatteryBlink(); goToSleep(); }

  waitForRelease();                       // in case the button is still held from the wake-up click
  int mode = 0;
  showMode(3);
  showCharge(chargeLeds(mv));
  ramp(0, DUTY_TOP);

  uint32_t started   = millis();
  uint32_t lastCheck = started;
  int lowCount = 0;

  for (;;) {
    if (clicked()) {                      // 30 -> 20 -> 10 -> off, timer starts over
      mode++;
      if (mode >= 3) break;
      showMode(3 - mode);
      started = millis();
    }
    if (millis() - started >= MODE_MINUTES[mode] * 60000UL) break;

    if (millis() - lastCheck >= VBAT_CHECK_MS) {
      lastCheck = millis();
      mv = readBatteryMv();
      showCharge(chargeLeds(mv));
      lowCount = (mv < VBAT_CUTOFF_MV) ? lowCount + 1 : 0;
      if (lowCount >= 2) {                // two low readings in a row, 10 s apart
        ramp(DUTY_TOP, 0);
        lowBatteryBlink();
        goToSleep();
      }
    }
    delay(20);
  }

  ramp(DUTY_TOP, 0);
  goToSleep();
}

void loop() {}
