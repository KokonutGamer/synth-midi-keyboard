#include <Arduino.h>
#include "Synthesizer.h"
#include "DacOutput.h"

/*
 * Globals
 */
static constexpr uint32_t SAMPLE_RATE = 10000;

Synthesizer synth = Synthesizer(static_cast<uint32_t>(SAMPLE_RATE));
static DacOutput dac;
volatile bool doRender = false;

/*
 * Arduino
 */
void setup() {
	Serial.begin(115200);
	Serial.println("Hello, World!");
}

void loop() {
	synth.noteOn(60, 127);
	delay(250);
	synth.noteOff(60);
	delay(100);

	synth.noteOn(64, 127);
	delay(250);
	synth.noteOff(64);
	delay(100);

	synth.noteOn(67, 127);
	delay(250);
	synth.noteOff(67);
	delay(100);

	synth.noteOn(72, 127);
	delay(500);
	synth.noteOff(72);
	delay(200);

	synth.noteOn(67, 127);
	delay(250);
	synth.noteOff(67);
	delay(100);

	synth.noteOn(64, 127);
	delay(250);
	synth.noteOff(64);
	delay(100);

	synth.noteOn(60, 127);
	delay(500);
	synth.noteOff(60);
	delay(500);
}

/*
 * ISR
 */
void TC0_Handler() {
	TC_GetStatus(TC0, 0); // read interrupt register to clear status flag
	dac.writeFloat(synth.renderSample());
	// doRender = true;
}