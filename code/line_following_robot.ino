// =============================
// PIN DEFINITIONS
// =============================
#define F1   22
#define F2   24
#define MS1  27
#define MS2  26

#define L_FWD  6
#define L_REV  7
#define R_FWD  9
#define R_REV  8

// =============================
// TCS3200 COLOR SENSOR PINS
// =============================
#define TCS_S2  37
#define TCS_S3  38
#define TCS_OUT 36

// =============================
// VARIABLES
// =============================
int counter = 0;
int baseSpeed = 80;
int turnSpeed = 90;

bool junctionActive = false;
unsigned long lastJunctionTime = 0;
const unsigned long junctionDebounceMs = 250;
bool enableJunctionCount = true;

// ---- COLOR STATE ----
unsigned long R, G, B;
int blueDetectedAt = 0;  
// 0 = none, 8 / 13 / 18 = where blue was detected

// =============================
// MOTOR FUNCTIONS
// =============================
void motorForward() {
  analogWrite(L_FWD, baseSpeed);
  analogWrite(L_REV, 0);
  analogWrite(R_FWD, baseSpeed);
  analogWrite(R_REV, 0);
}

void motorBackward() {
  analogWrite(L_FWD, 0);
  analogWrite(L_REV, baseSpeed);
  analogWrite(R_FWD, 0);
  analogWrite(R_REV, baseSpeed);
}

void motorStop() {
  analogWrite(L_FWD, 0);
  analogWrite(L_REV, 0);
  analogWrite(R_FWD, 0);
  analogWrite(R_REV, 0);
}

void turnLeft() {
  analogWrite(L_FWD, 0);
  analogWrite(L_REV, turnSpeed);
  analogWrite(R_FWD, turnSpeed);
  analogWrite(R_REV, 0);
}

void turnRight() {
  analogWrite(L_FWD, turnSpeed);
  analogWrite(L_REV, 0);
  analogWrite(R_FWD, 0);
  analogWrite(R_REV, turnSpeed);
}

void steerLeft() {
  analogWrite(L_FWD, baseSpeed - 25);
  analogWrite(L_REV, 0);
  analogWrite(R_FWD, baseSpeed);
  analogWrite(R_REV, 0);
}

void steerRight() {
  analogWrite(L_FWD, baseSpeed);
  analogWrite(L_REV, 0);
  analogWrite(R_FWD, baseSpeed - 25);
  analogWrite(R_REV, 0);
}

void completeTurnAndCount() {
  delay(380);
  motorForward();
  counter++;
  delay(120);
  motorForward();
  delay(180);
}

// =============================
// COLOR READ (YOUR LOGIC)
// =============================
bool detectBlue() {

  digitalWrite(TCS_S2, LOW);
  digitalWrite(TCS_S3, LOW);
  R = pulseIn(TCS_OUT, LOW);

  digitalWrite(TCS_S2, LOW);
  digitalWrite(TCS_S3, HIGH);
  B = pulseIn(TCS_OUT, LOW);

  digitalWrite(TCS_S2, HIGH);
  digitalWrite(TCS_S3, HIGH);
  G = pulseIn(TCS_OUT, LOW);

  Serial.print("R=");
  Serial.print(R);
  Serial.print(" G=");
  Serial.print(G);
  Serial.print(" B=");
  Serial.print(B);

  if (R <= 900 && G <= 800 && B <= 800) {
    Serial.println(" --> WHITE");
    return false;
  } else {
    Serial.println(" --> BLUE");
    return true;
  }
}

// =============================
// SETUP
// =============================
void setup() {
  pinMode(F1, INPUT);
  pinMode(F2, INPUT);
  pinMode(MS1, INPUT);
  pinMode(MS2, INPUT);

  pinMode(L_FWD, OUTPUT);
  pinMode(L_REV, OUTPUT);
  pinMode(R_FWD, OUTPUT);
  pinMode(R_REV, OUTPUT);

  pinMode(TCS_S2, OUTPUT);
  pinMode(TCS_S3, OUTPUT);
  pinMode(TCS_OUT, INPUT);

  Serial.begin(9600);
  motorStop();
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

  if (f1 == 0 && f2 == 0) motorForward();
  else if (f1 == 0 && f2 == 1) steerRight();
  else if (f1 == 1 && f2 == 0) steerLeft();
  else motorForward();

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
      turnRight(); delay(430);
      counter++;
       motorStop(); delay(300);
      motorForward(); delay(100);
      motorStop(); delay(300);
     

      if (blueDetectedAt == 0 && detectBlue())
        blueDetectedAt = 8;

      delay(700);
      motorBackward(); delay(50);
      turnRight(); delay(20);
      completeTurnAndCount();
      break;

    case 13:
      if (blueDetectedAt == 8) {
        counter = 15;
        break;
      }

      turnLeft(); delay(410);
      counter++;
     motorStop(); delay(300);
      motorForward(); delay(100);
      motorStop(); delay(300);

      if (blueDetectedAt == 0 && detectBlue())
        blueDetectedAt = 13;

      delay(700);
      motorBackward(); delay(50);
      turnRight(); delay(30);
      completeTurnAndCount();
      break;

    case 18:
      if (blueDetectedAt == 8 || blueDetectedAt == 13) {
        counter = 20;
        break;
      }

      turnLeft(); delay(420);
      counter++;
     motorStop(); delay(300);
      motorForward(); delay(100);
      motorStop(); delay(300);

      if (blueDetectedAt == 0 && detectBlue())
        blueDetectedAt = 18;

      delay(700);
      motorBackward(); delay(50);
      turnRight(); delay(40);
      completeTurnAndCount();
      break;

    case 21:
      if (blueDetectedAt == 8 || blueDetectedAt == 13 || blueDetectedAt == 18) {
        counter = 27;
        break;
      }

      turnLeft(); delay(40);
      completeTurnAndCount();
      break;

    // ===== REST OF YOUR ORIGINAL CASES (UNCHANGED) =====

    case 2: baseSpeed = 80; break;
    case 3: turnLeft(); delay(20); completeTurnAndCount(); break;
    case 6: turnLeft(); delay(40); completeTurnAndCount(); break;
    case 11: turnLeft(); delay(20); completeTurnAndCount(); break;

    case 16:
      motorForward(); delay(40);
      turnLeft(); delay(20);
      completeTurnAndCount();
      break;

    case 23:
      turnLeft(); delay(420);
      counter++;
   motorStop(); delay(300);
      motorForward(); delay(100);
      motorStop(); delay(300);
      detectBlue();
      delay(700);
      motorBackward(); delay(50);
      turnLeft(); delay(40);
      completeTurnAndCount();
      break;

    case 26: turnLeft(); delay(40); completeTurnAndCount(); break;
    case 28: turnRight(); delay(30); completeTurnAndCount(); break;

    case 32:
      motorForward(); delay(40);
      motorStop(); delay(400);
      turnLeft();
      completeTurnAndCount();
      break;

    case 33:
      motorStop(); delay(200);
      motorBackward(); delay(300);
      turnRight(); delay(20);
      completeTurnAndCount();
      motorStop(); delay(200);
      break;

    case 35: turnRight(); delay(50); completeTurnAndCount(); break;

    case 38:
      enableJunctionCount = false;
      motorForward(); delay(20);
      turnRight(); delay(35);
      completeTurnAndCount();
      motorStop(); delay(300);
      motorForward(); delay(610);
      turnLeft(); delay(170);
      baseSpeed = 100;
      motorForward(); delay(1600);
      turnLeft(); delay(170);
      motorForward(); delay(2000);
      enableJunctionCount = true;
      break;

    case 39:
      motorForward(); delay(100);
      motorStop(); delay(500);
      turnRight(); delay(370);
      motorStop(); delay(200);
      motorBackward(); delay(1300);
      motorStop(); delay(10000);
      break;

    default:
      break;
  }
}
