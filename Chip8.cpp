// Chip8.cpp - Main constructor and initialization

#include "Chip8.h"
#include <cstdlib>
#include <ctime>

Chip8::Chip8() {
    srand(static_cast<unsigned int>(time(NULL)));
    initialize();
}

Chip8::~Chip8() {
}

void Chip8::initialize() {
    programCounter = START_ADDRESS;
    opcode = 0;
    indexRegister = 0;
    stackPointer = 0;
    
    video.fill(0);
    stack.fill(0);
    registers.fill(0);
    memory.fill(0);
    keypad.fill(0);
    
    delayTimer = 0;
    soundTimer = 0;
    
    loadFontset();
}
