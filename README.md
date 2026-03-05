# YABCHIP8 — Yet Another Basic CHIP-8 Emulator

A CHIP-8 emulator written in C11, using SDL2 for rendering, audio, and input.

---

## Features

- Full classic CHIP-8 instruction set (35 opcodes)
- Classic CHIP-8 quirks support (VF reset, memory increment, clipping, shifting)
- 60 FPS rendering with 600 Hz CPU emulation (10 cycles/frame)
- Square wave audio (440 Hz) driven by the sound timer
- 640×320 window (64×32 native resolution × 10 scale factor)
- Keyboard mapped to the original CHIP-8 hex keypad layout

---

## Architecture

```
yabchip8/
├── main.c              # Entry point, main loop
├── CMakeLists.txt
├── includes/
│   ├── cpu.h           # CHIP-8 state and public API
│   ├── display.h       # SDL2 window/renderer/texture
│   ├── audio.h         # SDL2 audio device (square wave)
│   ├── keypad.h        # SDL2 keyboard input
│   └── disassembler.h  # ROM disassembler
└── src/
    ├── cpu.c           # CPU: fetch / decode / execute
    ├── display.c       # Rendering pipeline
    ├── audio.c         # Audio callback and playback
    ├── keypad.c        # Key mapping and event handling
    └── disassembler.c  # Disassembler implementation
```

### Main loop

```
Each frame (60 FPS):
  1. Handle SDL input events
  2. Execute 10 CPU cycles  (→ ~600 instructions/sec)
  3. Decrement delay and sound timers
  4. Update audio playback state
  5. Render display if draw flag is set
  6. Cap frame time to 16 ms
```

---

## Instruction Set

All 35 classic CHIP-8 opcodes are implemented:

| Opcode  | Mnemonic       | Description                                |
|---------|----------------|--------------------------------------------|
| `00E0`  | CLS            | Clear display                              |
| `00EE`  | RET            | Return from subroutine                     |
| `1nnn`  | JP addr        | Jump to address                            |
| `2nnn`  | CALL addr      | Call subroutine                            |
| `3xkk`  | SE Vx, byte    | Skip if Vx == byte                         |
| `4xkk`  | SNE Vx, byte   | Skip if Vx != byte                         |
| `5xy0`  | SE Vx, Vy      | Skip if Vx == Vy                           |
| `6xkk`  | LD Vx, byte    | Set Vx = byte                              |
| `7xkk`  | ADD Vx, byte   | Set Vx += byte                             |
| `8xy0`  | LD Vx, Vy      | Set Vx = Vy                                |
| `8xy1`  | OR Vx, Vy      | Set Vx \|= Vy                              |
| `8xy2`  | AND Vx, Vy     | Set Vx &= Vy                               |
| `8xy3`  | XOR Vx, Vy     | Set Vx ^= Vy                               |
| `8xy4`  | ADD Vx, Vy     | Set Vx += Vy, VF = carry                   |
| `8xy5`  | SUB Vx, Vy     | Set Vx -= Vy, VF = NOT borrow              |
| `8xy6`  | SHR Vx         | Set Vx = Vy >> 1, VF = shifted bit         |
| `8xy7`  | SUBN Vx, Vy    | Set Vx = Vy - Vx, VF = NOT borrow         |
| `8xyE`  | SHL Vx         | Set Vx = Vy << 1, VF = shifted bit         |
| `9xy0`  | SNE Vx, Vy     | Skip if Vx != Vy                           |
| `Annn`  | LD I, addr     | Set I = addr                               |
| `Bnnn`  | JP V0, addr    | Jump to addr + V0                          |
| `Cxkk`  | RND Vx, byte   | Set Vx = random byte AND byte              |
| `Dxyn`  | DRW Vx, Vy, n  | Draw n-byte sprite at (Vx, Vy), VF = collision |
| `Ex9E`  | SKP Vx         | Skip if key Vx is pressed                  |
| `ExA1`  | SKNP Vx        | Skip if key Vx is not pressed              |
| `Fx07`  | LD Vx, DT      | Set Vx = delay timer                       |
| `Fx0A`  | LD Vx, K       | Wait for key press, store in Vx            |
| `Fx15`  | LD DT, Vx      | Set delay timer = Vx                       |
| `Fx18`  | LD ST, Vx      | Set sound timer = Vx                       |
| `Fx1E`  | ADD I, Vx      | Set I += Vx                                |
| `Fx29`  | LD F, Vx       | Set I = address of sprite for digit Vx     |
| `Fx33`  | LD B, Vx       | Store BCD of Vx in memory at I, I+1, I+2  |
| `Fx55`  | LD [I], Vx     | Store V0–Vx in memory starting at I        |
| `Fx65`  | LD Vx, [I]     | Read V0–Vx from memory starting at I       |

---

## Quirks

This emulator targets **classic CHIP-8** behavior (not CHIP-48 or SUPER-CHIP):

| Quirk     | Behavior                                                              |
|-----------|-----------------------------------------------------------------------|
| VF reset  | Bitwise ops (`8xy1`, `8xy2`, `8xy3`) reset VF to 0                   |
| Memory    | `Fx55` / `Fx65` increment the I register by x+1 after execution      |
| Clipping  | Sprites are clipped at screen edges (not wrapped)                     |
| Shifting  | `8xy6` / `8xyE` operate on Vy and store the result in Vx             |
| Jumping   | `Bnnn` uses V0 as offset (classic behavior)                           |

---

## Keyboard Mapping

The CHIP-8 original hex keypad is mapped to a QWERTY keyboard as follows:

```
CHIP-8 Keypad        Keyboard
┌───┬───┬───┬───┐    ┌───┬───┬───┬───┐
│ 1 │ 2 │ 3 │ C │    │ 1 │ 2 │ 3 │ 4 │
├───┼───┼───┼───┤    ├───┼───┼───┼───┤
│ 4 │ 5 │ 6 │ D │    │ Q │ W │ E │ R │
├───┼───┼───┼───┤    ├───┼───┼───┼───┤
│ 7 │ 8 │ 9 │ E │    │ A │ S │ D │ F │
├───┼───┼───┼───┤    ├───┼───┼───┼───┤
│ A │ 0 │ B │ F │    │ Z │ X │ C │ V │
└───┴───┴───┴───┘    └───┴───┴───┴───┘
```

Press `Escape` to quit.

---

## Dependencies

- [SDL2](https://www.libsdl.org/) — display, audio, and input
- CMake 3.28+
- A C11-compatible compiler (GCC, Clang, MSVC)

---

## Building

```bash
# Clone the repository
git clone https://github.com/yraies/yabchip8.git
cd yabchip8

# Configure and build
cmake -B build
cmake --build build

# The binary is at build/yabchip8
```

---

## Usage

```bash
./yabchip8 <path/to/rom.ch8>
```

Example:

```bash
./yabchip8 roms/tests/2-ibm-logo.ch8
```

---

## Test ROMs

The `roms/tests/` directory includes test ROMs from [Timendus's CHIP-8 test suite](https://github.com/Timendus/chip8-test-suite):

| File                  | Tests                                |
|-----------------------|--------------------------------------|
| `1-chip8-logo.ch8`    | Verifies basic display               |
| `2-ibm-logo.ch8`      | IBM logo rendering                   |
| `3-corax+.ch8`        | Arithmetic and logic opcodes         |
| `4-flags.ch8`         | VF flag behavior                     |
| `5-quirks.ch8`        | Classic CHIP-8 quirks                |
| `6-keypad.ch8`        | Keypad input handling                |
| `7-beep.ch8`          | Sound timer and audio output         |

---

## Technical Specifications

| Property           | Value                          |
|--------------------|--------------------------------|
| Memory             | 4096 bytes                     |
| Registers          | 16 × 8-bit (V0–VF)             |
| Index register     | 16-bit (I)                     |
| Program counter    | 16-bit, starts at `0x200`      |
| Stack              | 16 levels                      |
| Display            | 64×32 pixels (monochrome)      |
| Window size        | 640×320 (scale factor 10)      |
| CPU speed          | ~600 instructions/sec          |
| Frame rate         | 60 FPS                         |
| Timer frequency    | 60 Hz                          |
| Audio              | Square wave, 440 Hz, 44100 Hz sample rate |
| Fontset            | Built-in, loaded at `0x50`     |
| ROM start address  | `0x200`                        |

---

## License

This project is open source. Do whatever you want with it.
