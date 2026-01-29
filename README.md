# CHIP-8 Emulator

A CHIP-8 interpreter written in C++ using Raylib for graphics and audio.

## Features

- Accurate CPU emulation at 700 Hz
- 60 Hz timer system
- Sound support with beep tone
- 64x32 pixel display with 10x scaling
- Full 16-key keypad support

![alt text](image.png)

![alt text](image-1.png)

## Requirements

- C++11 or higher
- Raylib library (included in `raylib/` directory)
- Windows (MSVC/Visual Studio)

## Building

Open `Chip8.slnx` in Visual Studio and build the project.

## Usage

```bash
Chip8.exe <ROM_file>
```

Example:
```bash
Chip8.exe games/PONG.ch8
```

## Controls

The CHIP-8 keypad is mapped to your keyboard:

```
CHIP-8 Keypad       Keyboard
-------------       --------
1 2 3 C             1 2 3 4
4 5 6 D             Q W E R
7 8 9 E             A S D F
A 0 B F             Z X C V
```

Press **ESC** to exit the emulator.

## Resources

- [CHIP-8 ROMs](https://github.com/kripod/chip8-roms)
- [CHIP-8 Technical Reference](http://devernay.free.fr/hacks/chip8/C8TECH10.HTM)
