#include "Config.h"
#include "MotorController.h"
#include "ColorSensor.h"

// =============================
// OBJECTS
// =============================
MotorController motors;
ColorSensor colorSensor;

// =============================
// VARIABLES
// =============================
int counter = 0;
bool junctionActive = false;
unsigned long lastJunctionTime = 0;
const unsigned long junctionDebounceMs = 250;
bool enableJunctionCount = true;

// ---- COLOR STATE ----
int blueDetectedAt = 0;  
// 0 = none, 8 / 13 / 18 = where blue was detected

void completeTurnAndCount() {
  delay(380);
  motors.forward();
  counter++;
  delay(120);
  motors.forward();
  delay(180);
}

// =============================
// SETUP
// =============================
void setup() {
  pinMode(F1, INPUT);
  pinMode(F2, INPUT);
  pinMode(MS1, INPUT);
  pinMode(MS2, INPUT);

  motors.init();
  colorSensor.init();

  Serial.begin(9600);
  motors.stop();
  delay(500);
}

// =============================
// MAIN LOOP
// =============================
void loop() {

  int f1 = digitalRead(F1);
  int f2 = digitalRead(F2);
  int m1 = digitalRead(MS1);
  int m2 = digitalRead(MS2);

  if (f1 == 0 && f2 == 0) motors.forward();
  else if (f1 == 0 && f2 == 1) motors.steerRight();
  else if (f1 == 1 && f2 == 0) motors.steerLeft();
  else motors.forward();

  if (enableJunctionCount) {
    bool anyMiddleBlack = (m1 == 1) || (m2 == 1);
    unsigned long now = millis();

    if (!junctionActive && anyMiddleBlack)
      junctionActive = true;

    if (junctionActive && !anyMiddleBlack) {
      if (now - lastJunctionTime > junctionDebounceMs) {
        counter++;
        lastJunctionTime = now;
      }
      junctionActive = false;
    }
  }

  switch (counter) {

    case 8:
      motors.turnRight(); delay(430);
      counter++;
       motors.stop(); delay(300);
      motors.forward(); delay(100);
      motors.stop(); delay(300);
     

      if (blueDetectedAt == 0 && colorSensor.isBlue())
        blueDetectedAt = 8;

      delay(700);
      motors.backward(); delay(50);
      motors.turnRight(); delay(20);
      completeTurnAndCount();
      break;

    case 13:
      if (blueDetectedAt == 8) {
        counter = 15;
        break;
      }

      motors.turnLeft(); delay(410);
      counter++;
     motors.stop(); delay(300);
      motors.forward(); delay(100);
      motors.stop(); delay(300);

      if (blueDetectedAt == 0 && colorSensor.isBlue())
        blueDetectedAt = 13;

      delay(700);
      motors.backward(); delay(50);
      motors.turnRight(); delay(30);
      completeTurnAndCount();
      break;

    case 18:
      if (blueDetectedAt == 8 || blueDetectedAt == 13) {
        counter = 20;
        break;
      }

      motors.turnLeft(); delay(420);
      counter++;
     motors.stop(); delay(300);
      motors.forward(); delay(100);
      motors.stop(); delay(300);

      if (blueDetectedAt == 0 && colorSensor.isBlue())
        blueDetectedAt = 18;

      delay(700);
      motors.backward(); delay(50);
      motors.turnRight(); delay(40);
      completeTurnAndCount();
      break;

    case 21:
      if (blueDetectedAt == 8 || blueDetectedAt == 13 || blueDetectedAt == 18) {
        counter = 27;
        break;
      }

      motors.turnLeft(); delay(40);
      completeTurnAndCount();
      break;

    // ===== REST OF YOUR ORIGINAL CASES (UNCHANGED) =====

    case 2: motors.setBaseSpeed(80); break;
    case 3: motors.turnLeft(); delay(20); completeTurnAndCount(); break;
    case 6: motors.turnLeft(); delay(40); completeTurnAndCount(); break;
    case 11: motors.turnLeft(); delay(20); completeTurnAndCount(); break;

    case 16:
      motors.forward(); delay(40);
      motors.turnLeft(); delay(20);
      completeTurnAndCount();
      break;

    case 23:
      motors.turnLeft(); delay(420);
      counter++;
   motors.stop(); delay(300);
      motors.forward(); delay(100);
      motors.stop(); delay(300);
      colorSensor.isBlue();
      delay(700);
      motors.backward(); delay(50);
      motors.turnLeft(); delay(40);
      completeTurnAndCount();
      break;

    case 26: motors.turnLeft(); delay(40); completeTurnAndCount(); break;
    case 28: motors.turnRight(); delay(30); completeTurnAndCount(); break;

    case 32:
      motors.forward(); delay(40);
      motors.stop(); delay(400);
      motors.turnLeft();
      completeTurnAndCount();
      break;

    case 33:
      motors.stop(); delay(200);
      motors.backward(); delay(300);
      motors.turnRight(); delay(20);
      completeTurnAndCount();
      motors.stop(); delay(200);
      break;

    case 35: motors.turnRight(); delay(50); completeTurnAndCount(); break;

    case 38:
      enableJunctionCount = false;
      motors.forward(); delay(20);
      motors.turnRight(); delay(35);
      completeTurnAndCount();
      motors.stop(); delay(300);
      motors.forward(); delay(610);
      motors.turnLeft(); delay(170);
      motors.setBaseSpeed(100);
      motors.forward(); delay(1600);
      motors.turnLeft(); delay(170);
      motors.forward(); delay(2000);
      enableJunctionCount = true;
      break;

    case 39:
      motors.forward(); delay(100);
      motors.stop(); delay(500);
      motors.turnRight(); delay(370);
      motors.stop(); delay(200);
      motors.backward(); delay(1300);
      motors.stop(); delay(10000);
      break;

    default:
      break;
  }
}
