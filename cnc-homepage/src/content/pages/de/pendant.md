---
title: "Pendant"
description: "Handrad zum Verfahren der Achsen, mit eigenem Arduino."
order: 3
---
## Funktionsweise
Das Pendant ist ein **zweiter Arduino** (Nano oder Uno) an einem eigenen USB-Anschluss. GRBL-Plotter empfängt seine Befehle und leitet sie an den GRBL-Controller weiter.

`Pendant → USB → GRBL-Plotter → USB → GRBL`

## Teile und Verdrahtung

| Teil | Pin |
|---|---|
| Drehencoder CLK / DT | D2 / D3 |
| Taster Achse | D4 |
| Taster Schrittweite (0,01 / 0,1 / 1 mm) | D5 |
| Taster Nullen (1 s halten) | D6 |
| Taster Jog-Abbruch | D7 |
| LEDs X / Y / Z (je mit ca. 330 Ω) | D9 / D10 / D11 |

Taster schalten gegen GND. Encodermodule zusätzlich an 5 V anschliessen. Nach dem Einschalten sind X und 0,1 mm gewählt.

## Software
[Arduino-Sketch herunterladen](../../downloads/cnc_pendant/cnc_pendant.ino), in der Arduino IDE öffnen und aufspielen. Zusätzliche Bibliotheken sind nicht nötig.

Beim Drehen sendet er Jog-Befehle wie diesen:

```text
$J=G91 G21 X0.100 F500
```

Dreht die Achse falsch herum, tausche CLK und DT.

## Grenzen
- Während ein Programm läuft, leitet GRBL-Plotter **keine** Pendant-Befehle weiter (bei Pause schon).
- Sehr kurze Befehle wie `$X` oder `$H` werden ignoriert. Entsperren und Homing machst du in GRBL-Plotter.
- Der Jog-Abbruch ist **kein Not-Aus**.
