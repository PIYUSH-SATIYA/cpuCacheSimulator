#pragma once
#include <array>
#include <cstdint>
#include <memory>

const uint32_t MAIN_MEMORY_SIZE = 4 * 1024 * 1024; // MAIN MEMORY in BYTES

class MainMemory {
public:
  MainMemory();
  ~MainMemory();

  void Read(uint32_t startAddress, uint8_t size, uint8_t *destination);
  void Write(uint32_t startAddress, uint8_t size, uint8_t *source);
  void print();

private:
  std::unique_ptr<std::array<uint8_t, MAIN_MEMORY_SIZE>> memory;
};
