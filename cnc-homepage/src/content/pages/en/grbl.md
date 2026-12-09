---
title: "GRBL & Arduino"
description: "The controller: Arduino Uno, CNC shield and GRBL 1.1."
order: 2
---
## Hardware
An **Arduino Uno** (ATmega328P) running GRBL 1.1 generates the step signals. A CNC shield carries the drivers.

## Pinout (GRBL 1.1 on the Uno)

| Function | X | Y | Z |
|---|---|---|---|
| Step | D2 | D3 | D4 |
| Direction | D5 | D6 | D7 |
| Limit switch | D9 | D10 | D12 |

Other pins: D8 driver enable, D11 spindle PWM, D13 spindle direction, A5 probe.

> Older CNC shields (V3) are labelled for GRBL 0.9: **Z limit and spindle PWM may be swapped**. Check D11 and D12.

## Flashing the firmware
1. Download GRBL from [github.com/gnea/grbl](https://github.com/gnea/grbl) as a ZIP and unpack it.
2. In the Arduino IDE, add the **inner `grbl` folder** as a library.
3. Open the `grblUpload` example and upload it to the Uno.
4. Open the serial monitor at **115200 baud**. GRBL greets you with `Grbl 1.1…`.

## Settings
Steps per mm = 200 steps × 8 microsteps ÷ 1 mm pitch = **1600**.

```text
$100=1600   ; steps/mm X
$101=1600   ; steps/mm Y
$102=1600   ; steps/mm Z
$110=600    ; max mm/min X
$111=600    ; max mm/min Y
$112=400    ; max mm/min Z
$120=30     ; acceleration mm/s² X
$121=30
$122=30
$130=130    ; travel X in mm
$131=45
$132=80
```

The `;` comments are explanations only. Set the **driver current** to match your motor before the first test. Enable homing (`$22=1`) only once all limit switches work.
