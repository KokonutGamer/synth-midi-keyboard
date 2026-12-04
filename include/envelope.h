/*
 * AI Assistance Disclosure
 *
 * AI Tool: OpenAI ChatGPT (GPT-6)
 *
 * This code was generated with assistance from ChatGPT.
 * I reviewed the implementation and studied its logic, including
 * the functions, variables, calculations, and control flow.
 * I understand how the code works and can explain its functionality.
 *
 * Verification: I reviewed the code line by line and checked
 * its logic against the intended module behavior.
 *
 * Author: Matiyas Dawit
 */
#ifndef ENVELOPE_H
#define ENVELOPE_H

class Envelope {
 private:
	/**
	 * Creates the different stages in the ADSR lifecycle
	 *
	 * @param Idle     No key is pressed
	 * @param Attack   Increase in amplitude toward maximum
	 * @param Decay    Decrease in ampltitude toward sustian level
	 * @param Sustain  Hold the same Amplitutde
	 * @param Release  Decrease the amplitude to 0
	 */
	enum class Stage { Idle, Attack, Decay, Sustain, Release };

	Stage currentStage;

	float sampleRate;
	float level;

	float attackTime;
	float decayTime;
	float sustainLevel;
	float releaseTime;
	float releaseStep;

 public:
	Envelope(float sampleRate);

	/**
	 * Configures all four ADSR parameters.
	 *
	 * @param attack  Attack duration in seconds.
	 * @param decay   Decay duration in seconds.
	 * @param sustain Sustain amplitude level between 0.0 and 1.0.
	 * @param release Release duration in seconds.
	 */
	void setADSR(float attack, float decay, float sustain, float release);

	/**
	 * Sets the attack duration in seconds.
	 *
	 * @param attack Attack duration.
	 */
	void setAttack(float attack);

	/**
	 * Sets the decay duration in seconds.
	 *
	 * @param decay Decay duration.
	 */
	void setDecay(float decay);

	/**
	 * Sets the sustain amplitude level.
	 *
	 * @param sustain Amplitude level between 0.0 and 1.0.
	 */
	void setSustain(float sustain);

	/**
	 * Sets the release duration in seconds.
	 *
	 * @param release Release duration.
	 */
	void setRelease(float release);

	/**
	 * Triggers the attack stage
	 */
	void noteOn();

	/**
	 * Triggers the release stage
	 */
	void noteOff();

	/**
	 * Calculates the next amplitude level based on its current stage
	 */
	float nextSample();
};

#endif
