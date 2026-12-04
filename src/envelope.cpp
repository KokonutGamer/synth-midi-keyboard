/*
 * AI Assistance Disclosure
 *
 * AI Tool: OpenAI ChatGPT (GPT-6.2)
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

/**
 * Initializes the envelope in its idle stage with all
 * ADSR parameters set to zero.
 *
 * @param sampleRate Number of audio samples per second.
 */
Envelope::Envelope(int sampleRate)
    : currentStage(Stage::Idle),
      sampleRate(sampleRate),
      level(0),
      attackTime(0),
      decayTime(0),
      releaseTime(0),
      sustainLevel(0),
      elapsedSamples(0),
      releaseStartLevel(0) {}

/**
 * Converts a duration in milliseconds into the corresponding
 * number of audio samples at the configured sample rate.
 *
 * Uses 64-bit arithmetic to prevent multiplication overflow.
 *
 * @param milliseconds Duration in milliseconds.
 * @return Corresponding number of audio samples.
 */
uint64_t Envelope::millisecondsToSamples(
    int milliseconds) const {

    if (milliseconds <= 0 || sampleRate <= 0) {
        return 0;
    }

    return (static_cast<uint64_t>(milliseconds) // to prevent overflow 
            * sampleRate) / 1000;
}

/**
 * Configures all four ADSR parameters using their
 * independent setter functions.
 *
 * @param attack  Attack duration in milliseconds.
 * @param decay   Decay duration in milliseconds.
 * @param sustain Sustain amplitude between 0 and 1000.
 * @param release Release duration in milliseconds.
 */
void Envelope::setADSR(int attack, int decay,
                       int sustain, int release) {
    setAttack(attack);
    setDecay(decay);
    setSustain(sustain);
    setRelease(release);
}

/**
 * Sets the attack duration in milliseconds.
 *
 * @param attack Attack duration, clamped to a minimum of zero.
 */
void Envelope::setAttack(int attack) {
    attackTime = attack >= 0 ? attack : 0;
}

/**
 * Sets the decay duration in milliseconds.
 *
 * @param decay Decay duration, clamped to a minimum of zero.
 */
void Envelope::setDecay(int decay) {
    decayTime = decay >= 0 ? decay : 0;
}

/**
 * Sets the sustain amplitude level.
 *
 * @param sustain Amplitude clamped between 0 and 1000.
 */
void Envelope::setSustain(int sustain) {
    sustainLevel = sustain;

    if (sustainLevel < 0) {
        sustainLevel = 0;
    }

    if (sustainLevel > MAX_LEVEL) {
        sustainLevel = MAX_LEVEL;
    }
}

/**
 * Sets the release duration in milliseconds.
 *
 * @param release Release duration, clamped to a minimum of zero.
 */
void Envelope::setRelease(int release) {
    releaseTime = release >= 0 ? release : 0;
}

/**
 * Initiates the attack stage and resets the amplitude
 * and elapsed sample counter.
 */
void Envelope::noteOn() {
    level = 0;
    elapsedSamples = 0;
    currentStage = Stage::Attack;
}

/**
 * Initiates the release stage from the current amplitude.
 *
 * Stores the current amplitude so that the release stage
 * can begin during attack, decay, or sustain.
 */
void Envelope::noteOff() {
    if (currentStage == Stage::Idle) {
        return;
    }

    if (releaseTime <= 0 || sampleRate <= 0) {
        level = 0;
        elapsedSamples = 0;
        currentStage = Stage::Idle;
    } else {
        releaseStartLevel = level;
        elapsedSamples = 0;
        currentStage = Stage::Release;
    }
}

/**
 * Calculates the next amplitude level based on the current
 * ADSR stage and the number of elapsed audio samples.
 *
 * Calculates amplitude directly from stage progression
 * to avoid precision loss from integer division of small
 * per-sample increments.
 *
 * @return Amplitude level between 0 and 1000.
 */
int Envelope::nextSample() {
    switch (currentStage) {
        case Stage::Idle:
            level = 0;
            break;

        case Stage::Attack: {
            uint64_t totalSamples =
                millisecondsToSamples(attackTime);

            elapsedSamples++; // to know how much we have progressed in the current attack stage

            // Transition to decay when attack is complete.
            if (elapsedSamples >= totalSamples) {
                level = MAX_LEVEL;
                elapsedSamples = 0;
                currentStage = Stage::Decay;
            } else {
                // Increase amplitude from zero to maximum.
                level = (MAX_LEVEL * elapsedSamples)
                        / totalSamples;
            }

            break;
        }

        case Stage::Decay: {
            uint64_t totalSamples =
                millisecondsToSamples(decayTime);

            elapsedSamples++;

            // Transition to sustain when decay is complete.
            if (elapsedSamples >= totalSamples) {
                level = sustainLevel;
                elapsedSamples = 0;
                currentStage = Stage::Sustain;
            } else {
                // Decrease amplitude toward the sustain level.
                level = MAX_LEVEL -
                    ((MAX_LEVEL - sustainLevel)
                     * elapsedSamples) / totalSamples;
            }

            break;
        }

        case Stage::Sustain:
            // Maintain the configured sustain amplitude.
            level = sustainLevel;
            break;

        case Stage::Release: {
            uint64_t totalSamples =
                millisecondsToSamples(releaseTime);

            elapsedSamples++;

            // Transition to idle when release is complete.
            if (elapsedSamples >= totalSamples) {
                level = 0;
                elapsedSamples = 0;
                currentStage = Stage::Idle;
            } else {
                // Decrease amplitude from the release
                // starting level toward zero.
                level = releaseStartLevel -
                    (releaseStartLevel * elapsedSamples)
                    / totalSamples;
            }

            break;
        }
    }

    return level;
}