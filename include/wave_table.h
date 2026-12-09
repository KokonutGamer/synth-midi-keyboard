#ifndef WAVE_TABLE_H
#define WAVE_TABLE_H

#include <cmath>

static constexpr int s_TableSize = 1024;

class WaveTable {
 public:
	/**
	 * Constructor
	 */
	WaveTable();

	inline float getSample(float freq, unsigned int step, float sampleRate) {
		return m_Table[static_cast<int>(round((freq * static_cast<float>(step) *
		                                       static_cast<float>(s_TableSize)) /
		                                      sampleRate)) %
		               s_TableSize];
	}

 private:
	float m_Table[s_TableSize];
};

#endif  // WAVE_TABLE_H