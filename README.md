# MC2PA8201 & LDS183 Nokia TFT QVGA 240x320 For (Arduino / STM32)

For Arduino **2.0", 2.2", and 2.4" Nokia TFT QVGA (240x320)** displays with **MC2PA8201** and **Leadis LDS183** controllers via an **8-bit parallel MCU interface (Intel 8080)**, tested with **STM32F103C8T6 (Blue Pill)** in the **Arduino IDE**.

## 📱 Compatible Nokia Models
* **Series 40:** 3120c, 3600s, 3720c, 5310x, 5330, 5610x, 5700x, 6110n, 6120c–6124c, 6208c–6220c, 6300, 6301, 6303, 6500c/s, 6555, 6600s, 6720c, 6730c, 6769s, 6790, 7310s, 7500, 8600.
* **E-Series:** E51, E52, E55, E65, E66, E75, E90.
* **N-Series:** N77, N78, N79, N81, N82.

## 🧪 Tested Display IDs (`Reg 0x04`)
* `00 83 97 41` — MC2PA8201 (Original Nokia 6300)
* `00 81 44 00` — Leadis LDS183 (Original Nokia 6300)
* `83 83 8A 27`
* `10 10 84 44`
* `10 10 8B 5D`
* `29 29 A2 5D`
* `08 08 08 08`
* `10 10 94 54`
* `FE FE 84 54`

  Tested & Working.

## 🔍 Diagnostic Sketch
Use `LCD_QVGA_Nokia6300_8_bit_8080_ID_Reader.ino` ([repository link](https://github.com/dmceserviss/LCD_QVGA_Nokia6300_8_bit_8080_ID_Reader)) at **115200 baud** to verify wiring and read display IDs.

## 🔌 Pinout

> [!WARNING]
> **Voltage Level:** Both the STM32F103C8T6 and Nokia LCD logic operate at **3.3V** (and ~2.8V VIO). Do not connect the display directly to 5V microcontrollers (like Arduino Uno/Nano) without logic level shifters.

### Control Pins

| LCD Pin | STM32 Pin | Description |
| :--- | :--- | :--- |
| `LCD_WR` | `PB0` | Write strobe |
| `LCD_RS` | `PB1` | Register Select (Data / Command) |
| `LCD_RST` | `PB10` | Hardware Reset |
| `LCD_RD` | `PB11` | Read strobe |

### 8-Bit Data Bus

| LCD Pin | STM32 Pin |
| :--- | :--- |
| `LCD_D0` | `PA0` |
| `LCD_D1` | `PA1` |
| `LCD_D2` | `PA2` |
| `LCD_D3` | `PA3` |
| `LCD_D4` | `PA4` |
| `LCD_D5` | `PA5` |
| `LCD_D6` | `PA6` |
| `LCD_D7` | `PA7` |

## 📐 Schematic Diagram
<img src="stm32f4_Nokia6300_MC2PA8201_LDS285_test/images/LCD-Nokia-PINOUT.jpg" alt="Nokia LCD to STM32 Wiring Diagram" width="600">

https://youtu.be/hHUyGUSTmP8


