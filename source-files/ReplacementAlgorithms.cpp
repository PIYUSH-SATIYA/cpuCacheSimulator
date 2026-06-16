#include "ReplacementAlgorithms.h"

#include <cstdint>
#include <cstdlib>
#include <ctime>
#include <random>

void RandomReplacement::SetWays(uint8_t noOfWays) { ways = noOfWays; }

uint8_t RandomReplacement::GetVictim() const { return rand() % ways; }
