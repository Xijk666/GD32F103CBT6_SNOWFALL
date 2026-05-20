<h1 align="center">GD32F103CBT6 Snowfall</h1>

<p align="center">
  Snowfall animation firmware for a GD32F103CBT6 controller with an SSD1306 OLED display and MPU-6050 motion input.
</p>

<p align="center">
  <img alt="MCU GD32F103CBT6" src="https://img.shields.io/badge/MCU-GD32F103CBT6-0077B6?style=for-the-badge">
  <img alt="Board Custom PCB" src="https://img.shields.io/badge/BOARD-CUSTOM%20PCB-444444?style=for-the-badge">
  <img alt="IDE VisualGDB" src="https://img.shields.io/badge/IDE-VISUALGDB%20%2B%20VS-7B2CBF?style=for-the-badge">
  <img alt="Framework CMake GCC" src="https://img.shields.io/badge/BUILD-CMAKE%20%2B%20GCC-00A6A6?style=for-the-badge">
</p>

<p align="center">
  <img alt="OLED SSD1306" src="https://img.shields.io/badge/OLED-SSD1306%20128x64-0081FF?style=for-the-badge">
  <img alt="Display EP0096WTAN004A" src="https://img.shields.io/badge/DISPLAY-EP0096WTAN004A-00A6A6?style=for-the-badge">
  <img alt="I2C 400 kHz" src="https://img.shields.io/badge/I2C-PB10%20SCL%20%7C%20PB11%20SDA-FF8C00?style=for-the-badge">
  <img alt="Clock HXTAL 8 MHz" src="https://img.shields.io/badge/CLOCK-HXTAL%208MHz%20%2F%20108MHz-555555?style=for-the-badge">
</p>

<p align="center">
  <a href="#russian">Русский</a> |
  <a href="#english">English</a>
</p>

---

<h2 id="russian">Русский</h2>

Готовый проект прошивки для микроконтроллера **GD32F103CBT6**. На OLED-дисплее **EP0096WTAN004A / SSD1306 128x64** отображается анимация снегопада. Количество снежинок регулируется энкодером, а встряхивание через **MPU-6050** случайно меняет плотность снегопада.

### Возможности

- Анимация снегопада на SSD1306 OLED 128x64.
- Работа от внешнего кварцевого генератора **8 МГц**.
- Системная частота **108 МГц** через PLL: `HXTAL / 2 * 27`.
- Обновление анимации **200 Гц**.
- OLED по I2C на **400 кГц**.
- Поддержка энкодера и кнопки.
- Поддержка датчика движения MPU-6050.
- Проект готов для **VisualGDB**, **CMake**, **Ninja** и **arm-none-eabi-gcc**.

### Подключение

| Модуль | Подключение |
| --- | --- |
| OLED EP0096WTAN004A / SSD1306 | `I2C1`, `PB10 = SCL`, `PB11 = SDA`, адрес `0x3C` |
| MPU-6050 | `I2C1`, `PB10 = SCL`, `PB11 = SDA`, адрес `0x68` |
| Энкодер | `PA0 = TIMER1_CH0`, `PA1 = TIMER1_CH1` |
| Кнопка энкодера | `PA2`, замыкание на GND |
| Тактирование | внешний HXTAL 8 МГц |

Для линий `PB10` и `PB11` нужны подтягивающие резисторы I2C.

### Сборка в VisualGDB

Откройте файл `GD32F103CBT6_SNOWFALL.sln` в Visual Studio с установленным VisualGDB.

- Конфигурация: `Debug|VisualGDB`
- Сборка: CMake + Ninja
- Отладчик по умолчанию: J-Link over SWD
- Device string: `GD32F103CBT6`

Если используется GD-Link или ST-Link-совместимый программатор, поменяйте метод отладки в свойствах проекта VisualGDB.

### Сборка через PowerShell

```powershell
.\build.ps1
```

Готовые файлы прошивки:

- `build/GD32F103CBT6_SNOWFALL.elf`
- `build/GD32F103CBT6_SNOWFALL.hex`
- `build/GD32F103CBT6_SNOWFALL.bin`

### Прошивка

Прошивайте `build/GD32F103CBT6_SNOWFALL.hex` или `build/GD32F103CBT6_SNOWFALL.bin` через VisualGDB, GD-Link, ST-Link-совместимые утилиты, OpenOCD или другой программатор.

---

<h2 id="english">English</h2>

Ready-to-use firmware project for the **GD32F103CBT6** microcontroller. It renders a snowfall animation on an **EP0096WTAN004A / SSD1306 128x64** OLED display. A rotary encoder controls the snow density, and an **MPU-6050** shake event randomizes the snowfall amount.

### Features

- Snowfall animation on a 128x64 SSD1306 OLED.
- External **8 MHz HXTAL** clock source.
- **108 MHz** system clock via PLL: `HXTAL / 2 * 27`.
- **200 Hz** animation update timer.
- **400 kHz** OLED I2C bus.
- Rotary encoder and button support.
- MPU-6050 motion sensor support.
- Ready for **VisualGDB**, **CMake**, **Ninja**, and **arm-none-eabi-gcc**.

### Wiring

| Module | Connection |
| --- | --- |
| OLED EP0096WTAN004A / SSD1306 | `I2C1`, `PB10 = SCL`, `PB11 = SDA`, address `0x3C` |
| MPU-6050 | `I2C1`, `PB10 = SCL`, `PB11 = SDA`, address `0x68` |
| Encoder | `PA0 = TIMER1_CH0`, `PA1 = TIMER1_CH1` |
| Encoder button | `PA2`, active low to GND |
| Clock | external 8 MHz HXTAL |

I2C pull-up resistors are required on `PB10` and `PB11`.

### Build With VisualGDB

Open `GD32F103CBT6_SNOWFALL.sln` in Visual Studio with VisualGDB installed.

- Configuration: `Debug|VisualGDB`
- Backend: CMake + Ninja
- Default debugger: J-Link over SWD
- Device string: `GD32F103CBT6`

If you use GD-Link or ST-Link-compatible tooling, change the debug method in VisualGDB Project Properties.

### Build With PowerShell

```powershell
.\build.ps1
```

Firmware outputs:

- `build/GD32F103CBT6_SNOWFALL.elf`
- `build/GD32F103CBT6_SNOWFALL.hex`
- `build/GD32F103CBT6_SNOWFALL.bin`

### Flashing

Flash `build/GD32F103CBT6_SNOWFALL.hex` or `build/GD32F103CBT6_SNOWFALL.bin` using VisualGDB, GD-Link, ST-Link-compatible tools, OpenOCD, or your preferred programmer.
