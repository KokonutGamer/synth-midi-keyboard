#include "synthesizer.h"
#include <include/pmc.h>
#include "note_table.h"

Synthesizer::Synthesizer(uint32_t sampleRate) : m_SampleRate(sampleRate) {
	env.setADSR(0.1f, 0.2f, 0.7f, 0.3f);
	initSampleTimer();
}

uint32_t Synthesizer::getSampleRate() { return m_SampleRate; }

// Timer triggers ISR: void TC0_Handler() {}
void Synthesizer::initSampleTimer() {
	pmc_set_writeprotect(false);    // allow writing to PCM (clock) registers
	pmc_enable_periph_clk(ID_TC0);  // enable peripheral clock 0

	// configure TC0, channel 0, waveform mode | count up and reset on RC | use
	// clock 1 (Master clock/2)
	TC_Configure(TC0, 0,
	             TC_CMR_WAVE | TC_CMR_WAVSEL_UP_RC | TC_CMR_TCCLKS_TIMER_CLOCK1);

	uint32_t compareValue =
	    84000000 / 2 / m_SampleRate;  // MCK/divisor/SampleRate
	TC_SetRC(TC0, 0, compareValue);

	// attach interrupt to RC compare value
	TC0->TC_CHANNEL[0].TC_IER = TC_IER_CPCS;
	TC0->TC_CHANNEL[0].TC_IDR = ~TC_IER_CPCS;

	TC_Start(TC0, 0);          // start timer
	NVIC_EnableIRQ(TC0_IRQn);  // enable interrupt in interrupt controller
}

void Synthesizer::noteOn(uint8_t note, uint8_t vel) {
	vco.setFrequency(NOTES[note].freq);
	env.noteOn();
}

void Synthesizer::noteOff(uint8_t note) { env.noteOff(); }

void Synthesizer::programChange(uint8_t num) {
	switch(num) {
		case 0:
			selectedParam = Param::Pitch;
			break;
		case 1:
			selectedParam = Param::Attack;
			break;
		case 2:
			selectedParam = Param::Decay;
			break;
		case 3:
			selectedParam = Param::Sustain;
			break;
		case 4:
			selectedParam = Param::Release;
			break;
		case 5:
			selectedParam = Param::LFO;
			break;
	}
}

void Synthesizer::controlChange(int val) {
	float level = val / 127.0f; // convert to float [0, 1]
	switch (selectedParam) {
		case Param::Pitch:
			break;
		case Param::Attack:
			env.setAttack(level);
			break;
		case Param::Decay:
			env.setDecay(level);
			break;
		case Param::Sustain:
			env.setSustain(level);
			break;
		case Param::Release:
			env.setRelease(level);
			break;
		case Param::LFO:
			break;
	}
}

float Synthesizer::renderSample() {
	return ((vco.nextSample() + lfo.nextSample()) / 2.0f) * env.nextSample();
}
