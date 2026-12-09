#include "wave_table.h"

#include <cmath>

#include "constants.h"

WaveTable::WaveTable() {
	for (int i = 0; i < s_TableSize; i++) {
		m_Table[i] = sinf(2 * Constants::F_PI * s_TableSize * i);
	}
}