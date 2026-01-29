// main.cpp - CHIP-8 Emulator with proper CPU timing

#include "raylib.h"
#include "Chip8.h"
#include <iostream>
#include <chrono>
#include <cstdlib>

int main(int argc, char* argv[]) {
    // Check for ROM argument
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <ROM file>" << std::endl;
        return 1;
    }

    // Create CHIP-8 instance
    Chip8 chip8;

    // Load ROM
    chip8.loadROM(argv[1]);
    std::cout << "ROM loaded: " << argv[1] << std::endl;

    // CPU clock speed: 700 Hz (standard for CHIP-8)
    const int clockSpeedHz = 700;

    // Display settings
    const int SCALE = 10;
    const int SCREEN_WIDTH = Chip8::VIDEO_WIDTH * SCALE;   // 64 * 10 = 640
    const int SCREEN_HEIGHT = Chip8::VIDEO_HEIGHT * SCALE; // 32 * 10 = 320

    // Initialize Raylib window
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "CHIP-8 Emulator");
    SetTargetFPS(60);
    
    // Initialize audio device
    InitAudioDevice();
    
    // Generate a simple beep sound (square wave at 440Hz)
    Wave wave = {0};
    wave.frameCount = 4800;  // 0.1 seconds at 48000 Hz
    wave.sampleRate = 48000;
    wave.sampleSize = 16;
    wave.channels = 1;
    
    // Allocate and fill the wave data
    short* data = (short*)malloc(wave.frameCount * sizeof(short));
    if (data == NULL) {
        std::cerr << "Failed to allocate memory for sound wave" << std::endl;
        CloseAudioDevice();
        CloseWindow();
        return 1;
    }
    
    for (unsigned int i = 0; i < wave.frameCount; i++) {
        // Generate square wave at 440Hz
        data[i] = (i / (48000 / 440 / 2) % 2) ? 10000 : -10000;
    }
    wave.data = data;
    
    // Convert wave to sound
    Sound beepSound = LoadSoundFromWave(wave);
    SetSoundVolume(beepSound, 0.3f);  // 30% volume
    
    // Free the temporary wave data 
    free(data);
    
    bool soundPlaying = false;

    // Keyboard mapping: Maps keyboard keys to CHIP-8 keypad (0x0 to 0xF)
    const int keyMap[16] = {
        KEY_X,     // 0
        KEY_ONE,   // 1
        KEY_TWO,   // 2
        KEY_THREE, // 3
        KEY_Q,     // 4
        KEY_W,     // 5
        KEY_E,     // 6
        KEY_A,     // 7
        KEY_S,     // 8
        KEY_D,     // 9
        KEY_Z,     // A
        KEY_C,     // B
        KEY_FOUR,  // C
        KEY_R,     // D
        KEY_F,     // E
        KEY_V      // F
    };

    // Timing system for accurate CPU emulation
    using clock = std::chrono::high_resolution_clock;
    auto lastTime = clock::now();
    auto lastTimerUpdate = clock::now();
    double cycleAccumulator = 0.0;
    
    // Calculate how much time should pass per CPU cycle (in seconds)
    const double cycleTime = 1.0 / clockSpeedHz;
    
    // Timer update rate: 60 Hz
    const double timerUpdateInterval = 1.0 / 60.0;

    std::cout << "Emulator running at 700 Hz. Press ESC to exit." << std::endl;
    
    // Main loop
    while (!WindowShouldClose()) {
        // Calculate delta time
        auto currentTime = clock::now();
        std::chrono::duration<double> deltaTime = currentTime - lastTime;
        lastTime = currentTime;
        
        // Handle keyboard input
        for (int i = 0; i < 16; ++i) {
            if (IsKeyDown(keyMap[i])) {
                chip8.setKey(i, true);
            } else {
                chip8.setKey(i, false);
            }
        }
        
        // Accumulate time for CPU cycles
        cycleAccumulator += deltaTime.count();
        
        // Execute CPU cycles based on accumulated time
        int cyclesThisFrame = 0;
        while (cycleAccumulator >= cycleTime) {
            chip8.emulateCycle();
            cycleAccumulator -= cycleTime;
            cyclesThisFrame++;
            
            if (cyclesThisFrame >= 100) {
                cycleAccumulator = 0.0;
                break;
            }
        }
        
        // Update timers at 60Hz
        std::chrono::duration<double> timeSinceTimerUpdate = currentTime - lastTimerUpdate;
        if (timeSinceTimerUpdate.count() >= timerUpdateInterval) {
            chip8.updateTimers();
            lastTimerUpdate = currentTime;
        }
        
        // Handle sound timer
        if (chip8.getSoundTimer() > 0) {
            if (!soundPlaying) {
                PlaySound(beepSound);
                soundPlaying = true;
            }
        } else {
            if (soundPlaying) {
                StopSound(beepSound);
                soundPlaying = false;
            }
        }

        // Start drawing
        BeginDrawing();
        ClearBackground(BLACK);

        // CHIP-8 display
        const auto& display = chip8.getDisplay();
        for (int y = 0; y < Chip8::VIDEO_HEIGHT; ++y) {
            for (int x = 0; x < Chip8::VIDEO_WIDTH; ++x) {
                if (display[y * Chip8::VIDEO_WIDTH + x]) {
                    DrawRectangle(x * SCALE, y * SCALE, SCALE, SCALE, WHITE);
                }
            }
        }

        EndDrawing();
    }

    // Cleanup
    UnloadSound(beepSound);
    CloseAudioDevice();
    CloseWindow();

    return 0;
}


