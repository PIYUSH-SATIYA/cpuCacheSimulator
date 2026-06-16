#pragma once

#include <cstdint>

class RandomReplacement{
public:
  void SetWays(uint8_t noOfWays);
  uint8_t GetVictim() const;

private:
  uint8_t ways = 0;   // no of ways in the set
};
