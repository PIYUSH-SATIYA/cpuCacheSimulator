#pragma once

#include "MainMemory.h"
#include "ReplacementAlgorithms.h"
#include <array>
#include <cmath> // for float_t
#include <cstdint>

const uint8_t MEMORY_ADDRESS_SIZE = 32; // 32 bits system
const uint8_t CACHE_LINE_SIZE = 64;     // 64 BYTES not bits in a cache line
const uint32_t CACHE_SETS = 64;         // CACHE with 64 sets
const uint8_t CACHE_WAYS = 4;           // 4 way set associative cache

// address part breakdown in cache
const uint8_t CACHE_LINE_BYTE_OFFSET_SIZE =
    6; // 64 bytes of a LINE, as we bring nearby bytes too when fetching a
       // specific req. byte from memory, called special locality.
const uint8_t CACHE_LINE_SET_INDEX_SIZE = 6; // 64 SETS
const uint8_t CACHE_LINE_TAG_SIZE = 20;      // REMAINING 20 BITS TAG
//
/* ------------------------------------------- */
/* ------------------ layout ----------------- */

/*            Ways
          0    1    2    3
       +----+----+----+----+
Set 0  | CL | CL | CL | CL |
       +----+----+----+----+

Set 1  | CL | CL | CL | CL |
       +----+----+----+----+

...

Set63  | CL | CL | CL | CL |
       +----+----+----+----+

       CL = cache line

*/

// data structures
struct CacheLine {
  uint32_t tag = 0;
  std::array<uint8_t, CACHE_LINE_SIZE> data;
  bool valid = false;
};

struct AddressParts {
  uint32_t tag;
  uint8_t setIndex;
  uint8_t byteOffset;

  AddressParts(uint32_t address) {
    byteOffset = address & (CACHE_LINE_SIZE - 1);
    setIndex = (address >> CACHE_LINE_SET_INDEX_SIZE) &
               ((1 << CACHE_LINE_SET_INDEX_SIZE) - 1);
    tag = address >> (CACHE_LINE_BYTE_OFFSET_SIZE + CACHE_LINE_SET_INDEX_SIZE);
  }
};

// for measurement of various cache operations like hit-miss rates etc.
struct CacheStatistics {
  uint32_t cacheAccesses; // number of times the cache was accessed
  uint32_t cacheHits;     // number of cache hits

  float_t GetHitRate() {
    return (static_cast<float_t>(cacheHits) / cacheAccesses);
  }
};

class CacheSet {
public:
  CacheSet();
  ~CacheSet();

  CacheLine *Find(uint32_t tag); // finds the set based on the tag
  CacheLine *Replace(uint32_t tag,
                     uint8_t *sourceData); // replaces and write new cache line.

private:
  std::array<CacheLine, CACHE_WAYS> lines;
  RandomReplacement
      replacement; // this doesn't need to be in cache set class necessarily as
                   // we are using random replacement currently which doesn't
                   // store any info. about cache set. however if in future we
                   // switches to use something like lru which do concern about
                   // cache set we will have to put it here.
};

class Cache {
public:
  void Initialize(MainMemory *memory);
  uint32_t Read(uint32_t address);
  void Write(uint32_t address, uint32_t data);

  CacheStatistics Getstatistis() const;
  void ResetStatistics();
  // updating the cache access counter += 1

private:
  std::array<CacheSet, CACHE_SETS> sets; // cache is array of cache sets
  MainMemory
      *mainMemory; // pointer to main memory acting as a link between the two.
  CacheStatistics
      statistics; // instance of CacheStatistics struct as a private member
};
