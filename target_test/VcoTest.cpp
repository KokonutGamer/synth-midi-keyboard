#include <Arduino.h>

#include "oscillator.h"
#include "DacOutput.h"

static DacOutput dac;
Oscillator VCO = Oscillator(5000);

void setup() {
	Serial.begin(115200);
	Serial.println("==================== Running VCO Test ====================");
	VCO.setFrequency(500);
}

void loop() {
	float sample = VCO.nextSample();
	// Serial.println(sample);
	dac.writeFloat(sample);
	delayMicroseconds(200);
}