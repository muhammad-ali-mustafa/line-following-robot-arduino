#include "MotorController.h"

MotorController::MotorController() {
    baseSpeed = DEFAULT_BASE_SPEED;
    turnSpeed = DEFAULT_TURN_SPEED;
}

void MotorController::init() {
    pinMode(L_FWD, OUTPUT);
    pinMode(L_REV, OUTPUT);
    pinMode(R_FWD, OUTPUT);
    pinMode(R_REV, OUTPUT);
    stop();
}

void MotorController::setBaseSpeed(int speed) {
    baseSpeed = speed;
}

void MotorController::setTurnSpeed(int speed) {
    turnSpeed = speed;
}

void MotorController::forward() {
    analogWrite(L_FWD, baseSpeed);
    analogWrite(L_REV, 0);
    analogWrite(R_FWD, baseSpeed);
    analogWrite(R_REV, 0);
}

void MotorController::backward() {
    analogWrite(L_FWD, 0);
    analogWrite(L_REV, baseSpeed);
    analogWrite(R_FWD, 0);
    analogWrite(R_REV, baseSpeed);
}

void MotorController::stop() {
    analogWrite(L_FWD, 0);
    analogWrite(L_REV, 0);
    analogWrite(R_FWD, 0);
    analogWrite(R_REV, 0);
}

void MotorController::turnLeft() {
    analogWrite(L_FWD, 0);
    analogWrite(L_REV, turnSpeed);
    analogWrite(R_FWD, turnSpeed);
    analogWrite(R_REV, 0);
}

void MotorController::turnRight() {
    analogWrite(L_FWD, turnSpeed);
    analogWrite(L_REV, 0);
    analogWrite(R_FWD, 0);
    analogWrite(R_REV, turnSpeed);
}

void MotorController::steerLeft() {
    analogWrite(L_FWD, baseSpeed - 25);
    analogWrite(L_REV, 0);
    analogWrite(R_FWD, baseSpeed);
    analogWrite(R_REV, 0);
}

void MotorController::steerRight() {
    analogWrite(L_FWD, baseSpeed);
    analogWrite(L_REV, 0);
    analogWrite(R_FWD, baseSpeed - 25);
    analogWrite(R_REV, 0);
}
