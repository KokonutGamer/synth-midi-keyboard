/*
 * AI Assistance Disclosure
 *
 * AI Tool: OpenAI ChatGPT (GPT-6.2)
 *
 * This code was generated with assistance from ChatGPT.
 * Verification: Author review and test execution done by Matiyas Dawit.
 *
 * Author: Matiyas Dawit
 */


#include <gtest/gtest.h>

#include "envelope.h"
#include "lfo.h"
#include "oscillator.h"

    /**
		 * Tests the VCO against predetermined waveform samples.
		 */
    TEST(OscillatorTest, GeneratesCorrectSamples) {
	Oscillator vco(8.0f);
	vco.setFrequency(2.0f);

	float expected[] = {0, 1, 0, -1, 0};

	for (int i = 0; i < 5; i++) {
		float actual = vco.nextSample();
		EXPECT_NEAR(actual, expected[i], 0.0001f);
	}
}

/**
 * Tests the LFO against predetermined waveform samples.
 */
TEST(LFOTest, GeneratesCorrectSamples) {
	LFO lfo(8.0f);
	lfo.setRate(2.0f);

	float expected[] = {0, 1, 0, -1, 0};

	for (int i = 0; i < 5; i++) {
		float actual = lfo.nextSample();
		EXPECT_NEAR(actual, expected[i], 0.0001f);
	}
}

/**
 * Tests the complete ADSR envelope lifecycle.
 */
TEST(EnvelopeTest, CompletesADSRCycle) {
	Envelope env(8.0f);
	env.setADSR(0.5f, 0.5f, 0.5f, 0.5f);

	// Attack
	env.noteOn();

	// Attack
	float expectedAttack[] = {0.25f, 0.5f, 0.75f, 1.0f};

	for (int i = 0; i < 4; i++) {
		float actual = env.nextSample();
		EXPECT_NEAR(actual, expectedAttack[i], 0.0001f);
	}

	// Decay
	float expectedDecay[] = {0.875f, 0.75f, 0.625f, 0.5f};

	for (int i = 0; i < 4; i++) {
		float actual = env.nextSample();
		EXPECT_NEAR(actual, expectedDecay[i], 0.0001f);
	}

	// Sustain
	for (int i = 0; i < 4; i++) {
		EXPECT_NEAR(env.nextSample(), 0.5f, 0.0001f);
	}

	// Release
	env.noteOff();

	float expectedRelease[] = {0.375f, 0.25f, 0.125f, 0.0f};

	for (int i = 0; i < 4; i++) {
		float actual = env.nextSample();
		EXPECT_NEAR(actual, expectedRelease[i], 0.0001f);
	}

	// Idle
	EXPECT_NEAR(env.nextSample(), 0.0f, 0.0001f);
}

int main(int argc, char **argv) {
	testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}