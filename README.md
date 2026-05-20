# GD32F103CBT6 Snowfall

Ready VisualGDB/CMake/GCC project for GD32F103CBT6.

## Hardware

- MCU: GD32F103CBT6, 128 KB Flash, 20 KB SRAM
- Clock source: external HXTAL quartz oscillator, 8 MHz
- System clock: 108 MHz via PLL from HXTAL/2 * 27
- OLED I2C speed: 400 kHz
- Snow render timer: 200 Hz
- OLED EP0096WTAN004A / SSD1306 128x64: I2C1, PB10=SCL, PB11=SDA, address `0x3C`
- MPU-6050: I2C1, PB10=SCL, PB11=SDA, address `0x68`
- Encoder: PA0=TIMER1_CH0, PA1=TIMER1_CH1, PA2=button to GND

PB10 and PB11 must have I2C pull-up resistors.

## Build On Windows

Run from this folder:

```powershell
.\build.ps1
```

The script searches for `arm-none-eabi-gcc.exe` in PATH and common install locations:

- `C:\SysGCC\arm-eabi\bin`
- `C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\14.3 rel1\bin`

Outputs:

- `build/GD32F103CBT6_SNOWFALL.elf`
- `build/GD32F103CBT6_SNOWFALL.hex`
- `build/GD32F103CBT6_SNOWFALL.bin`

## Build With VisualGDB

Open `GD32F103CBT6_SNOWFALL.sln` in Visual Studio with VisualGDB installed.

- Configuration: `Debug|VisualGDB`
- Build backend: CMake + Ninja
- Debugger: J-Link over SWD
- J-Link device string: `GD32F103CBT6`

VisualGDB will build in `build/VisualGDB/Debug` and flash the ELF through J-Link. If you use GD-Link/ST-Link instead of J-Link, change the debug method in VisualGDB Project Properties.

## Build With CMake

```powershell
cmake -S . -B build-cmake -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi.cmake
cmake --build build-cmake
```

## Flashing

Flash `build/GD32F103CBT6_SNOWFALL.hex` or `.bin` with GD-Link, ST-Link-compatible tooling, OpenOCD, VisualGDB, or your programmer's software.
