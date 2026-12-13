<div align="center">

# RE4 Tweaks Reloaded

**Fehlerbehebungen, Anzeige-Optionen und eine vollständig übersetzte Oberfläche für die UHD-Fassung von Resident Evil 4.**

[![download](https://img.shields.io/github/v/release/SkyearGuan/re4_tweaks_reloaded?style=flat-square&label=download&color=2ea44f)](https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest)
[![build](https://github.com/SkyearGuan/re4_tweaks_reloaded/actions/workflows/ci.yml/badge.svg)](https://github.com/SkyearGuan/re4_tweaks_reloaded/actions/workflows/ci.yml)
[![Plattform](https://img.shields.io/badge/platform-Windows%20x86-lightgrey?style=flat-square)](#installation)
[![Sprachen](https://img.shields.io/badge/languages-8-orange?style=flat-square)](#sprachen)
[![Lizenz](https://img.shields.io/badge/license-zlib--style-green?style=flat-square)](../../LICENSE)

[English](../../README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [日本語](README.ja.md) · [한국어](README.ko.md) · [Español](README.es.md) · [Français](README.fr.md) · [Deutsch](README.de.md)

</div>

---

## Über das Projekt

RE4 Tweaks Reloaded ist eine unabhängige Fortführung von [re4_tweaks](https://github.com/nipkownix/re4_tweaks) von **nipkownix**, ausgehend vom Quellcode der Version 1.9.1.

Die Korrekturen und Optionen sind die des Original-Plugins; die Liste weiter unten wurde nicht neu geschrieben. Neu ist die Lokalisierung: eine übersetzte Oberfläche, Glyphendarstellung je Sprache und eine Texteingabe, die IMEs akzeptiert.

Das Projekt steht in keiner Verbindung zu Capcom. Es enthält keine Spieldaten: es ist eine einzelne `dinput8.dll`, die sich zur Laufzeit ins Spiel einklinkt.

## Neu in Version 2.1

| Änderung | Details |
| --- | --- |
| **Koreanische Oberfläche** | Alle Übersetzungstabellen haben eine koreanische Spalte bekommen: Menü, Gegenstandsliste des Trainers, Raumnamen und Flag-Beschreibungen lassen sich auf 한국어 umstellen, neben den sieben bisherigen Sprachen. |
| **Seite „Über“** | Neue Seite in der Seitenleiste: Version, Kurzbeschreibung, Autor, Lizenz, Hinweis auf das Ursprungsprojekt und Schaltflächen für Update-Prüfung, Repository und Fehlermeldung. |
| **Update-Prüfung funktioniert** | Sie liest `releases/latest` direkt und folgt der Weiterleitung selbst; ohne Netz meldet sie nach Ablauf der Zeitüberschreitung. Bei einer neueren Version erscheint ein Dialog mit Download-Link, sonst steht auf der Seite, dass alles aktuell ist. |
| **Klarere Hierarchie** | Größerer Titel mit der Version in eigener Zeile, fette Reiter, eine Überschrift mit Trennlinie je Seite und Beschreibungen in gedämpftem Grau. |
| **Schriftgrößen-Schaltflächen entfernt** | Das `+` / `-` oben links ruckelte und hat das Layout verzogen; es ist samt der Einstellung `FontSizeScale` entfallen. |
| **Feste Reihenfolge der Sprachen** | English, 简体中文, 繁體中文, 日本語, 한국어, Español, Français, Deutsch — dieselbe Reihenfolge im Dropdown und in `language.ini`. |

## Neu in Version 2.0

| Änderung | Details |
| --- | --- |
| **Vollständig übersetzte Oberfläche** | Alle Menüs, Optionen, Tooltips, Trainer-Seiten, der Flag-Editor und die Debug-Fenster sind in English, 日本語, 简体中文, 繁體中文, Español, Français und Deutsch verfügbar. |
| **Glyphen je Sprache** | Jede Sprache wird mit ihrer eigenen Systemschrift gezeichnet —微软雅黑 für vereinfachtes Chinesisch, 微軟正黑體 für traditionelles, 游ゴシック für Japanisch— statt mit einer gemeinsamen CJK-Schrift. |
| **Übersetzte Spieldaten** | Namen von Gegenständen und Waffen, Kategoriefilter, Kostüme, Schwierigkeitsgrade, alle 352 Raumnamen, Flag-Kategorien und -Beschreibungen sind für Chinesisch und Japanisch übersetzt. |
| **Mehrsprachige Suche** | Jedes Suchfeld vergleicht das englische Original *und* die Übersetzungen gleichzeitig: `Water`, `水面` oder `水面の` liefert dieselbe Zeile. |
| **IME-Eingabe korrigiert** | Chinesischer und japanischer Text aus einem IME wird als Unicode dekodiert statt byteweise gelesen. Sowohl DBCS-Bytepaare als auch vollständige Codepoints werden verarbeitet. |
| **Kein Hintergrund-Netzzugriff** | Der alte Auto-Updater ist weg. Die einzige ausgehende Anfrage löst die Schaltfläche „Nach Updates suchen“ auf der Seite „Über“ aus, und nur wenn man sie drückt. |

## Screenshots

<p align="center">
  <a href="../images/menu-zh-cn.webp"><img src="../images/menu-zh-cn.webp" width="32%" alt="Konfigurationsmenü auf vereinfachtem Chinesisch"></a>
  <a href="../images/menu-ja.webp"><img src="../images/menu-ja.webp" width="32%" alt="Konfigurationsmenü auf Japanisch"></a>
  <a href="../images/trainer-zh-cn.webp"><img src="../images/trainer-zh-cn.webp" width="32%" alt="Übersetzter Trainer mit übersetzten Gegenstandsnamen"></a>
</p>

## Sprachen

Die Sprache der Oberfläche wird im Spielmenü gewählt (**F1 → Language**) und in `re4_tweaks/language.ini` gespeichert:

```ini
[IMGUI]
Language=7
LangVer=3
```

| Wert | Sprache | Schrift für CJK-Glyphen |
| --- | --- | --- |
| `0` | English *(Standard)* | — |
| `1` | 简体中文 | 微软雅黑 / 黑体 / 等线 / 宋体 |
| `2` | 繁體中文 | 微軟正黑體 / 細明體 |
| `3` | 日本語 | 游ゴシック / Meiryo / MS ゴシック |
| `4` | 한국어 | 맑은 고딕 / 굴림 / 바탕 |
| `5` | Español | — |
| `6` | Français | — |
| `7` | Deutsch | — |

In 2.1 haben sich die Werte geändert. Eine ältere `language.ini` wird über ihren `LangVer`-Schlüssel automatisch umgestellt, die Datei muss also nicht gelöscht werden: Englisch, vereinfachtes und traditionelles Chinesisch behalten ihre Zahl, Japanisch, Spanisch, Französisch und Deutsch sind verschoben.

CJK-Glyphen stammen aus Systemschriften statt aus mitgelieferten Dateien, der Download bleibt also so groß wie beim Original-Plugin — die einzige eingebettete Schrift ist die lateinische, die das Original bereits enthielt. Lässt sich die Schriftkette einer Sprache nicht auflösen, wird diese Sprache im Dropdown ausgeblendet; ein unbekannter Wert in `language.ini` fällt auf Englisch zurück.

> **Zu den Übersetzungen.** Die Texte der Oberfläche und die Sprachfassungen dieser README wurden mit maschineller Übersetzung und KI-Sprachwerkzeugen entworfen und danach von Hand geprüft und korrigiert. Es sind keine professionellen Übersetzungen. Wenn eine Zeile in deiner Sprache falsch klingt, öffne ein Issue oder schick einen Pull Request.

## Installation

**Download:** nimm das `.zip` aus dem [neuesten Release](https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest) — es wird kein Build-Werkzeug gebraucht, es ist eine `dinput8.dll` zum Kopieren.

Voraussetzung ist die Steam-Version von **Resident Evil 4 (2005) / UHD** — Windows 10 oder 11, 32-Bit-Spiel.

1. Spiel schließen.
2. `Steam\steamapps\common\Resident Evil 4\Bin32` öffnen.
3. In diesen Ordner entpacken:
   - `dinput8.dll`
   - `dinput8.ini`
   - den kompletten Ordner `re4_tweaks`, inklusive `re4_tweaks/language.ini`
4. Spiel starten und **F1** drücken, um das Konfigurationsmenü zu öffnen.

Jede Option lässt sich auch von Hand in `dinput8.ini` ändern; die Datei erklärt sich selbst.

**Linux / Proton** — in den Startoptionen des Spiels ergänzen:

```
WINEDLLOVERRIDES="dinput8=n,b" %command%
```

**Anderer Mod mit `dinput8.dll`** — zwei Plugins können keinen Dateinamen teilen. Wenn du zusätzlich Raz0rs *Ultimate Trainer Companion* oder einen anderen `dinput8`-Mod nutzt, benenne diesen hier in `winmm.dll` oder `xinput1_3.dll` um und die zugehörige ini passend dazu.

**Deinstallieren** — `dinput8.dll`, `dinput8.ini` und den Ordner `re4_tweaks` löschen. Spielstände und Spieleinstellungen bleiben unberührt.

## Funktionen

Alles aus dem Original-Plugin ist weiterhin enthalten.

<details>
<summary><b>Anzeige &amp; Leistung</b></summary>

- Sichtfeld (FOV) vergrößern
- Seitenverhältnis für Ultrawide korrigieren (21:9 und 32:9)
- Schwarze Balken bei 16:10 entfernen
- DPI-Skalierung und Probleme mit hoher DPI-Auflösung beheben
- V-Sync deaktivieren
- Schwarzen Bildschirm im Vollbild auf Displays ohne 60 Hz beheben
- Unscharfes Bild beheben (Genauigkeit des Vertex-Buffers)
- Filmkorn deaktivieren
- GC-Blur und GC-Zielfernrohr-Blur aktivieren
- Randloses Fenster
- Frame-Limiter durch einen mit geringerer CPU-Last ersetzen
- Vulkan-Renderer über DXVK
- Korrekturen für Multithread-DirectX-9
- EnableFastMath, PrecacheModels, RaiseVertexAlloc, RaiseInventoryAlloc
</details>

<details>
<summary><b>Eingabe</b></summary>

- Maussteuerung (im Stil von RE5)
- Rohe Mauseingabe
- Gegenstände im Inventar mit Tastatur und Maus drehen
- Jetski-Tricks mit Tastatur und Maus
- Belegbare QTE-Tasten mit passenden Hinweisen auf dem Bildschirm
- Controller-Empfindlichkeit und XInput-Deadzone
- Kamera vom Zielen lösen, Sniper-Zoom und -Fokus korrigieren
- Fehler bei der Mausauswahl von „Retry/Load“ beheben
- Nachladen ohne Zielen
- Sprint als Umschalter
</details>

<details>
<summary><b>Gameplay, Korrekturen &amp; Wiederherstellung</b></summary>

- 60-FPS-Korrekturen (fallende Gegenstände, Türen, Schubladen, QTE-Timing, Rückwärtsdrehung, Ashley-Physik)
- Laserfarbe überschreiben, inklusive Regenbogen-Laser
- Transparenz des Aufnahme-Bildschirms wiederherstellen
- Fehlerhaften orangen Filter03-Stich deaktivieren
- Getrennte Regler für Musik / Effekte / Zwischensequenzen
- Demo-Videos wiederherstellen
- NTSC-Modus
- Intro-Logos überspringen
- Ashleys feste Kamerawinkel, die es nur in der japanischen Fassung gibt
- Leons Mafia-Outfit in Zwischensequenzen
- Gewaltstufe überschreiben, stille gepanzerte Ashley, Ashley-Suplex
- Schnelldrehung mit der Matilda
- Tastensymbol-Ersatz für Nicht-US-Tastaturlayouts
- Spielstand-Übertragung (SteamID-Prüfung entfernt)
- 4-GB-Patch wird automatisch angewendet
</details>

<details>
<summary><b>Modding &amp; Debug</b></summary>

- Das ungenutzte Debug-Menü („Tool-Menü“) mit zusätzlichen Einträgen freischalten
- ModExpansion-Hooks (Gegnergeschwindigkeit und -größe beim Spawn)
- Unterstützung für Kommandozeilenparameter
- Ditman-Glitch beheben
- QTE deaktivieren / automatisches QTE-Hämmern
- Unterstützung für hochauflösende SFD-Videos
- **Trainer** — Gesundheit, Munition, Item-Manager, Flag-Editor, Raumwechsel und mehr, jetzt vollständig übersetzt
</details>

## Aus dem Quellcode bauen

Benötigt Visual Studio 2022 mit der Workload **Desktopentwicklung mit C++**.

```bat
git clone https://github.com/SkyearGuan/re4_tweaks_reloaded.git
cd re4_tweaks_reloaded
msbuild re4_tweaks.sln /p:Configuration=Release /p:Platform=Win32 /p:PostBuildEventUseInBuild=false
```

Der Build erzeugt `Release\dinput8.dll`. Für einen verteilbaren Ordner:

```bat
copy settings\settings.ini dinput8.ini
xcopy /E /I dist\Bin32\re4_tweaks Release\re4_tweaks
```

Alle Bibliotheken von Drittanbietern liegen unter `external/`, Submodule müssen nicht initialisiert werden. `dllmain/gitparams.h` wird beim Build aus der aktuellen git-Revision erzeugt und nicht versioniert.

Übersetzungen werden nie im generierten Header bearbeitet. Einzige Quelle ist `tools/i18n/data/strings.tsv`; nach einer Änderung:

```powershell
pwsh -File tools/i18n/generate.ps1
```

Das Skript prüft jeden `printf`-Platzhalter gegen das englische Original und schreibt `dllmain/ImGuiI18n.h` neu. Spaltenaufbau und die Schritte zum Hinzufügen einer Sprache stehen in [docs/LANGUAGES.md](../LANGUAGES.md).

Eine neue Version veröffentlichen — Versionsnummer, Tag und das automatisch angehängte Paket — ist in [docs/RELEASING.md](../RELEASING.md) beschrieben.

## Bekannte Einschränkungen

- Der Code basiert auf **1.9.1**. Spätere Commits des Originals sind noch nicht zusammengeführt.
- Die Glyphendarstellung hängt von Systemschriften ab. Auf einem Windows ohne CJK-Schriften lassen sich diese Sprachen nicht auswählen.
- Das IME-Kandidatenfenster folgt dem Textfeld nicht, und die Kompositionszeichenkette erscheint erst nach dem Bestätigen. Das ist eine Einschränkung der Immediate-Mode-Oberfläche, nicht der Übersetzungen.
- Getestet unter Windows 10 und 11 mit der Steam-Version. Andere Store-Versionen sind ungetestet.

## Danksagung

- **nipkow / [nipkownix](https://github.com/nipkownix)** — Autor des ursprünglichen [re4_tweaks](https://github.com/nipkownix/re4_tweaks).
- **[emoose](https://github.com/emoose)** — das Reverse Engineering und die Recherche hinter den meisten Korrekturen.
- **MeganGrass** — Unterstützung beim Reverse Engineering.
- Alle Mitwirkenden des Originalprojekts, deren Patches weiterhin in diesem Code stecken.

Enthaltene Fremdbibliotheken: [Dear ImGui](https://github.com/ocornut/imgui), [spdlog](https://github.com/gabime/spdlog), [SimpleIni](https://github.com/brofield/simpleini), [DirectXMath](https://github.com/microsoft/DirectXMath), [nlohmann/json](https://github.com/nlohmann/json), [injector](https://github.com/thelink2012/injector), [ModUtils](https://github.com/CookiePLMonster/ModUtils), [Logging](https://github.com/elishacloud/Logging), [ImGuiFileDialog](https://github.com/aiekick/ImGuiFileDialog), [freetype](https://freetype.org/), [miniz](https://github.com/richgel999/miniz), [DXVK](https://github.com/doitsujin/dxvk).

## Lizenz

Veröffentlicht unter derselben zlib-artigen Lizenz wie das Originalprojekt — siehe [LICENSE](../../LICENSE). Dies ist eine modifizierte Version von re4_tweaks; die Änderungen sind in [CHANGELOG.md](../../CHANGELOG.md) und [NOTICE.md](../../NOTICE.md) dokumentiert, wie es die Lizenz verlangt.
