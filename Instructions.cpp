// Instructions.cpp - Opcode execution and instruction processing

#include "Chip8.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

void Chip8::emulateCycle() {
    opcode = memory[programCounter] << 8 | memory[programCounter + 1];
    
    programCounter += 2;
    
    executeInstruction();
}

void Chip8::executeInstruction() {
    uint8_t x = (opcode & 0x0F00) >> 8;
    uint8_t y = (opcode & 0x00F0) >> 4;
    uint8_t n = opcode & 0x000F;
    uint8_t nn = opcode & 0x00FF;
    uint16_t nnn = opcode & 0x0FFF;
    
    switch (opcode & 0xF000) {
        case 0x0000:
            switch (opcode & 0x00FF) {
                case 0x00E0:  // 00E0: Clear screen
                    clearScreen();
                    break;
                    
                case 0x00EE:  // 00EE: Return from subroutine
                    --stackPointer;
                    programCounter = stack[stackPointer];
                    break;
                    
                default:
                    // 0NNN: Call RCA 1802 program (ignored by modern interpreters)
                    break;
            }
            break;
            
        case 0x1000:  // 1NNN: Jump to address NNN
            programCounter = nnn;
            break;
            
        case 0x2000:  // 2NNN: Call subroutine at NNN
            stack[stackPointer] = programCounter;
            ++stackPointer;
            programCounter = nnn;
            break;
            
        case 0x3000:  // 3XNN: Skip next instruction if VX == NN
            if (registers[x] == nn) {
                programCounter += 2;
            }
            break;
            
        case 0x4000:  // 4XNN: Skip next instruction if VX != NN
            if (registers[x] != nn) {
                programCounter += 2;
            }
            break;
            
        case 0x5000:  // 5XY0: Skip next instruction if VX == VY
            if (registers[x] == registers[y]) {
                programCounter += 2;
            }
            break;
            
        case 0x6000:  // 6XNN: Set VX = NN
            registers[x] = nn;
            break;
            
        case 0x7000:  // 7XNN: Add NN to VX
            registers[x] += nn;
            break;
            
        case 0x8000:
            switch (opcode & 0x000F) {
                case 0x0000:  // 8XY0: Set VX = VY
                    registers[x] = registers[y];
                    break;
                    
                case 0x0001:  // 8XY1: Set VX = VX OR VY
                    registers[x] |= registers[y];
                    break;
                    
                case 0x0002:  // 8XY2: Set VX = VX AND VY
                    registers[x] &= registers[y];
                    break;
                    
                case 0x0003:  // 8XY3: Set VX = VX XOR VY
                    registers[x] ^= registers[y];
                    break;
                    
                case 0x0004:  // 8XY4: Add VY to VX, VF = carry
                    {
                        uint16_t sum = registers[x] + registers[y];
                        registers[0xF] = (sum > 0xFF) ? 1 : 0;
                        registers[x] = sum & 0xFF;
                    }
                    break;
                    
                case 0x0005:  // 8XY5: Subtract VY from VX, VF = NOT borrow
                    registers[0xF] = (registers[x] > registers[y]) ? 1 : 0;
                    registers[x] -= registers[y];
                    break;
                    
                case 0x0006:  // 8XY6: Shift VX right by 1, VF = shifted bit
                    registers[0xF] = registers[x] & 0x1;
                    registers[x] >>= 1;
                    break;
                    
                case 0x0007:  // 8XY7: Set VX = VY - VX, VF = NOT borrow
                    registers[0xF] = (registers[y] > registers[x]) ? 1 : 0;
                    registers[x] = registers[y] - registers[x];
                    break;
                    
                case 0x000E:  // 8XYE: Shift VX left by 1, VF = shifted bit
                    registers[0xF] = (registers[x] & 0x80) >> 7;
                    registers[x] <<= 1;
                    break;
                    
                default:
                    std::cerr << "Unknown opcode: 0x" << std::hex << opcode << std::endl;
                    break;
            }
            break;
            
        case 0x9000:  // 9XY0: Skip next instruction if VX != VY
            if (registers[x] != registers[y]) {
                programCounter += 2;
            }
            break;
            
        case 0xA000:  // ANNN: Set I = NNN
            indexRegister = nnn;
            break;
            
        case 0xB000:  // BNNN: Jump to address NNN + V0
            programCounter = nnn + registers[0];
            break;
            
        case 0xC000:  // CXNN: Set VX = random byte AND NN
            registers[x] = (rand() % 256) & nn;
            break;
            
        case 0xD000:  // DXYN: Draw sprite at (VX, VY), height N
            drawSprite(x, y, n);
            break;
            
        case 0xE000:
            switch (opcode & 0x00FF) {
                case 0x009E:  // EX9E: Skip next instruction if key VX pressed
                    if (registers[x] < NUM_KEYS && keypad[registers[x]]) {
                        programCounter += 2;
                    }
                    break;
                    
                case 0x00A1:  // EXA1: Skip next instruction if key VX not pressed
                    if (registers[x] < NUM_KEYS && !keypad[registers[x]]) {
                        programCounter += 2;
                    }
                    break;
                    
                default:
                    std::cerr << "Unknown opcode: 0x" << std::hex << opcode << std::endl;
                    break;
            }
            break;
            
        case 0xF000:
            switch (opcode & 0x00FF) {
                case 0x0007:  // FX07: Set VX = delay timer
                    registers[x] = delayTimer;
                    break;
                    
                case 0x000A:  // FX0A: Wait for key press, store key in VX
                    {
                        bool keyPressed = false;
                        for (uint8_t i = 0; i < NUM_KEYS; ++i) {
                            if (keypad[i]) {
                                registers[x] = i;
                                keyPressed = true;
                                break;
                            }
                        }
                        if (!keyPressed) {
                            programCounter -= 2;
                        }
                    }
                    break;
                    
                case 0x0015:  // FX15: Set delay timer = VX
                    delayTimer = registers[x];
                    break;
                    
                case 0x0018:  // FX18: Set sound timer = VX
                    soundTimer = registers[x];
                    break;
                    
                case 0x001E:  // FX1E: Add VX to I
                    indexRegister += registers[x];
                    break;
                    
                case 0x0029:  // FX29: Set I = location of sprite for digit VX
                    indexRegister = 0x50 + (registers[x] * 5);
                    break;
                    
                case 0x0033:  // FX33: Store BCD representation of VX at I, I+1, I+2
                    if (indexRegister + 2 < MEMORY_SIZE) {
                        memory[indexRegister] = registers[x] / 100;
                        memory[indexRegister + 1] = (registers[x] / 10) % 10;
                        memory[indexRegister + 2] = registers[x] % 10;
                    }
                    break;
                    
                case 0x0055:  // FX55: Store V0 through VX in memory starting at I
                    for (uint8_t i = 0; i <= x; ++i) {
                        if (indexRegister + i < MEMORY_SIZE) {
                            memory[indexRegister + i] = registers[i];
                        }
                    }
                    break;
                    
                case 0x0065:  // FX65: Load V0 through VX from memory starting at I
                    for (uint8_t i = 0; i <= x; ++i) {
                        if (indexRegister + i < MEMORY_SIZE) {
                            registers[i] = memory[indexRegister + i];
                        }
                    }
                    break;
                    
                default:
                    std::cerr << "Unknown opcode: 0x" << std::hex << opcode << std::endl;
                    break;
            }
            break;
            
        default:
            std::cerr << "Unknown opcode: 0x" << std::hex << opcode << std::endl;
            break;
    }
}
