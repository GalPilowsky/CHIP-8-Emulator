# CHIP-8 Emulator

A from-scratch **CHIP-8** virtual machine and emulator written in **C99** with **SDL2**, compiled to **WebAssembly** via **Emscripten** so games run directly in the browser.

<h3 align="center"><a href="https://galpilowsky.github.io/CHIP-8-Emulator/">Play Live Demo</a></h3>

<p align="center">
  <img width="1418" height="758" alt="CHIP-8 Emulator Screenshot" src="https://github.com/user-attachments/assets/0a24e014-8fce-485f-84b3-1eca1aa05550" />
</p>

## Highlights

- **Full 35-opcode CHIP-8 CPU** implemented in pure C99 (`src/chip8.c`) with zero SDL2 dependency in the VM core
- **4 KB memory map** with built-in 80-byte hexadecimal font set (`0x050–0x09F`) and ROM loading at `0x200`
- **64×32 monochrome XOR display** with edge clipping, collision detection (`VF`), and pixel-scaled SDL2 rendering
- **60 Hz delay & sound timers**, 16-level call stack, and non-blocking `FX0A` input polling
- **Verified against Timendus's `chip8-test-suite`**: passes **Corax+ (v4.3)** and **Flags (v4.3)** (carry, borrow, shift, and `VF`-aliasing edge cases)
- **Browser demo** powered by Emscripten with preloaded public-domain ROMs (`--preload-file roms`) and a custom ROM-switcher shell

<p align="center">
  <img width="1050" height="629" alt="Test Suite Screenshot" src="https://github.com/user-attachments/assets/1b8f82bd-a6b6-45c8-998f-bfbfd6f13f54" />
</p>

## Controls

| Keyboard | CHIP-8 Hex Keypad |
| :---: | :---: |
| `1` `2` `3` `4` | `1` `2` `3` `C` |
| `Q` `W` `E` `R` | `4` `5` `6` `D` |
| `A` `S` `D` `F` | `7` `8` `9` `E` |
| `Z` `X` `C` `V` | `A` `0` `B` `F` |

Press **`Esc`** to quit on desktop. In the browser demo, click any game button below the canvas to reset and load a ROM.

## Build & Run

### Desktop (SDL2)

```bash
# macOS (Homebrew)
brew install sdl2

make
./chip-8_emulator roms/Pong2.ch8
