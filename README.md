# gmaster-mini

A standalone Libretro core for the **Hartung Game Master** handheld console (NEC uPD78C11 MCU + dual Epson SED1520 LCD controllers), built for the **Miyoo Mini / Miyoo Mini Plus** (ARM32 hard-float Linux / OnionOS).

## Features

- Full NEC uPD78C11 CPU core, dual SED1520 61x64 LCD emulation, and 1-bit filtered audio synthesis
- Save state support
- Selectable LCD color palettes (`Pea Green`, `Pocket B&W`, `Amber`, `Cyan`) via RetroArch Core Options
- Supports `.bin`, `.rom`, and `.zip` cartridge images

## Requirements

### BIOS
This core requires the official 4 KB Hartung Game Master internal ROM:
- **Filename:** `d78c11agf_e19.u1` (also accepted as `gmaster.bin` or `gmaster/d78c11agf_e19.u1`)
- **Size:** `4096` bytes
- **CRC32:** `05CC45E5`

## Compilation Environment

The build targets the Miyoo Mini / Miyoo Mini Plus SoC (SigmaStar SSD202D — ARM Cortex-A7 with NEON/VFPv4, hard-float ABI).

- **OS:** Linux (native Linux, WSL2, or Docker)
- **Compiler:** `arm-linux-gnueabihf-gcc` (ARM32 hard-float cross-compiler)
- **Optional utilities:** `file`, `readelf` (`binutils`, used at the end of `build.sh` to verify the output binary)

### Installing the Toolchain (Debian / Ubuntu / WSL2)

```bash
sudo apt update
sudo apt install -y gcc-arm-linux-gnueabihf binutils file
```

*(Alternatively, you can compile inside the official Miyoo Mini / OnionOS Docker toolchain container, which already provides `arm-linux-gnueabihf-gcc`.)*

## Build Instructions

1. Clone the repository and enter the project directory:
   ```bash
   git clone <your-repo-url>
   cd gmaster-mini
   ```

2. Make the build script executable and run it:
   ```bash
   chmod +x build.sh
   ./build.sh
   ```

3. On success, `gmaster_libretro.so` is generated in the project root alongside `gmaster_libretro.info`.

> **Note:** `build.sh` uses `-O0 -g3` by default for debugging. For a smaller, optimized release build, change `-O0 -g3` to `-O2` (or `-O3`) in `build.sh` before compiling.

## Project Structure

```text
.
├── build.sh                  # ARM32 hard-float cross-compilation script
├── gmaster_libretro.info     # Libretro core info metadata
├── include/                  # Public headers (CPU, LCD, bus, audio, libretro)
└── src/
    ├── core/                 # uPD78C11 CPU, SED1520 LCD, Game Master bus & audio filter
    └── frontend/             # Libretro frontend wrapper
```

## Installation on Miyoo Mini Plus

See [RELEASE_README.md](RELEASE_README.md) for instructions on installing `gmaster_libretro.so`, `gmaster_libretro.info`, BIOS, ROMs, and adding Hartung Game Master to the Miyoo Mini Plus main UI.

## License

GPLv2 (see `gmaster_libretro.info` and source file headers).
