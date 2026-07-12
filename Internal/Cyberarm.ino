#include <ESP32Servo.h>

// =========================
// PINS
// =========================
const int servoPin = 13;          // Hauptservos
const int triggerServoPin = 14;   // Trigger Servo

const int flexPin = 35;
const int flexPowerPin = 32;

const int buttonServoPin = 25;    // Hauptservos 0° <-> 40°
const int buttonTriggerPin = 26;  // Trigger 30° <-> 80°


int flexStep = 0; // 0=40/30, 1=40/80, 2=0/80, 3=0/30
unsigned long lastFlexAction = 0;
bool flexReady = true;


// =========================
// SERVOS
// =========================
Servo servo1;
Servo servo2;
Servo triggerServo;

// =========================
// STATES
// =========================
bool servoState = false;
bool triggerState = false;

bool lastServoButton = HIGH;
bool lastTriggerButton = HIGH;

int servoAngle = 0;

const unsigned long flexCooldown = 1000;

// =========================
// SETUP
// =========================
void setup() {

  Serial.begin(115200);

  analogReadResolution(12);

  // Flex Sensor Versorgung
  pinMode(flexPowerPin, OUTPUT);
  digitalWrite(flexPowerPin, HIGH);

  // Buttons
  pinMode(buttonServoPin, INPUT_PULLUP);
  pinMode(buttonTriggerPin, INPUT_PULLUP);

  // Servos
  servo1.attach(servoPin);
  servo2.attach(servoPin);
  triggerServo.attach(triggerServoPin);

  servo1.write(0);
  servo2.write(0);

  triggerServo.write(30);

  Serial.println("System gestartet");
}

// =========================
// LOOP
// =========================
void loop() {

  // =====================================
  // BUTTON HAUPTSERVOS
  // 0° <-> 40°
  // =====================================
  bool servoButton = digitalRead(buttonServoPin);

  if (lastServoButton == HIGH && servoButton == LOW) {

    servoState = !servoState;

    servoAngle = servoState ? 40 : 0;

    servo1.write(servoAngle);
    servo2.write(servoAngle);

    delay(200);
  }

  lastServoButton = servoButton;

  // =====================================
  // BUTTON TRIGGER
  // 30° <-> 80°
  // =====================================
  bool triggerButton = digitalRead(buttonTriggerPin);

  if (lastTriggerButton == HIGH && triggerButton == LOW) {

    triggerState = !triggerState;

    if (triggerState) {
      triggerServo.write(95);
    } else {
      triggerServo.write(30);
    }

    delay(200);
  }

  lastTriggerButton = triggerButton;

  // =====================================
// FLEX SENSOR STATE MACHINE
// =====================================

long sum = 0;

for (int i = 0; i < 10; i++) {
  sum += analogRead(flexPin);
}

int flexValue = sum / 10;

// Flex erkannt
if (flexValue < 300 &&
    flexReady &&
    millis() - lastFlexAction > 1000) {

  flexReady = false;
  lastFlexAction = millis();

  switch (flexStep) {

    case 0: // 40 / 30 -> 40 / 80
      triggerState = true;
      triggerServo.write(95);

      servoAngle = 40;
      servoState = true;
      servo1.write(40);
      servo2.write(40);

      flexStep = 1;
      Serial.println("STEP 1 -> 40 / 80");
      break;

    case 1: // 40 / 80 -> 0 / 80
      servoAngle = 0;
      servoState = false;

      servo1.write(0);
      servo2.write(0);

      flexStep = 2;
      Serial.println("STEP 2 -> 0 / 80");
      break;

    case 2: // 0 / 80 -> 0 / 30
      triggerState = false;
      triggerServo.write(30);

      flexStep = 3;
      Serial.println("STEP 3 -> 0 / 30");
      break;

    case 3: // 0 / 30 -> 40 / 30
      servoAngle = 40;
      servoState = true;

      servo1.write(40);
      servo2.write(40);

      flexStep = 0;
      Serial.println("STEP 4 -> 40 / 30");
      break;
  }
}

// Wieder freigeben wenn Sensor losgelassen wurde
if (flexValue > 600) {
  flexReady = true;
}

  // =====================================
  // SERIAL
  // =====================================
  static unsigned long lastPrint = 0;

  if (millis() - lastPrint > 200) {

    Serial.print("Flex=");
    Serial.print(flexValue);

    Serial.print(" Haupt=");
    Serial.print(servoAngle);

    Serial.print(" Trigger=");
    Serial.println(triggerState ? 80 : 30);

    lastPrint = millis();
  }
}