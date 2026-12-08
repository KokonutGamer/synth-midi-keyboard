// Coordinates modules and returns samples for output.

#include <cstdint>

#include "envelope.h"
#include "lfo.h"
#include "oscillator.h"

class Synthesizer {
 private:
	uint32_t m_SampleRate;

	// TODO: Could add default constructors and initialize these in constructor
	// instead
	Oscillator vco = Oscillator(m_SampleRate);
	LFO lfo = LFO(m_SampleRate);
	Envelope env = Envelope(m_SampleRate);

	/**
	 * Start sampling
	 */
	void initSampleTimer();

	/**
	 * Parameter currently being edited by controlChange
	 */
	enum class Param { Pitch, Attack, Decay, Sustain, Release, LFO};

	Param selectedParam;

 public:
	/**
	 * Constructor
	 */
	Synthesizer(uint32_t sampleRate);

	/**
	 * Returns sample rate
	 */
	uint32_t getSampleRate();

	/**
	 * Play a note with the given frequency.
	 *
	 * @param note  The frequency of the note to play.
	 * @param vel   The velocity of the note.
	 */
	void noteOn(uint8_t note, uint8_t vel);

	/**
	 * Stop playing a note with the given frequency.
	 *
	 * @param note  The frequency of the note to play.
	 */
	void noteOff(uint8_t note);

    /**
	 * Edit module being controlled.
	 *
	 * @param num    The module to edit.
	 */
	void programChange(uint8_t num);

	/**
	 * Edit module value.
	 *
	 * @param val	The updated value.
	 */
	void controlChange(int val);

	/**
	 * Prompt modules for values, combine values into sample, write sample to DAC.
	 */
	float renderSample();
};