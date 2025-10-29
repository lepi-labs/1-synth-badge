#include <EEPROM.h>

// pin definitions
const int EYE_L = 0;
const int EYE_R = 1;
const int HORN_L = 6;
const int HORN_M = 7;
const int HORN_R = 10;
const int MODE_SW = 3;

const byte MODE_ADDR = 0;
const byte UPDATE_WAIT_MS = 3000;
int currentMode = 0;

void writeEyes(int val) {
  analogWrite(EYE_L, val);
  analogWrite(EYE_R, val);
}

void writeHorn(int l, int m, int r) {
  analogWrite(HORN_L, l);
  analogWrite(HORN_M, m);
  analogWrite(HORN_R, r);
}

void earChase() {
  static int frame = 0;
  const int lowB = 10;
  const int highB = 255;
  if (frame > 100 && frame <= 110) {
    writeHorn(lowB, lowB, highB);
  } else if (frame > 110 && frame <= 120) {
    writeHorn(lowB, highB, lowB);
  } else if (frame > 120 && frame <= 130) {
    writeHorn(highB, lowB, lowB);
  } else {
    writeHorn(lowB, lowB, lowB);
  }
  if (++frame > 250) {
    frame = 0;
  }
}

void blink() {
  static int frame = 0;
  if ((frame > 500 && frame < 510) || (frame > 520 && frame < 530)) {
    writeEyes(0);
  } else {
    writeEyes(255);
  }
  if (++frame > 540) {
    frame = 0;
  }
}

void modeEarChase() {
  earChase();
  blink();
  delay(10);
}

void (*MODES[])() = {
  modeEarChase
};
constexpr int NUM_MODES = sizeof(MODES) / sizeof(void (*)());

void setup() {
  pinMode(EYE_L, OUTPUT);
  pinMode(EYE_R, OUTPUT);
  pinMode(HORN_L, OUTPUT);
  pinMode(HORN_M, OUTPUT);
  pinMode(HORN_R, OUTPUT);
  pinMode(MODE_SW, INPUT_PULLUP);

  EEPROM.get(MODE_ADDR, currentMode);
  if (currentMode > NUM_MODES)
    currentMode = 0;
}

void loop() {
  MODES[currentMode]();

  static bool wasPressed = false;
  bool currentlyPressed = digitalRead(MODE_SW) == LOW;
  static bool updatePending = false;
  static unsigned long lastUpdate = 0;
  if (!wasPressed && currentlyPressed) {
    wasPressed = true;
  } else if (wasPressed && !currentlyPressed) {
    wasPressed = false;
    currentMode += 1;
    currentMode %= NUM_MODES;
    updatePending = true;
    lastUpdate = millis();
  } else if (updatePending && millis() - lastUpdate > UPDATE_WAIT_MS) {
    updatePending = false;
    EEPROM.put(MODE_ADDR, currentMode);
  }
}
