#include <MD_MAX72xx.h>
#include <SPI.h>

// Rixen - Interactive LED Matrix Face Project
// MAX7219
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 1
#define DATA_PIN 23
#define CLK_PIN  18
#define CS_PIN   5

MD_MAX72XX mx = MD_MAX72XX(HARDWARE_TYPE, DATA_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);

// Sensors
#define TRIG_PIN 4
#define ECHO_PIN 2
#define TOUCH_PIN 15

// ================== Faces ==================

const byte faceNeutral[8] = {
  B00000000,
  B00100100,
  B01111110,
  B01111110,
  B01111110,
  B00100100,
  B00000000,
  B00000000
};

const byte faceHappy[8] = {
  B00100100,
  B01011010,
  B01011010,
  B00100100,
  B00000000,
  B00000000,
  B00000000,
  B00000000
};

const byte faceSleepy[8] = {
  B00000000,
  B00111100,
  B00111100,
  B00000000,
  B00000000,
  B00000000,
  B00000000,
  B00000000
};

const byte faceAngry[8] = {
  B01000010,
  B00111100,
  B00111100,
  B00011000,
  B00000000,
  B00000000,
  B00000000,
  B00000000
};

const byte faceBlink[8] = {
  B00000000,
  B00000000,
  B01111110,
  B01111110,
  B00000000,
  B00000000,
  B00000000,
  B00000000
};

const byte faceExcited[8] = {
  B01000010,
  B10111101,
  B10111101,
  B01000010,
  B00000000,
  B00000000,
  B00000000,
  B00000000
};

const byte faceSurprised[8] = {
  B00111100,
  B01000010,
  B10000001,
  B10000001,
  B10000001,
  B01000010,
  B00111100,
  B00000000
};

const byte faceSad[8] = {
  B00100100,
  B01011010,
  B01011010,
  B00100100,
  B00000000,
  B00000000,
  B00000000,
  B00000000
};

const byte faceDead[8] = {
  B01000010,
  B00100100,
  B00011000,
  B00000000,
  B00000000,
  B00000000,
  B00000000,
  B00000000
};

// Smile animation step (optional)
const byte smileStep1[8] = {
  B00000000,
  B01000010,
  B10100101,
  B10000001,
  B00000000,
  B00000000,
  B00000000,
  B00000000
};

// ================== State Machine ==================

enum RixenState {
  STATE_NEUTRAL,
  STATE_HAPPY,
  STATE_ANGRY,
  STATE_IDLE,
  STATE_TOUCHED
};

RixenState currentState = STATE_NEUTRAL;
RixenState lastState = STATE_NEUTRAL;

unsigned long lastProximityTime = 0;
unsigned long lastTouchTime = 0;
unsigned long lastBlinkTime = 0;

const int proximityTimeout = 5000;
const int idleTimeout = 20000;
const int touchDuration = 3000;
const int blinkInterval = 3000;

// ================== Setup ==================

void setup() {
  mx.begin();
  mx.control(MD_MAX72XX::INTENSITY, 5);
  mx.clear();

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(TOUCH_PIN, INPUT_PULLUP);
}

// ================== Utilities ==================

void displayFace(const byte face[8]) {
  for (int row = 0; row < 8; row++) {
    mx.setRow(0, row, face[row]);
  }
}

void animateBlink() {
  displayFace(faceBlink);
  delay(150);
  displayFace(faceHappy);
}

void animateSmileGrow() {
  displayFace(smileStep1);
  delay(150);
  displayFace(faceHappy);
}

long readDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  return duration * 0.034 / 2;
}

// ================== Logic ==================

void updateState() {
  unsigned long now = millis();

  if (digitalRead(TOUCH_PIN) == LOW) {
    currentState = STATE_TOUCHED;
    lastTouchTime = now;
    return;
  }

  if (currentState == STATE_TOUCHED && now - lastTouchTime < touchDuration) {
    return;
  }

  long distance = readDistanceCM();

  if (distance > 0 && distance < 30) {
    if (now - lastProximityTime > proximityTimeout) {
      currentState = STATE_ANGRY;
    } else {
      currentState = STATE_HAPPY;
    }
  } else {
    if (now - lastProximityTime > idleTimeout) {
      currentState = STATE_IDLE;
    } else {
      currentState = STATE_NEUTRAL;
    }
    lastProximityTime = now;
  }
}

void applyState() {
  unsigned long now = millis();

  if (currentState != lastState) {
    lastBlinkTime = now;
    if (currentState == STATE_HAPPY && lastState != STATE_HAPPY) {
      animateSmileGrow();
    }
    lastState = currentState;
  }

  switch (currentState) {
    case STATE_HAPPY:
      if (now - lastBlinkTime > blinkInterval) {
        animateBlink();
        lastBlinkTime = now;
      } else {
        displayFace(faceHappy);
      }
      break;

    case STATE_ANGRY:
      displayFace(faceAngry);
      break;

    case STATE_IDLE:
      displayFace(faceSleepy);
      break;

    case STATE_TOUCHED:
      displayFace(faceExcited);
      break;

    default:
      displayFace(faceNeutral);
      break;
  }
}

// ================== Loop ==================

void loop() {
  updateState();
  applyState();
  delay(200);
}
