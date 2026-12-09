#ifndef CONSTANTS_H
#define CONSTANTS_H

#include "wave_table.h"

namespace Constants {

/**
 * 
 */
static constexpr float F_PI = 3.14159265358979323846f;

/**
 * Static WaveTable instance constructed once.
 */
static WaveTable waveTable;

}  // namespace Constants

#endif  // CONSTANTS_H