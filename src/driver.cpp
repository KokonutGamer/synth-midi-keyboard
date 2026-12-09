#include <Arduino.h>
#include <MIDI.h>

#include "synthesizer.h"
#include "dac_output.h"

/*
 * Globals
 */
MIDI_CREATE_DEFAULT_INSTANCE()

static constexpr uint32_t SAMPLE_RATE = 10000;

static Synthesizer synth = Synthesizer(static_cast<uint32_t>(SAMPLE_RATE));
static DacOutput dac;
volatile bool doRender = false;

bool editAllowed = true;

/**
 * Triggers when the default MIDI instance receives a NoteOn event.
 *
 * @param channel 	Channel the message came from.
 * @param pitch		Pitch of the note to play.
 * @param velocity	Velocity of the note to play.
 */
void handleNoteOn(byte channel, byte pitch, byte velocity) {
	synth.noteOn(pitch, velocity);
}

/**
 * Triggers when the default MIDI instance receives a NoteOff event.
 *
 * @param channel 	Channel the message came from.
 * @param pitch		Pitch of the note to stop.
 * @param velocity	Velocity of the note to stop.
 */
void handleNoteOff(byte channel, byte pitch, byte velocity) {
	synth.noteOff(pitch);
}

/**
 * Triggers when the default MIDI instance receives a Program Change event.
 *
 * @param channel 	Channel the message came from.
 * @param number	Program number.
 */
void handleProgramChange(byte channel, byte number) {
	synth.selectParam(number);
}

/**
 * Triggers when the default MIDI instance receives a Pitch Bend event.
 *
 * @param channel 	Channel the message came from.
 * @param pitch		Pitch number.
 */
void handlePitchBend(byte channel, int pitch) {
	if (editAllowed == true) {
		if (pitch >= 5000) {
			editAllowed = false;
			synth.editParam(1);
		} else if (pitch <= -5000) {
			editAllowed = false;
			synth.editParam(-1);
		}
	} else {
		if (pitch == 0) {
			editAllowed = true;
		}
	}
}

/*
 * Arduino
 */
void setup() {
	Serial.begin(115200);
	MIDI.begin(MIDI_CHANNEL_OMNI);
	MIDI.setHandleNoteOn(handleNoteOn);
	MIDI.setHandleNoteOff(handleNoteOff);
	MIDI.setHandleProgramChange(handleProgramChange);
	MIDI.setHandlePitchBend(handlePitchBend);
}

void loop() {
	if (doRender) {
		doRender = false;
		dac.writeFloat(synth.renderSample());
	}

	MIDI.read();
}

/*
 * ISR
 */
void TC0_Handler() {
	TC_GetStatus(TC0, 0);  // read interrupt register to clear status flag
	doRender = true;
}