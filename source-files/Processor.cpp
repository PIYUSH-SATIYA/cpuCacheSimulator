/*
 *
 * the processor.cpp is the abstraction of the system as the processros direcly
 * no access cache and memory. they have such abstractions.
 *
 * */

#include "Processor.h"
#include "Cache.h"
#include "MainMemory.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <format>
#include <iostream>
#include <iterator>
#include <string>

MemorySystem::MemorySystem() { cache.Initialize(&mainMemory); }

MemorySystem::~MemorySystem() {};

uint32_t MemorySystem::Read(uint32_t address) { return cache.Read(address); }

void MemorySystem::Write(uint32_t address, uint32_t data) {
  cache.Write(address, data);
}

void MemorySystem::PrintMainMemory() { mainMemory.print(); }

CacheStatistics MemorySystem::GetCacheStatistics() const {
  return cache.Getstatistis();
}

void MemorySystem::ResetStatistics() { cache.ResetStatistics(); }

int main() {
  MemorySystem memory;

  // Tests for cache statistics

  // 1. random write (initially fill memory)

  for (uint32_t writeCommand = 0; writeCommand < 128; writeCommand++) {
    memory.Write(rand() % 0x4000, rand() % 0xFFFFFFFF);
  }

  // 2. sequential read cycles

  for (uint8_t cycle = 0; cycle < 4; cycle++) {
    memory.ResetStatistics();

    for (uint32_t readCommand = 0; readCommand < 128; readCommand++) {
      memory.Read(readCommand * 4);
    }

    std::cout << std::format("cache hit rate: {}% (sequential read {})",
                             memory.GetCacheStatistics().GetHitRate() * 100,
                             cycle)
              << std::endl;
  }

  // 3. random read cycles

  for (uint8_t cycle = 0; cycle < 4; cycle++) {
    memory.ResetStatistics();

    for (uint32_t readCommand = 0; readCommand < 128; readCommand++) {
      memory.Read(0x1000 + rand() % 0x2000);
    }

    std::cout << std::format("cache hit rate: {}% (sequentiacrl read {})",
                             memory.GetCacheStatistics().GetHitRate() * 100,
                             cycle)
              << std::endl;
  }

  // // randomizing really
  //
  // // std::srand(time(nullptr));
  //
  // // print a slice of the main memory
  // memory.PrintMainMemory();
  //
  // // expected read from memory at addr 0x00 (64 bytes)
  // uint32_t data1 = memory.Read(0x20);
  // std::cout << std::format("value 0x {:x}", data1) << std::endl;
  //
  // // expected: read from cache address 0x20 the value 0x00
  // data1 = memory.Read(0x20);
  // std::cout << std::format("value: 0x{:x}", data1);
  //
  // // any wrting in memory will also be updated in cache as it is write
  // through
  // // cache
  // memory.Write(0x20, 0x6139);
  //
  // // now reading that same cache will be done from caceh
  // uint32_t data2 = memory.Read(0x20);
  // std::cout << std::format("value 0x{:x}", data2) << std::endl;
  //
  // // now wrting at few different addresses and checking which one is
  // remaining memory.Write(0x10, 0x12345678); memory.Write(0x10, 0x77777777);
  // memory.Write(0x10, 0x23423433);
  //
  // uint32_t data3 = memory.Read(0x10);
  // std::cout << std::format("value: 0x{:x}", data3) << std::endl;
  //
  // std::cout << std::endl;
  // std::cout << std::endl;
  // std::cout << std::endl;
  //
  // // cache trashing
  // for (uint8_t i = 0; i < 4; i++) {
  //   memory.Read(0x0040);
  //   memory.Read(0x1040);
  //   memory.Read(0x2040);
  //   memory.Read(0x3040);
  //   memory.Read(0x4040);
  // }

  std::cout << "printing main memory again after changes" << std::endl;
  memory.PrintMainMemory();

  // system("PAUSE");

  return 0;
}
