---
title: "GRBL-Plotter"
description: "Vom Zeichnungsimport bis zum gefrästen Teil."
order: 4
---
[GRBL-Plotter](https://github.com/svenhb/GRBL-Plotter) von Sven Hasemann ist ein kostenloser Open-Source-G-Code-Sender für Windows. Mehr unter [grbl-plotter.de](https://grbl-plotter.de).

## Einrichten
1. Neueste Version von der [Release-Seite](https://github.com/svenhb/GRBL-Plotter/releases/latest) installieren.
2. COM-Port des GRBL-Arduino wählen, **115200 Baud**, verbinden.
3. Für das Pendant: Menü **Maschine → DIY Steuerung**, dessen COM-Port und **115200 Baud** wählen, öffnen.

## Arbeitsablauf
1. Datei laden: G-Code, SVG, DXF oder Bild.
2. Werkzeug, Vorschub und Z-Tiefen in den Importeinstellungen prüfen.
3. Werkstück sicher spannen.
4. Mit dem Pendant zum Nullpunkt fahren und X, Y, Z nullen.
5. Testlauf in der Luft über dem Werkstück.
6. Spindel einschalten und Programm starten.

> Bleib während des Fräsens bei der Maschine und halte den Not-Aus erreichbar.
