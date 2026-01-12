#include "ColorSensor.h"

ColorSensor::ColorSensor() {
    R = 0;
    G = 0;
    B = 0;
}

void ColorSensor::init() {
    pinMode(TCS_S2, OUTPUT);
    pinMode(TCS_S3, OUTPUT);
    pinMode(TCS_OUT, INPUT);
}

void ColorSensor::readColors() {
    digitalWrite(TCS_S2, LOW);
    digitalWrite(TCS_S3, LOW);
    // Added timeout to avoid blocking if sensor is disconnected
    R = pulseIn(TCS_OUT, LOW, 100000);

    digitalWrite(TCS_S2, LOW);
    digitalWrite(TCS_S3, HIGH);
    B = pulseIn(TCS_OUT, LOW, 100000);

    digitalWrite(TCS_S2, HIGH);
    digitalWrite(TCS_S3, HIGH);
    G = pulseIn(TCS_OUT, LOW, 100000);

    // Debug print
    Serial.print("R=");
    Serial.print(R);
    Serial.print(" G=");
    Serial.print(G);
    Serial.print(" B=");
    Serial.println(B);
}

bool ColorSensor::isBlue() {
    readColors();

    if (R <= 900 && G <= 800 && B <= 800) {
        Serial.println(" --> WHITE");
        return false;
    } else {
        Serial.println(" --> BLUE");
        return true;
    }
}
