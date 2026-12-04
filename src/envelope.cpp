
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
#include "envelope.h"

Envelope::Envelope(float sampleRate)
    : currentStage(Stage::Idle),
      sampleRate(sampleRate),
      level(0.0f),
      attackTime(0.1f),
      decayTime(0.2f),
      sustainLevel(0.7f),
      releaseTime(0.3f),
      releaseStep(0.0f) {}

/**
 * Configures all four ADSR parameters using their
 * independent setter functions.
 *
 * @param attack  Attack duration in seconds.
 * @param decay   Decay duration in seconds.
 * @param sustain Sustain amplitude level between 0.0 and 1.0.
 * @param release Release duration in seconds.
 */
void Envelope::setADSR(float attack, float decay, float sustain,
                       float release) {
	setAttack(attack);
	setDecay(decay);
	setSustain(sustain);
	setRelease(release);
}

/**
 * Sets the attack duration in seconds.
 *
 * @param attack Attack duration, clamped to a minimum of zero.
 */
void Envelope::setAttack(float attack) {
	attackTime = attack >= 0.0f ? attack : 0.0f;
}

/**
 * Sets the decay duration in seconds.
 *
 * @param decay Decay duration, clamped to a minimum of zero.
 */
void Envelope::setDecay(float decay) {
	decayTime = decay >= 0.0f ? decay : 0.0f;
}

/**
 * Sets the sustain amplitude level.
 *
 * @param sustain Amplitude level, clamped between 0.0 and 1.0.
 */
void Envelope::setSustain(float sustain) {
	sustainLevel = sustain;

	if (sustainLevel < 0.0f) sustainLevel = 0.0f;
	if (sustainLevel > 1.0f) sustainLevel = 1.0f;
}

/**
 * Sets the release duration in seconds.
 *
 * @param release Release duration, clamped to a minimum of zero.
 */
void Envelope::setRelease(float release) {
	releaseTime = release >= 0.0f ? release : 0.0f;
}

/**
 * Triggers the attack stage
 */
void Envelope::noteOn() {
	// level = 0.0f; // Level reset causes abrupt magnitude change that leads to
	// clicking sound
	currentStage = Stage::Attack;
}

/**
 * Triggers the release stage
 */
void Envelope::noteOff() {
	if (currentStage == Stage::Idle) {
		return;
	}

	if (releaseTime <= 0.0f || sampleRate <= 0.0f) {
		level = 0.0f;
		currentStage = Stage::Idle;
	} else {
		releaseStep = level / (releaseTime * sampleRate);
		currentStage = Stage::Release;
	}
}

/**
 * Calculates the next amplitude level based on its current stage
 */
float Envelope::nextSample() {
	switch (currentStage) {
		case Stage::Idle:
			level = 0.0f;
			break;

		case Stage::Attack:
			if (attackTime <= 0.0f || sampleRate <= 0.0f) {
				level = 1.0f;
			} else {
				level += 1.0f / (attackTime * sampleRate);
			}

			if (level >= 1.0f) {
				level = 1.0f;
				currentStage = Stage::Decay;
			}
			break;

		case Stage::Decay:
			if (decayTime <= 0.0f || sampleRate <= 0.0f) {
				level = sustainLevel;
			} else {
				level -= (1.0f - sustainLevel) / (decayTime * sampleRate);
			}

			if (level <= sustainLevel) {
				level = sustainLevel;
				currentStage = Stage::Sustain;
			}
			break;

		case Stage::Sustain:
			level = sustainLevel;
			break;

		case Stage::Release:
			level -= releaseStep;

			if (level <= 0.0f) {
				level = 0.0f;
				currentStage = Stage::Idle;
			}
			break;
	}

	return level;
}
