#ifndef CHIP8_H
#define CHIP8_H

#include <cstdint>
#include <array>

class Chip8 {
public:
    // CHIP-8 system constants
    static const unsigned int VIDEO_WIDTH = 64;
    static const unsigned int VIDEO_HEIGHT = 32;
    static const unsigned int MEMORY_SIZE = 4096;
    static const unsigned int NUM_REGISTERS = 16;
    static const unsigned int STACK_LEVELS = 16;
    static const unsigned int NUM_KEYS = 16;
    static const unsigned int FONTSET_SIZE = 80;
    static const unsigned int START_ADDRESS = 0x200;

    Chip8();
    ~Chip8();

    void loadROM(const char* filename);
    void emulateCycle();
    void updateTimers();
    
    const std::array<uint32_t, VIDEO_WIDTH * VIDEO_HEIGHT>& getDisplay() const {
        return video;
    }
    
    uint8_t getSoundTimer() const {
        return soundTimer;
    }
    
    void setKey(uint8_t key, bool pressed);

private:
    // Registers
    std::array<uint8_t, NUM_REGISTERS> registers;  // V0-VF
    uint16_t indexRegister;                        // I register
    uint16_t programCounter;                       // PC
    
    // Memory
    std::array<uint8_t, MEMORY_SIZE> memory;
    
    // Stack
    std::array<uint16_t, STACK_LEVELS> stack;
    uint8_t stackPointer;
    
    // Timers
    uint8_t delayTimer;
    uint8_t soundTimer;
    
    // Display
    std::array<uint32_t, VIDEO_WIDTH * VIDEO_HEIGHT> video;
    
    // Input
    std::array<uint8_t, NUM_KEYS> keypad;
    
    // Current opcode
    uint16_t opcode;
    
    // Helper methods - Initialization
    void initialize();
    
    // Helper methods - Memory operations
    void loadFontset();
    
    // Helper methods - Instruction execution
    void executeInstruction();
    
    // Helper methods - Graphics
    void clearScreen();
    void drawSprite(uint8_t x, uint8_t y, uint8_t height);
};

#endif // CHIP8_H
