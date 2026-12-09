# Werkstatt-CNC (Astro, DE/EN)

## Start
Node.js >= 22.23.4 (aktuelle LTS-Version), dann / then:

    npm install
    npm run dev      # Vorschau / preview: http://localhost:4321
    npm run build    # fertige Seite / output: dist/

## Inhalte / Content
| Was / What | Ordner / Folder |
|---|---|
| Themenseiten / topic pages | `src/content/pages/{de,en}/` |
| Blog | `src/content/blog/{de,en}/` |
| Menü- und Starttexte / UI texts | `src/i18n.ts` |
| Design | `src/styles/global.css` |
| Pendant-Sketch | `public/downloads/cnc_pendant/` |

**Neuer Blogbeitrag / new post:** Datei mit **gleichem Namen** in `de/` und `en/` anlegen
(sonst führt der Sprachumschalter ins Leere / otherwise the language switch gives a 404):

    ---
    title: "Titel"
    description: "Kurzbeschreibung"
    pubDate: 2026-12-24
    ---
    Text in **Markdown**.

## Vor der Veröffentlichung / Before publishing
- Beispielwerte durch eigene ersetzen / replace sample values.
- Pendant und GRBL-Werte an der Maschine testen / test on your machine.
- Ggf. Impressum und Datenschutzerklärung ergänzen / add legal pages if required.
- Zielordner ist `/cnc/` (`base` in `astro.config.mjs`) / the site is built for `/cnc/`.
