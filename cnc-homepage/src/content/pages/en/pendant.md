---
title: "Pendant"
description: "A hand wheel for jogging the axes, with its own Arduino."
order: 3
---
## How it works
The pendant is a **second Arduino** (Nano or Uno) on its own USB port. GRBL-Plotter receives its commands and forwards them to the GRBL controller.

`Pendant → USB → GRBL-Plotter → USB → GRBL`

## Parts and wiring

| Part | Pin |
|---|---|
| Rotary encoder CLK / DT | D2 / D3 |
| Axis button | D4 |
| Step size button (0.01 / 0.1 / 1 mm) | D5 |
| Zero button (hold 1 s) | D6 |
| Jog cancel button | D7 |
| LEDs X / Y / Z (about 330 Ω each) | D9 / D10 / D11 |

Buttons switch to GND. Encoder modules also need 5 V. At power-up, X and 0.1 mm are selected.

## Software
[Download the Arduino sketch](../../downloads/cnc_pendant/cnc_pendant.ino), open it in the Arduino IDE and upload it. No extra libraries are needed.

Turning the wheel sends jog commands like this:

```text
$J=G91 G21 X0.100 F500
```

If the axis moves the wrong way, swap CLK and DT.

## Limitations
- While a program is running, GRBL-Plotter does **not** forward pendant commands (it does when paused).
- Very short commands such as `$X` or `$H` are ignored. Unlock and home from within GRBL-Plotter.
- Jog cancel is **not an emergency stop**.
