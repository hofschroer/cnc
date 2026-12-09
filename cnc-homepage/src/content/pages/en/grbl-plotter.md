---
title: "GRBL-Plotter"
description: "From importing a drawing to the finished part."
order: 4
---
[GRBL-Plotter](https://github.com/svenhb/GRBL-Plotter) by Sven Hasemann is a free, open-source G-code sender for Windows. More at [grbl-plotter.de](https://grbl-plotter.de).

## Setup
1. Install the latest version from the [releases page](https://github.com/svenhb/GRBL-Plotter/releases/latest).
2. Select the COM port of the GRBL Arduino, **115200 baud**, and connect.
3. For the pendant: open **Machine control → DIY control**, choose its COM port and **115200 baud**, then open it.

## Workflow
1. Load a file: G-code, SVG, DXF or an image.
2. Check tool, feed rate and Z depths in the import settings.
3. Clamp the workpiece securely.
4. Jog to the zero point with the pendant and zero X, Y, Z.
5. Do a dry run in the air above the workpiece.
6. Switch on the spindle and start the program.

> Stay with the machine while it is milling and keep the emergency stop within reach.
