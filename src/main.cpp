#include <BleKeyboard.h>
#include <Arduino.h>
#include <array>
#include <utility>

#define N 4

struct Buzzer {
  int pin;
  uint8_t key;
  bool active;
  Buzzer(int pin, uint8_t key): pin(pin), key(key), active(false) {}
};

std::array<Buzzer, N> buzzers = {
  Buzzer(25, KEY_F1),
  Buzzer(26, KEY_F2),
  Buzzer(27, KEY_F3),
  Buzzer(9,  KEY_F4)
};

BleKeyboard bleKeyboard("BuzzController");

void setup() {
  Serial.begin(MONITOR_SPEED);

  for (auto const& buzzer : buzzers) {
    pinMode(buzzer.pin, INPUT_PULLUP);
  }
  
  bleKeyboard.begin();
  Serial.println("BLE Keyboard started. Waiting for connection...");
}

void loop() {
  if (bleKeyboard.isConnected()) {
    for (auto& buzzer : buzzers) {
      if (digitalRead(buzzer.pin) == LOW && !buzzer.active) {
        buzzer.active = true;
        bleKeyboard.press(buzzer.key);
      } else if (digitalRead(buzzer.pin) == HIGH && buzzer.active) {
        buzzer.active = false;
        bleKeyboard.release(buzzer.key);
      }
    }
  }
}