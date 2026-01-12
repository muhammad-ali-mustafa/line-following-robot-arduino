#ifndef COLOR_SENSOR_H
#define COLOR_SENSOR_H

#include <Arduino.h>
#include "Config.h"

class ColorSensor {
public:
    ColorSensor();
    void init();
    bool isBlue();

private:
    unsigned long R, G, B;
    void readColors();
};

#endif // COLOR_SENSOR_H
