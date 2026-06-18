#pragma once

#include "Cache.h"
#include "MainMemory.h"
#include <cstdint>

class MemorySystem {

public:
  MemorySystem(Policy policy = Policy::LRU);
  ~MemorySystem();

  uint32_t Read(uint32_t address);
  void Write(uint32_t address, uint32_t data);
  void PrintMainMemory();

  // statistics
  CacheStatistics GetCacheStatistics() const;
  void ResetStatistics();

private:
  MainMemory mainMemory;
  Cache cache;
};
