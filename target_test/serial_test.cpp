#include <Arduino.h>

static char MSG[8];  // max message size is 64 bits

/*
 * Arduino
 */
void setup() {
	Serial1.begin(31250);
	Serial.begin(115200);
	Serial.println(
	    "==================== Running Serial Test ====================");
}

void loop() {
	if (Serial1.available()) {
		Serial1.readBytes(MSG, 8);
		Serial.println(MSG);
	}
}
