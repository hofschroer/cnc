---
title: "GRBL & Arduino"
description: "Der Controller: Arduino Uno, CNC-Shield und GRBL 1.1."
order: 2
---
## Hardware
Ein **Arduino Uno** (ATmega328P) mit GRBL 1.1 erzeugt die Schrittsignale. Ein CNC-Shield trägt die Treiber.

## Pinbelegung (GRBL 1.1 auf dem Uno)

| Funktion | X | Y | Z |
|---|---|---|---|
| Step | D2 | D3 | D4 |
| Direction | D5 | D6 | D7 |
| Endschalter | D9 | D10 | D12 |

Weitere Pins: D8 Treiber-Enable, D11 Spindel-PWM, D13 Spindelrichtung, A5 Taster (Probe).

> Ältere CNC-Shields (V3) sind für GRBL 0.9 beschriftet: Dort können **Z-Endschalter und Spindel-PWM vertauscht** sein. Prüfe D11 und D12.

## Firmware aufspielen
1. GRBL von [github.com/gnea/grbl](https://github.com/gnea/grbl) als ZIP laden und entpacken.
2. In der Arduino IDE den **inneren Ordner `grbl`** als Bibliothek hinzufügen.
3. Beispiel `grblUpload` öffnen und auf den Uno laden.
4. Seriellen Monitor mit **115200 Baud** öffnen. GRBL meldet sich mit `Grbl 1.1…`.

## Einstellungen
Schritte pro mm = 200 Schritte × 8 Mikroschritte ÷ 1 mm Steigung = **1600**.

```text
$100=1600   ; Schritte/mm X
$101=1600   ; Schritte/mm Y
$102=1600   ; Schritte/mm Z
$110=600    ; max. mm/min X
$111=600    ; max. mm/min Y
$112=400    ; max. mm/min Z
$120=30     ; Beschleunigung mm/s² X
$121=30
$122=30
$130=130    ; Verfahrweg X in mm
$131=45
$132=80
```

Die `;`-Kommentare dienen nur der Erklärung. Stelle vor dem ersten Motortest den **Treiberstrom** passend zum Motor ein. Aktiviere Homing (`$22=1`) erst, wenn alle Endschalter funktionieren.
