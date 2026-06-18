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
#include <format>
#include <iostream>

MemorySystem::MemorySystem(Policy policy) { cache.Initialize(&mainMemory, policy); }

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
  std::cout << "=========================================\n";
  std::cout << "      CACHE SIMULATOR DEMONSTRATION      \n";
  std::cout << "=========================================\n\n";

  std::cout << "Select Replacement Policy:\n";
  std::cout << "1. LRU\n";
  std::cout << "2. Random\n";
  std::cout << "Choice: ";
  
  int choice;
  std::cin >> choice;
  
  Policy policy = (choice == 2) ? Policy::RANDOM : Policy::LRU;
  std::cout << "\n>>> Using " << ((policy == Policy::RANDOM) ? "Random" : "LRU") << " replacement policy.\n\n";

  MemorySystem memory(policy);

  std::cout << "--- SCENARIO 1: Basic Read/Write & Cache Hits ---\n";
  std::cout << "1. Reading from 0x20 (causes a Cache Miss & Memory Fetch):\n";
  memory.Read(0x20);

  std::cout << "\n2. Writing to 0x20 (causes a Write-Through & Cache Hit):\n";
  memory.Write(0x20, 0xDEADBEEF);

  std::cout << "\n3. Reading from 0x20 again (causes a Cache Hit):\n";
  uint32_t val = memory.Read(0x20);
  std::cout << std::format("   Returned Value: 0x{:X}\n", val);
  
  std::cout << "\n--- SCENARIO 2: Eviction Behavior ---\n";
  std::cout << "Filling up Set 0 (which has 4 ways) with 4 distinct memory blocks:\n";
  memory.Read(0x1000); // Tag 0x1, Set 0
  memory.Read(0x2000); // Tag 0x2, Set 0
  memory.Read(0x3000); // Tag 0x3, Set 0
  memory.Read(0x4000); // Tag 0x4, Set 0

  std::cout << "\nSet 0 is now full. Let's read Tag 0x1 (address 0x1000) again.\n";
  std::cout << "This results in a cache hit, making it the MOST recently used.\n";
  memory.Read(0x1000); 

  std::cout << "\nNow reading a 5th block (0x5000) mapping to Set 0. This forces an eviction!\n";
  std::cout << "-> If LRU: It MUST evict Tag 0x2 (Way 1) because Tag 0x1 was just used.\n";
  std::cout << "-> If Random: It could evict any of the 4 ways.\n";
  memory.Read(0x5000); 

  std::cout << "\n--- SCENARIO 3: Cache Statistics ---\n";
  CacheStatistics stats = memory.GetCacheStatistics();
  std::cout << std::format("Total Accesses: {}\n", stats.cacheAccesses);
  std::cout << std::format("Total Hits: {}\n", stats.cacheHits);
  std::cout << std::format("Hit Rate: {:.2f}%\n", stats.GetHitRate() * 100.0f);

  return 0;
}
