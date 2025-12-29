#ifndef MOTOR_CONTROLLER_H
#define MOTOR_CONTROLLER_H

#include <Arduino.h>
#include "Config.h"

class MotorController {
public:
    MotorController();
    void init();
    void forward();
    void backward();
    void stop();
    void turnLeft();
    void turnRight();
    void steerLeft();
    void steerRight();

    void setBaseSpeed(int speed);
    void setTurnSpeed(int speed);

private:
    int baseSpeed;
    int turnSpeed;
};

#endif // MOTOR_CONTROLLER_H
