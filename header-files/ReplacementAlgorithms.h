#pragma once

#include <cstdint>

enum class Policy { RANDOM, LRU };

class ReplacementAlgorithm {
public:
  virtual ~ReplacementAlgorithm() = default;
  // Interface takes ages and ways. Random can ignore ages.
  virtual uint8_t GetVictim(const uint8_t* ages, uint8_t ways) const = 0;
};

class RandomReplacement : public ReplacementAlgorithm {
public:
  uint8_t GetVictim(const uint8_t* ages, uint8_t ways) const override;
};

class LRUReplacement : public ReplacementAlgorithm {
public:
  uint8_t GetVictim(const uint8_t* ages, uint8_t ways) const override;
};
