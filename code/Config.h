#ifndef CONFIG_H
#define CONFIG_H

// =============================
// PIN DEFINITIONS
// =============================
// Line Sensors
#define F1   22
#define F2   24
#define MS1  27
#define MS2  26

// Motor Driver
#define L_FWD  6
#define L_REV  7
#define R_FWD  9
#define R_REV  8

// TCS3200 COLOR SENSOR PINS
#define TCS_S2  37
#define TCS_S3  38
#define TCS_OUT 36

// =============================
// CONSTANTS
// =============================
const int DEFAULT_BASE_SPEED = 80;
const int DEFAULT_TURN_SPEED = 90;

#endif // CONFIG_H
