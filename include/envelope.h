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

#ifndef ENVELOPE_H
#define ENVELOPE_H

#include <cstdint>

class Envelope {
private:
    /**
     * Represents the different stages of the ADSR lifecycle.
     */
    enum class Stage {
        Idle,
        Attack,
        Decay,
        Sustain,
        Release
    };

    Stage currentStage;

    // Maximum amplitude of the envelope.
    static constexpr int MAX_LEVEL = 1000;

    // Number of audio samples generated per second.
    int sampleRate;

    // Current amplitude level between 0 and 1000.
    int level;

    // Duration of each timed stage in milliseconds.
    int attackTime;
    int decayTime;
    int releaseTime;

    // Amplitude maintained during the sustain stage.
    int sustainLevel;

    // Number of samples elapsed in the current stage.
    uint64_t elapsedSamples;

    // Amplitude at the beginning of the release stage.
    int releaseStartLevel;

    /**
     * Converts a duration in milliseconds into a sample count.
     *
     * @param milliseconds Duration in milliseconds.
     * @return Corresponding number of audio samples.
     */
    uint64_t millisecondsToSamples(int milliseconds) const;

public:
    /**
     * Initializes the envelope in its idle stage.
     *
     * @param sampleRate Number of audio samples per second.
     */
    Envelope(int sampleRate);

    /**
     * Configures all four ADSR parameters.
     *
     * @param attack  Attack duration in milliseconds.
     * @param decay   Decay duration in milliseconds.
     * @param sustain Sustain amplitude between 0 and 1000.
     * @param release Release duration in milliseconds.
     */
    void setADSR(int attack, int decay, int sustain,
                 int release);

    /**
     * Sets the attack duration in milliseconds.
     *
     * @param attack Attack duration.
     */
    void setAttack(int attack);

    /**
     * Sets the decay duration in milliseconds.
     *
     * @param decay Decay duration.
     */
    void setDecay(int decay);

    /**
     * Sets the sustain amplitude level.
     *
     * @param sustain Amplitude between 0 and 1000.
     */
    void setSustain(int sustain);

    /**
     * Sets the release duration in milliseconds.
     *
     * @param release Release duration.
     */
    void setRelease(int release);

    /**
     * Initiates the attack stage.
     */
    void noteOn();

    /**
     * Initiates the release stage.
     */
    void noteOff();

    /**
     * Calculates the next amplitude based on the current
     * stage and elapsed sample count.
     *
     * @return Amplitude between 0 and 1000.
     */
    int nextSample();
};

#endif