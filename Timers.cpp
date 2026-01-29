// Timers.cpp - Delay and sound timer operations

#include "Chip8.h"

void Chip8::updateTimers() {
    if (delayTimer > 0) {
        --delayTimer;
    }
    
    if (soundTimer > 0) {
        --soundTimer;
    }
}
