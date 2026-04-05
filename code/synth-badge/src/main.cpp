#include <Arduino.h>
#include <EEPROM.h>

// pin definitions
const int EYE_L = 0;
const int EYE_R = 1;
const int HORN_L = 6;
const int HORN_M = 7;
const int HORN_R = 10;
const int MODE_SW = 3;

const byte MODE_ADDR = 0;
const int UPDATE_WAIT_MS = 3000;
unsigned int currentMode = 0;

void writeEyes(byte val) {
  analogWrite(EYE_L, val);
  analogWrite(EYE_R, val);
}

void writeHorn(byte l, byte m, byte r) {
  analogWrite(HORN_L, l);
  analogWrite(HORN_M, m);
  analogWrite(HORN_R, r);
}

void modeHornChase() {
  static int hornFrame = 0;
  const int lowB = 10;
  const int highB = 255;
  if (hornFrame > 100 && hornFrame <= 110) {
    writeHorn(lowB, lowB, highB);
  } else if (hornFrame > 110 && hornFrame <= 120) {
    writeHorn(lowB, highB, lowB);
  } else if (hornFrame > 120 && hornFrame <= 130) {
    writeHorn(highB, lowB, lowB);
  } else {
    writeHorn(lowB, lowB, lowB);
  }
  if (++hornFrame > 250) {
    hornFrame = 0;
  }

  static int eyeFrame = 0;
  if ((eyeFrame > 500 && eyeFrame < 510) || (eyeFrame > 520 && eyeFrame < 530)) {
    writeEyes(0);
  } else {
    writeEyes(255);
  }
  if (++eyeFrame > 540) {
    eyeFrame = 0;
  }

  delay(10);
}

void modeCalm() {
  static int frame = 0;
  float fframe = (float) frame;

  int hornL = 127 + sin(fframe / 30.0) * 127;
  int hornM = 127 + sin(fframe / 30.0 + 3.14 / 4) * 127;
  int hornR = 127 + sin(fframe / 30.0 + 3.14 / 2) * 127;
  writeHorn(hornL, hornM, hornR);

  static int blinkFrame = random(50, 1000);
  if ((frame > blinkFrame && frame < blinkFrame + 10) || (frame > blinkFrame + 20 && frame < blinkFrame + 30)) {
    writeEyes(0);
  } else {
    writeEyes(255);
  }

  if ((float) ++frame > 4.0 * 3.14 * 30.0) {
    frame = 0;
    blinkFrame = random(50, 1000);
  }
  delay(10);
}

void modeStartled() {
  static int frame = 0;
  static int startFrame = random(0, 200);
  static int awakeDuration = random(100, 400);

  if (frame < startFrame) {
    writeHorn(0, 0, 0);
    writeEyes(0);
  } else if (frame >= startFrame && frame < startFrame + 5) {
    writeHorn(255, 0, 0);
  } else if (frame >= startFrame + 5 && frame < startFrame + 10) {
    writeHorn(255, 255, 0);
  } else if (frame >= startFrame + 10 && frame < startFrame + 15) {
    writeHorn(255, 255, 255);
  } else if (frame >= startFrame + 15 && frame < startFrame + awakeDuration) {
    writeEyes(255);
  } else if (frame >= startFrame + awakeDuration) {
    int offset = frame - startFrame - awakeDuration;
    writeEyes(max(0, 255 - offset * 3));
    writeHorn(max(0, 255 - max(0, (offset - 120)) * 3),
              max(0, 255 - max(0, (offset - 90)) * 3),
              max(0, 255 - max(0, (offset - 60)) * 3));
  }

  if (++frame > 1000) {
    frame = 0;
  }
  delay(10);
}

void modeBounce() {
  static int frame = 0;
  int bounceFrame = frame % 20;
  if (bounceFrame < 5) {
    writeHorn(255, 0, 0);
  } else if (bounceFrame >= 5 && bounceFrame < 10) {
    writeHorn(0, 255, 0);
  } else if (bounceFrame >= 10 && bounceFrame < 15) {
    writeHorn(0, 0, 255);
  } else if (bounceFrame >= 15) {
    writeHorn(0, 255, 0);
  }

  if ((frame > 200 && frame < 210) || (frame > 220 && frame < 230)) {
    writeEyes(0);
  } else {
    writeEyes(255);
  }

  if (++frame > 400)
    frame = 0;
  
  delay(10);
}

void modeRace() {
  static int frame = 0;
  static int fillAmount = 1;
  static bool fillingUp = true;
  const int fillMax = 100;

  if (frame % 20 == 0 && fillingUp) {
    fillAmount++;
  } else if (frame % 20 == 0) {
    fillAmount--;
  }
  if (fillAmount >= fillMax) {
    fillingUp = false;
  } else if (fillAmount == 1) {
    fillingUp = true;
  }

  static int currentHorn = 0;
  if (currentHorn < 400) {
    writeHorn(255, 0, 0);
  } else if (currentHorn >= 400 && currentHorn < 800) {
    writeHorn(0, 255, 0);
  } else if (currentHorn > 800 && currentHorn < 1200) {
    writeHorn(0, 0, 255);
  } else if (currentHorn >= 1200) {
    writeHorn(0, 0, 0);
  }
  currentHorn = (currentHorn + fillAmount / 2) % 1600;

  static int blinkFrame = random(100, 320);
  int eyeBrightness = 10 + fillAmount * 2;
  if ((frame >= blinkFrame && frame < blinkFrame + 10) || (frame >= blinkFrame + 20 && frame < blinkFrame + 30)) {
    writeEyes(0);
  } else {
    writeEyes(eyeBrightness);
  }

  if (++frame > 400) {
    frame = 0;
    blinkFrame = random(100, 320);
  }

  delay(10);
}

/*
void modeDoubleBlink() {
  static int frame = 0;

  if (frame >= 40 && frame < 50) {
    writeHorn(255, 0, 0);
  } else if (frame >= 50 && frame < 60) {
    writeHorn(0, 0, 0);
  } else if (frame >= 60 && frame < 70) {
    writeHorn(255, 0, 0);
  } else if (frame >= 70 && frame < 80) {
    writeHorn(0, 0, 0);
  } else if (frame >= 80 && frame < 90) {
    writeHorn(0, 255, 0);
  } else if (frame >= 90 && frame < 100) {
    writeHorn(0, 0, 0);
  } else if (frame >= 100 && frame < 110) {
    writeHorn(0, 255, 0);
  } else if (frame >= 110 && frame < 120) {
    writeHorn(0, 0, 0);
  } else if (frame >= 120 && frame < 130) {
    writeHorn(0, 0, 255);
  } else if (frame >= 130 && frame < 140) {
    writeHorn(0, 0, 0);
  } else if (frame >= 140 && frame < 150) {
    writeHorn(0, 0, 255);
  } else if (frame >= 150 && frame < 160) {
    writeHorn(0, 0, 0);
  }

  static int blinkFrame = random(100, 320);
  if (frame >= blinkFrame && frame < blinkFrame + 10 || frame >= blinkFrame + 20 && frame < blinkFrame + 30) {
    writeEyes(0);
  } else {
    writeEyes(255);
  }

  if (++frame > 400) {
    frame = 0;
  }
  delay(10);
}
*/

void modeOn() {
  writeHorn(255, 255, 255);
  writeEyes(255);
}

void (*MODES[])() = {
  //modeDoubleBlink,
  modeHornChase,
  modeCalm,
  modeStartled,
  modeBounce,
  modeRace,
  modeOn
};
constexpr int NUM_MODES = sizeof(MODES) / sizeof(void (*)());

void setup() {
  pinMode(EYE_L, OUTPUT);
  pinMode(EYE_R, OUTPUT);
  pinMode(HORN_L, OUTPUT);
  pinMode(HORN_M, OUTPUT);
  pinMode(HORN_R, OUTPUT);
  pinMode(MODE_SW, INPUT_PULLUP);

  randomSeed(analogRead(0));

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
