// Memory.cpp - Memory operations (ROM loading, font loading)

#include "Chip8.h"
#include <fstream>
#include <iostream>

// Built-in font sprites for 0-F (each character is 5 bytes)
const uint8_t FONTSET[80] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

void Chip8::loadFontset() {
    for (unsigned int i = 0; i < FONTSET_SIZE; ++i) {
        memory[0x50 + i] = FONTSET[i];
    }
}

void Chip8::loadROM(const char* filename) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    
    if (!file.is_open()) {
        std::cerr << "Failed to open ROM file: " << filename << std::endl;
        return;
    }
    
    std::streampos size = file.tellg();
    file.seekg(0, std::ios::beg);
    
    if (size > (MEMORY_SIZE - START_ADDRESS)) {
        std::cerr << "ROM file too large to fit in memory!" << std::endl;
        return;
    }
    
    file.read(reinterpret_cast<char*>(&memory[START_ADDRESS]), size);
    file.close();
    
    std::cout << "Loaded ROM: " << filename << " (" << size << " bytes)" << std::endl;
}
