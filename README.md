# ATmega32 Number System Converter

A DEC / HEX / BIN converter for the ATmega32, written in Embedded C with my own layered drivers (DIO, LCD, keypad) and no external libraries. The number is typed on a 4x4 keypad and the result is shown on a 16x2 LCD.

![Running on the real board](docs/hardware.jpeg)

## Features

- Six conversions: DEC → HEX, DEC → BIN, HEX → DEC, HEX → BIN, BIN → DEC, BIN → HEX
- 8-bit values (0 to 255, `00` to `FF`, up to 8 binary digits)
- Menu on the LCD to choose the source and target system
- Layered structure: APP, HAL, MCAL, CONFIG
- Own drivers: DIO (pin and port API with a configuration table), 4-bit HD44780 LCD, 4x4 matrix keypad
- Tested in Proteus and on a real board (Fares PCB Eta32mini kit)

## Hardware

| Part | Details |
|---|---|
| MCU | ATmega32 / ATmega32A |
| Clock | 8 MHz (`F_CPU = 8000000`) |
| Display | 16x2 character LCD (HD44780), 4-bit mode |
| Input | 4x4 matrix keypad |
| Board | Fares PCB Eta32mini AVR kit (LCD and keypad onboard), or the Proteus simulation in `sim/` |

### Pin mapping

| Signal | Pin |
|---|---|
| LCD RS | PA1 |
| LCD EN | PA2 |
| LCD D4 to D7 | PA3 to PA6 |
| LCD RW | GND (write only) |
| Keypad rows (ROW1 to ROW4) | PB4 to PB7 (outputs, idle HIGH) |
| Keypad columns (COL1 to COL4) | PD2 to PD5 (inputs with internal pull-up) |

All other pins are configured as outputs in `CONFIG/DIO_Cfg.c`.

## Simulation

![Proteus simulation](docs/simulation.jpeg)

Open `sim/embedded.pdsprj` in Proteus. If the program file is not found, double-click the ATmega32, select `sim/Converter_Program.hex` as the *Program File*, and set the processor clock to 8 MHz.

## How to use

1. Power on. A welcome message is shown, then the menu.
2. **Menu 1** ("CONVERT FROM"): press `1` for DEC, `2` for HEX, `3` for BIN.
3. **Menu 2** ("CONVERT TO"): press `1` or `2` for one of the two targets shown on the LCD.
4. Type the number and press `=` to convert.

### Keys

| Key | Action |
|---|---|
| `0` to `9` | Digit (only `0` and `1` in BIN mode) |
| `+` | HEX input: show the next letter A → B → C → D → E → F at the cursor |
| `-` | HEX input: confirm the letter shown by `+` |
| `=` | Convert |
| `c` | Clear |
| `*` | Back to the first menu |

Keypad layout:

```
 7  8  9  /
 4  5  6  *
 1  2  3  -
 c  0  =  +
```

### Input rules

- **DEC:** up to 255. A digit that would make the number larger than 255 is ignored.
- **HEX:** up to 2 digits. Letters are entered with `+` (cycle) and `-` (confirm). Example for `C5`: `+ + + -`, then `5`, then `=` (result 197).
- **BIN:** up to 8 bits, first bit typed is the MSB. `101` is read as 5. After 8 bits, the next bit starts a new number.

## Project structure

```
Converter_Program/
├── Converter_Program/            Atmel / Microchip Studio project
│   ├── main.c
│   ├── StdTypes.h
│   ├── MemMap.h                  register map (replaces <avr/io.h>)
│   ├── APP/
│   │   ├── NUMBER_MODE.c         converter logic and screens
│   │   └── NUMBER_MODE.h
│   ├── HAL/
│   │   ├── LCD_Prog.c   LCD_Int.h
│   │   └── KEYPAD_Prog.c  KEYPAD_Int.h
│   ├── MCAL/
│   │   ├── DIO_Prg.c   DIO_Int.h   DIO_Priv.h
│   └── CONFIG/
│       ├── DIO_Cfg.c   LCD_Cfg.h   KEYPAD_Cfg.h
├── docs/                         photos
├── sim/                          Proteus project and .hex file
├── Converter_Program.atsln
└── .gitignore
```

## Build

1. Open `Converter_Program.atsln` in Atmel Studio / Microchip Studio.
2. Build the solution (**F7**). The device is ATmega32.
3. Program the generated `.hex` file, or use the ready file in `sim/`.

`F_CPU` is defined as `8000000` at the top of the `.c` files that use `_delay_ms()`. If your board runs at a different clock, change it there and make sure the fuses match.

## Notes and limitations

- Values are 8-bit only (0 to 255).
- The keypad driver is blocking: a key is accepted when it is released.
- No diodes on the keypad, so pressing three keys together can give a ghost key.
- The keypad rows are on PB4 to PB7, which are also the ISP programming pins (SS, MOSI, MISO, SCK). Do not press keys while programming through ISP.
- The LCD uses PORTA, so the ATmega32 JTAG fuse does not affect it. If you move a signal to PC2 to PC5, disable the `JTAGEN` fuse.
- The project uses its own `MemMap.h`. Do not include `<avr/io.h>` together with it.
- A HEX letter must be confirmed with `-` before pressing `=`.

## Author

Mostafa Younis, Computer Systems Engineering graduate, Zagazig University.
