// Coordinates modules and returns samples for output.

#include "oscillator.h"
#include "lfo.h"
#include "envelope.h"

#include <cstdint>

class Synthesizer {
    private:
        uint32_t m_SampleRate;

        // TODO: Could add default constructors and initialize these in constructor instead
        Oscillator vco = Oscillator(m_SampleRate);
        LFO lfo = LFO(m_SampleRate);
        Envelope env = Envelope(m_SampleRate);

        /**
         * Start sampling
         */
        void initSampleTimer();

        /**
         * Envelope values
         * TODO: Add separate setters in envelope instead
         */
        float attack;
        float decay;
        float sustain;
        float release;
        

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
         * Edit a module control value.
         *
         * @param module    The module to edit.
         * @param val       The updated value.
         */
        void cc(uint8_t module, uint8_t val); // control change

        /**
         * Prompt modules for values, combine values into sample, write sample to DAC.
         */
        float renderSample();
};