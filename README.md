# 📶 Bluetooth RSSI-Based Distance Measurement — MSP430G2553

A proximity meter that finds one specific Bluetooth device among all devices in range and estimates **how far away it is** from the received signal strength. An **MSP430G2553** drives an **HC-05** module in master/inquiry mode over interrupt-driven UART, converts the RSSI of the target MAC address to distance with the **log-distance path-loss model**, and shows the result on a 16×2 LCD with traffic-light LEDs.

```
HC-05 (inquiry) ──UART 38400──► MSP430G2553 ──4-bit──► 16x2 LCD  "Distance:  123.456 cm"
  +INQ:<MAC>,<class>,<RSSI>      RX ISR → buffer           └──► LEDs  red <1 m · yellow 1–2 m · green >2 m
```

## ✨ Features
* **Target filtering** — scans the inquiry stream for one MAC address (`TARGET_MAC`).
* **Interrupt-driven UART** — `USCIAB0RX` ISR fills a bounded 80-byte buffer; the main loop never blocks on RX.
* **AT command automation** — `AT+INQ` / `AT+INQC` cycle, no manual pairing.
* **RSSI → distance** — 16-bit two's-complement hex RSSI → dBm → distance in cm.
* **No heap, no stdio** — static buffers and tiny libc replacements, fits comfortably in the G2553's 16 KB flash / 512 B RAM.

## 📐 Distance model
$$d = 10^{\frac{RSSI_{1m} - RSSI}{10\,n}}\ \text{[m]}$$

| Symbol | Meaning | Default |
| :--- | :--- | :--- |
| `REF_RSSI_DBM` | RSSI measured at 1 m (calibrate for your device) | −55 dBm |
| `PATH_LOSS_N` | Path-loss exponent (2 = free space, 1.6–1.8 indoor line of sight, 3–4 through walls) | 1.8 |

## 🔌 Pin map
| MSP430 | Connected to | Function |
| :--- | :--- | :--- |
| P1.1 (UCA0RXD) | HC-05 TX | UART RX |
| P1.2 (UCA0TXD) | HC-05 RX | UART TX |
| P2.0 / P2.1 | LCD RS / EN | LCD control |
| P2.2 – P2.5 | LCD D4 – D7 | 4-bit data bus |
| P1.0 / P1.3 / P1.6 | Green / Yellow / Red LED | Distance indicator |

## 📁 Repository
```
src/main.c       main loop + UART RX interrupt
src/bt_rssi.c/h  init, UART, RSSI parsing, distance model, LEDs, libc helpers  ← configuration lives in bt_rssi.h
src/lcd.c/h      HD44780 4-bit driver
simulation/      Proteus project (micro_project.pdsprj)
```

## ⚙️ Build
1. Code Composer Studio → *New CCS Project* → MSP430G2553 → add the files in `src/`.
2. Set `TARGET_MAC` in `src/bt_rssi.h` to your device's address (as the HC-05 prints it in `+INQ`).
3. Put the HC-05 into AT mode (hold KEY while powering, 38400 baud) and once run: `AT+ROLE=1`, `AT+INQM=1,9,48` (RSSI mode, 9 devices, ~60 s max), `AT+INIT`.
4. Flash with the LaunchPad's eZ-FET.

## 🐞 Fixes in this version
| Problem | Fix |
| :--- | :--- |
| `free()` called on a static buffer (undefined behaviour → random resets) | removed |
| RX ISR wrote past the 80-byte buffer when many devices answered | bounded index, `volatile` counter |
| LCD cursor called with row 0 → uninitialised DDRAM address | rows/cols validated |
| Red LED on P2.0 shared the LCD **RS** line | moved to P1.6 |
| RSSI parsed at a fixed offset (+22) and converted with `−65535` | field located after the 2nd comma, proper `int16_t` cast |
| Empty target MAC → endless inquiry loop | `TARGET_MAC` define; not-found returns −1 (index 0 is valid) |
| `#include "LCD.h"` failed on case-sensitive file systems | `lcd.h` |
| README said 9600 baud, code ran at 38400 | documented 38400 |

## 🔭 Possible improvements
Kalman / moving-median filtering of RSSI, a buzzer for proximity alarms, LPM3 sleep between inquiries.

## 👤 Author
**Mert Konyar** · [Portfolio](https://mert-portfolio.web.app/) · [GitHub](https://github.com/lThePhysicist)
