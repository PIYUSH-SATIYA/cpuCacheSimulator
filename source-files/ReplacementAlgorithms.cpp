#include "ReplacementAlgorithms.h"
#include <cstdlib>

uint8_t RandomReplacement::GetVictim(const uint8_t* ages, uint8_t ways) const {
  return rand() % ways;
}

uint8_t LRUReplacement::GetVictim(const uint8_t* ages, uint8_t ways) const {
  int maxAge = -1;
  int oldest = 0;

  for (int i = 0; i < ways; i++) {
    if (maxAge < ages[i]) {
      maxAge = ages[i];
      oldest = i;
    }
  }

  return oldest;
}
