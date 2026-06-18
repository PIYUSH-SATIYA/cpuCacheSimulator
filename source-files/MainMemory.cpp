#include "MainMemory.h"
#include <array>
#include <cstdint>
#include <cstring>
#include <format>
#include <iostream>
#include <memory>
#include <string>

MainMemory::MainMemory() {

  // allocate memory region on heap
  memory = std::make_unique<std::array<uint8_t, MAIN_MEMORY_SIZE>>();

  // fill main memory with zeroes
  memory.get()->fill(0x00);
}

MainMemory::~MainMemory() {}

void MainMemory::Read(uint32_t startAddress, uint8_t size,
                      uint8_t *destination) {

  // print a nice message
  std::string message =
      std::format("reading from main memory (addresss: 0x{:x})", startAddress);

  std::cout << message << std::endl;

  // read the req. amt of memory and copy to dest.
  std::memcpy(destination, &memory.get()->at(startAddress), size);
}

void MainMemory::Write(uint32_t startAddress, uint8_t size, uint8_t *source) {

  // print a nice message
  std::string message =
      std::format("writing to main memory (addresss: 0x{:x})", startAddress);

  std::cout << message << std::endl;

  // write data into memory from the source.
  std::memcpy(&memory.get()->at(startAddress), source, size);
}

void MainMemory::print() {
  // print a slice of memory for debugging
  uint32_t ROWS = 24;
  uint8_t COLS = 12;

  for (uint32_t row = 0; row < ROWS; row++) {
    for (uint8_t col = 0; col < COLS; col++) {
      std::string value =
          std::format("0x{:x}\t", memory.get()->at(row * COLS + col));
      std::cout << value;
    }
    std::cout << std::endl;
  }
  std::cout << std::endl;

  for (uint32_t dash = 0; dash < 80; dash++) {
    std::cout << "-";
  }
  std::cout << std::endl;
}
