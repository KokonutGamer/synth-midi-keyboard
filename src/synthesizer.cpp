#include "Arduino.h"
#include "synthesizer.h"
#include <include/pmc.h>
#include "note_table.h"

Synthesizer::Synthesizer(uint32_t sampleRate) : m_SampleRate(sampleRate) {
	env.setADSR(attack, decay, sustain, release);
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

void Synthesizer::selectParam(uint8_t num) {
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

void Synthesizer::editParam(int dir) {
	float step = dir*0.1f;
	switch (selectedParam) {
		case Param::Pitch:
			break;
		case Param::Attack:
			attack = constrain(attack + step, 0.1f, 10.0f);
			env.setAttack(attack);
			break;
		case Param::Decay:
			decay = constrain(decay + step, 0.1f, 10.0f);
			env.setDecay(decay);
			break;
		case Param::Sustain:
			sustain = constrain(sustain + step, 0.0f, 10.0f);
			env.setSustain(sustain);
			break;
		case Param::Release:
			release = constrain(release + step, 0.1f, 10.0f);
			env.setRelease(release);
			break;
		case Param::LFO:
			break;
	}
}

float Synthesizer::renderSample() {
	return ((vco.nextSample() + lfo.nextSample()) / 2.0f) * env.nextSample();
}
