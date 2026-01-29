// Graphics.cpp - Display and graphics operations

#include "Chip8.h"

void Chip8::clearScreen() {
    video.fill(0);
}

void Chip8::drawSprite(uint8_t x, uint8_t y, uint8_t height) {
    // Ensure valid register indices
    if (x >= NUM_REGISTERS || y >= NUM_REGISTERS) {
        return;
    }
    
    uint8_t xPos = registers[x] % VIDEO_WIDTH;
    uint8_t yPos = registers[y] % VIDEO_HEIGHT;
    
    registers[0xF] = 0;
    
    for (unsigned int row = 0; row < height; ++row) {
        unsigned int pixelY = yPos + row;
        
        // Clip sprite if it goes off bottom of screen
        if (pixelY >= VIDEO_HEIGHT) {
            break;
        }
        
        // Ensure memory access is within bounds
        unsigned int memIndex = indexRegister + row;
        if (memIndex >= MEMORY_SIZE) {
            break;
        }
        
        uint8_t spriteByte = memory[memIndex];
        
        for (unsigned int col = 0; col < 8; ++col) {
            unsigned int pixelX = xPos + col;
            
            // Clip sprite if it goes off right edge of screen
            if (pixelX >= VIDEO_WIDTH) {
                break;
            }
            
            uint8_t spritePixel = spriteByte & (0x80 >> col);
            uint32_t* screenPixel = &video[pixelY * VIDEO_WIDTH + pixelX];
            
            if (spritePixel) {
                if (*screenPixel == 0xFFFFFFFF) {
                    registers[0xF] = 1;
                }
                *screenPixel ^= 0xFFFFFFFF;
            }
        }
    }
}
