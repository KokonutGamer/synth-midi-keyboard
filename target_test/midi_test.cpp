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

/*
 * Arduino
 */
void setup() {
	Serial.begin(115200);
	Serial.println("==================== Running MIDI Test ====================");

	MIDI.begin(MIDI_CHANNEL_OMNI);
	MIDI.setHandleNoteOn(handleNoteOn);
	MIDI.setHandleNoteOff(handleNoteOff);

	pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
	if (MIDI.read()) {
		Serial.println("Event received.");
	}
}
