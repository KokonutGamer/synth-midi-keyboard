#include <Arduino.h>

#include "dac_output.h"
#include "note_table.h"
#include "synthesizer.h"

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

static constexpr int gap = 0;

static constexpr int sixteenth = 135;
static constexpr int eighth = 270;
static constexpr int quarter = 541;
static constexpr int half = 1081;

void loop() {
	synth.noteOn(noteNumber("A4"), 127);
	delay(eighth);
	synth.noteOff(noteNumber("A4"));
	delay(gap);

	synth.noteOn(noteNumber("E5"), 127);
	delay(eighth);
	synth.noteOff(noteNumber("E5"));
	delay(gap);

	synth.noteOn(noteNumber("C5"), 127);
	delay(eighth);
	synth.noteOff(noteNumber("C5"));
	delay(gap);

	synth.noteOn(noteNumber("B5"), 127);
	delay(eighth + sixteenth);
	synth.noteOff(noteNumber("B5"));
	delay(gap);

	synth.noteOn(noteNumber("A5"), 127);
	delay(eighth + sixteenth);
	synth.noteOff(noteNumber("A5"));
	delay(gap);

	synth.noteOn(noteNumber("E5"), 127);
	delay(sixteenth);
	synth.noteOff(noteNumber("E5"));
	delay(gap);

	synth.noteOn(noteNumber("C5"), 127);
	delay(eighth);
	synth.noteOff(noteNumber("C5"));
	delay(gap);

	synth.noteOn(noteNumber("G5"), 127);
	delay(eighth + sixteenth);
	synth.noteOff(noteNumber("G5"));
	delay(gap);

	synth.noteOn(noteNumber("F5"), 127);
	delay(eighth);
	synth.noteOff(noteNumber("F5"));
	delay(gap);

	synth.noteOn(noteNumber("A4"), 127);
	delay(eighth);
	synth.noteOff(noteNumber("A4"));
	delay(gap);

	synth.noteOn(noteNumber("C5"), 127);
	delay(eighth + sixteenth);
	synth.noteOff(noteNumber("C5"));
	delay(gap);

	synth.noteOn(noteNumber("D5"), 127);
	delay(eighth + sixteenth);
	synth.noteOff(noteNumber("D5"));
	delay(gap);

	synth.noteOn(noteNumber("B4"), 127);
	delay(half + eighth);
	synth.noteOff(noteNumber("B4"));
	delay(gap);

	synth.noteOn(noteNumber("C5"), 127);
	delay(quarter);
	synth.noteOff(noteNumber("C5"));
	delay(gap);

	synth.noteOn(noteNumber("D5"), 127);
	delay(quarter);
	synth.noteOff(noteNumber("D5"));
	delay(gap);

	synth.noteOn(noteNumber("D5"), 127);
	delay(half);
	synth.noteOff(noteNumber("D5"));
	delay(gap);

	synth.noteOn(noteNumber("E5"), 127);
	delay(half);
	synth.noteOff(noteNumber("E5"));
	delay(1000);
}

/*
 * ISR
 */
void TC0_Handler() {
	TC_GetStatus(TC0, 0);  // read interrupt register to clear status flag
	dac.writeFloat(synth.renderSample());
	// doRender = true;
}