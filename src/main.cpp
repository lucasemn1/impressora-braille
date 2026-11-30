#include <Arduino.h>
#include <modules/OpticalEncoder.h>

#include "modules/DcMotor.h"

DcMotor xAxis = DcMotor(25, 18,19);
int xPulses = 0;

OpticalEncoder encoder = OpticalEncoder(32, [](OpticalEncoderState state) {
    if (xPulses < 50) {
        xAxis.start(CW);
        xPulses++;
    } else if (xPulses >= 50) {
        xAxis.stop();
        xPulses--;
        xAxis.start(CCW);
    }
});


bool previousIsFree = false;

void setup() {
    Serial.begin(115200);

    encoder.setup();
    xAxis.setup();
    xAxis.start(CW);
}

void loop() {
    delay(500);
}