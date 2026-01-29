// Input.cpp - Keyboard input handling

#include "Chip8.h"

void Chip8::setKey(uint8_t key, bool pressed) {
    if (key < NUM_KEYS) {
        keypad[key] = pressed ? 1 : 0;
    }
}
