#include <Arduino.h>
#include <MIDI.h>

/*
 * Globals
 */
midi::SerialMIDI<HardwareSerial> serialMIDI(Serial1);
midi::MidiInterface<midi::SerialMIDI<HardwareSerial>> MIDI(
    (midi::SerialMIDI<HardwareSerial>&)serialMIDI);
// MIDI_CREATE_DEFAULT_INSTANCE()

/**
 * Triggers when the default MIDI instance receives a NoteOn event.
 *
 * @param channel 	Channel the message came from.
 * @param pitch		Pitch of the note to play.
 * @param velocity	Velocity of the note to play.
 */
void handleNoteOn(byte channel, byte pitch, byte velocity) {
	digitalWrite(LED_BUILTIN, HIGH);

	Serial.print("P = ");
	Serial.print(pitch);
	Serial.print(", V = ");
	Serial.println(velocity);
}

/**
 * Triggers when the default MIDI instance receives a NoteOff event.
 *
 * @param channel 	Channel the message came from.
 * @param pitch		Pitch of the note to stop.
 * @param velocity	Velocity of the note to stop.
 */
void handleNoteOff(byte channel, byte pitch, byte velocity) {
	digitalWrite(LED_BUILTIN, LOW);

	Serial.print("P = ");
	Serial.print(pitch);
	Serial.print(", V = ");
	Serial.println(velocity);
}

/**
 * Triggers when the default MIDI instance receives a Control Change event.
 *
 * @param channel 	Channel the message came from.
 * @param number	Control being changed.
 * @param value		Value to change control to.
 */
void handleControlChange(byte channel, byte number, byte value) {
	Serial.print("Num = ");
	Serial.print(number);
	Serial.print(", Val = ");
	Serial.println(value);
}

/**
 * Triggers when the default MIDI instance receives a Program Change event.
 *
 * @param channel 	Channel the message came from.
 * @param number	Program number.
 */
void handleProgramChange(byte channel, byte number) {
	Serial.print("Program = ");
	Serial.println(number);
}

/**
 * Triggers when the default MIDI instance receives a Pitch Bend event.
 *
 * @param channel 	Channel the message came from.
 * @param pitch	Pitch number.
 */
void handlePitchBend(byte channel, int pitch) {
	Serial.print("Pitch = ");
	Serial.println(pitch);
}

/*
 * Arduino
 */
void setup() {
	Serial.begin(115200);
	Serial.println("==================== Running MIDI Test ====================");

	MIDI.begin(MIDI_CHANNEL_OMNI);
	MIDI.setHandleNoteOn(handleNoteOn);
	MIDI.setHandleNoteOff(handleNoteOff);
	MIDI.setHandleControlChange(handleControlChange);
	MIDI.setHandleProgramChange(handleProgramChange);
	MIDI.setHandlePitchBend(handlePitchBend);

	pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
	if (MIDI.read()) {
		// Serial.println("Event received.");
	}
}
