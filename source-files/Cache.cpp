#include "Cache.h"
#include <cstdint>
#include <cstring>
#include <format>
#include <iostream>

CacheSet::CacheSet() {}

CacheSet::~CacheSet() {}

CacheLine *CacheSet::Find(uint32_t tag) {

  // find method needs to find CacheLine based on given tag

  for (uint8_t way = 0; way < CACHE_WAYS; way++) {

    if (lines[way].valid && lines[way].tag == tag) {

      return &lines[way];
    }
  }

  // if line not found
  return nullptr;
}

CacheLine *CacheSet::Replace(uint32_t tag, uint8_t *sourceData, ReplacementAlgorithm* algo) {

  for (uint8_t way = 0; way < CACHE_WAYS; way++) {

    if (!lines[way].valid) {

      lines[way].valid = true;
      lines[way].tag = tag;

      std::memcpy(lines[way].data.data(), sourceData, CACHE_LINE_SIZE);

      return &lines[way];
    }
  }

  // uint8_t victim = replacement.GetVictim();
  //
  // polymorphic replacement algo
  std::array<uint8_t, CACHE_WAYS> ages;
  for (uint8_t i = 0; i < CACHE_WAYS; i++) {
    ages[i] = lines[i].age;
  }
  uint8_t victim = algo->GetVictim(ages.data(), CACHE_WAYS);

  std::cout << std::format("[EVICTION] Evicting way {} (old tag: 0x{:x}, age: {}) to make room for new tag 0x{:x}\n",
                           victim, lines[victim].tag, lines[victim].age, tag);

  lines[victim].valid = true;
  lines[victim].tag = tag;

  std::memcpy(lines[victim].data.data(), sourceData, CACHE_LINE_SIZE);

  return &lines[victim];
}

// thsi below random  replacement policy is flawed because it randomly replaces
// any way in the set even if there is an empty way present and there is no need
// to evict one

// the above one takes care of this, it first checks wether is there any invalid
// way present i.e. empty, then replace that first otherwise randomly evict any
// one.
//
//  the crux of random replacement is that you evict one randomly when you must
//  evict one, not every time regardless.
//
//

// CacheLine *CacheSet::Replace(uint32_t tag, uint8_t *sourceData) {
//
//   // choose a victim line to replace
//   uint8_t victim = replacement.GetVictim();
//
//   // replacing that line means, setting valid bit to true, setting new tag
//   and
//   // copying new data from the source
//   lines[victim].valid = true;
//   lines[victim].tag = tag;
//
//   // copying data, i.e. 64 bytes from sourceData to data of the struct
//   CacheLine std::memcpy(lines[victim].data.data(), sourceData,
//   CACHE_LINE_SIZE);
//
//   return &lines[victim];
// }

void Cache::Initialize(MainMemory *memory, Policy policy) { 
  mainMemory = memory; 
  if (policy == Policy::LRU) {
    replacementPolicy = std::make_unique<LRUReplacement>();
  } else {
    replacementPolicy = std::make_unique<RandomReplacement>();
  }
}

uint32_t Cache::Read(uint32_t address) {

  AddressParts addressParts(address);

  // fidn the req. cache line
  CacheLine *line = sets[addressParts.setIndex].Find(addressParts.tag);

  // updating the cache access counter += 1
  statistics.cacheAccesses += 1;

  // Use helper method to increment ages and log (DRY principle)
  IncrementAges(addressParts.setIndex, true);

  if (line) { // cache hit

    // print a nice message
    std::string message = std::format(
        "reading from cache memory (addresss: 0x{:x}, set: {}, tag:{})",
        address, addressParts.setIndex, addressParts.tag);

    std::cout << message << std::endl;

    // update the hit counter only when the cache is hit
    statistics.cacheHits += 1;

    // reset the age of found line;
    line->age = 0;

    // reinterpret the memory as 32 bit integer
    return *reinterpret_cast<uint32_t *>(&line->data[addressParts.byteOffset]);

  } else { // cache miss

    // find the beginning of the cache line, as it is the  smallest block of
    // data here
    uint32_t lineStart = address & ~(CACHE_LINE_SIZE - 1);

    //  allocate the temp data buff to hold dta from memory.
    std::array<uint8_t, CACHE_LINE_SIZE> buffer;

    //  allocate the req. data from memory
    mainMemory->Read(lineStart, CACHE_LINE_SIZE, buffer.data());

    //  replace cache line from set
    CacheLine *newLine =
        sets[addressParts.setIndex].Replace(addressParts.tag, buffer.data(), replacementPolicy.get());
    newLine->age = 0;

    //  reinterpret the mem as 32 bit integer
    return *reinterpret_cast<uint32_t *>(
        &newLine->data[addressParts.byteOffset]);
  }
}
void Cache::Write(uint32_t address, uint32_t data) {

  AddressParts addressParts(address);

  // fine req. line in the cache
  CacheLine *line = sets[addressParts.setIndex].Find(addressParts.tag);

  // updating the cache access counter += 1
  statistics.cacheAccesses += 1;

  // Use helper method to increment ages and log (DRY principle)
  IncrementAges(addressParts.setIndex, false);

  if (line) { // cache hit

    // print a nice message
    std::string message = std::format(
        "writing to main memory (addresss: 0x{:x}, set: {}, tag:{})", address,
        addressParts.setIndex, addressParts.tag);

    std::cout << message << std::endl;

    // update the hit counter only when the cache is hit
    statistics.cacheHits += 1;

    // reset lru age;
    line->age = 0;

    // reinterpret the cache memory as a 32 bit integer and writes the data
    *reinterpret_cast<uint32_t *>(&line->data[addressParts.byteOffset]) = data;
  }
  // write through cache means immediately writes modified data to main memory
  mainMemory->Write(address, sizeof(uint32_t),
                    reinterpret_cast<uint8_t *>(&data));
}

CacheStatistics Cache::Getstatistis() const { return statistics; }

void Cache::ResetStatistics() {

  // reset all caceh statistics
  statistics.cacheAccesses = 0;
  statistics.cacheHits = 0;
}

void Cache::IncrementAges(uint8_t setIndex, bool isRead) {
  for (int i = 0; i < CACHE_WAYS; i++) {
    sets[setIndex].lines[i].age += 1;
  }

  std::cout << std::format("[DEBUG] {} Tick - Set {} Ages: W0:{} W1:{} W2:{} W3:{}\n", 
                           isRead ? "Read" : "Write",
                           setIndex, 
                           sets[setIndex].lines[0].age,
                           sets[setIndex].lines[1].age,
                           sets[setIndex].lines[2].age,
                           sets[setIndex].lines[3].age);
}
