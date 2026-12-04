# Garland IR commands

Protocol: NEC, 32 bits, address `0x00`.

| Button | NEC code | Command |
|---|---|---|
| ON | `0xFFA25D` | `0x45` |
| OFF | `0xFFE21D` | `0x47` |
| TIMER | `0xFF629D` | `0x46` |
| Mode 1 | `0xFF22DD` | `0x44` |
| Mode 2 | `0xFFC23D` | `0x43` |
| Mode 3 | `0xFFE01F` | `0x07` |
| Mode 4 | `0xFF906F` | `0x09` |
| Mode 5 | `0xFF6897` | `0x16` |
| Mode 6 | `0xFFB04F` | `0x0D` |
| Mode 7 | `0xFF30CF` | `0x0C` |
| Mode 8 | `0xFF7A85` | `0x5E` |
| Brightness + | `0xFF5AA5` | `0x5A` |
| Brightness - | `0xFF10EF` | `0x08` |

## Hardware

- Board: Wemos D1 R1 (ESP8266), PlatformIO board `d1`.
- HX-M121 receiver: GPIO14, 3.3V, GND.
- HX-53 transmitter: GPIO12, 3.3V, GND.
- Serial monitor: 115200 baud.
- Library: `crankyoldgit/IRremoteESP8266`.

## Running examples

Copy the selected example to `src/main.cpp` (back up your current firmware first), then build and upload using PlatformIO. Examples are not compiled automatically.
