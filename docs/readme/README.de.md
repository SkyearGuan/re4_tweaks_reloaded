<div align="center">

# RE4 Tweaks Reloaded

**Fehlerbehebungen, Anzeige-Optionen und eine vollständig übersetzte Oberfläche für die Steam-Fassung von 2014.**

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

Die Korrekturen und Optionen sind die des Original-Plugins; die Liste weiter unten wurde nicht neu geschrieben. Neu ist die Lokalisierung — übersetzte Oberfläche, Glyphendarstellung je Sprache, Texteingabe mit IME-Unterstützung —, dazu eine Infoseite mit Versionsprüfung und ein neu geordnetes, besser lesbares Menü.

Das Projekt steht in keiner Verbindung zu Capcom. Es enthält keine Spieldaten: es ist eine einzelne `dinput8.dll`, die sich zur Laufzeit ins Spiel einklinkt.

## Das Spiel, für das es gedacht ist

Genau eine Fassung: die Windows-Version, die Capcom im Februar 2014 auf Steam veröffentlicht hat, **App 254700**. Sie erschien als **Resident Evil 4 Ultimate HD Edition** und wurde am 22. Dezember 2022 im Steam-Shop in **Resident Evil 4 (2005)** umbenannt; im japanischen und koreanischen Shop heißt sie **Biohazard 4 (2005)**. In der Mod-Szene heißt sie meist einfach *RE4 UHD*.

Es ist nicht der PC-Port von 2007, nicht die HD-Fassung für Xbox 360 / PlayStation 3 von 2011 und nicht das Remake von 2023 — die DLL hängt sich an `bio4.exe` in `Bin32` und hat in anderen Versionen nichts, woran sie sich hängen könnte.

**Unterstützte Spiel-Builds:** `1.0.6`, der Build von 2014, und `1.1.0`, das Update von Februar 2018, einschließlich der japanischen `1.0.6j`, der zensierten deutschen `1.0.6g` und des Debug-Builds. Die Version wird aus der Zeichenkette gelesen, die der Titelbildschirm ausgibt. Bei jedem anderen Build, etwa dem alten `1.0.2`, erscheint ein Dialog „This version of Resident Evil 4 is not supported", und die DLL schaltet sich ab, statt blind zu hooken.

## Unterschiede zu 1.9.1

Alle Korrekturen und Anpassungen des Original-Plugins sind weiterhin enthalten (die vollständige Liste steht unter [Funktionen](#funktionen)). Darüber hinaus bringt dieser Build:

| Änderung | Detail |
| --- | --- |
| **Oberfläche in acht Sprachen** | English, 简体中文, 繁體中文, 日本語, 한국어, Español, Français und Deutsch. Menü, jede Option und jeder Tooltip, die Konsole, der Trainer, der Flag-Editor und alle Debug-Fenster sind übersetzt. |
| **Glyphen pro Sprache** | Jede Sprache wird mit ihrer eigenen Kette von Systemschriften gezeichnet (微软雅黑 für vereinfachtes Chinesisch, 微軟正黑體 für traditionelles, 游ゴシック für Japanisch, 맑은 고딕 für Koreanisch) statt mit einer gemeinsamen CJK-Schrift; es wird also keine Schriftdatei mitgeliefert. |
| **Übersetzte Spieldaten** | 275 Gegenstands- und Waffennamen, 15 Kategorien, Kostüme, Schwierigkeitsgrade, 359 Raumnamen, 12 Flag-Kategorien und 81 Flag-Beschreibungen. |
| **Mehrsprachige Suche** | Jedes Suchfeld trifft das englische Original und die Übersetzung: `Water`, `水面` oder `물` finden dieselbe Zeile. |
| **IME-Eingabe** | Über ein IME eingegebener chinesischer, japanischer und koreanischer Text wird als Unicode gelesen statt byteweise. |
| **Seite „Über“** | Version, Autor, Lizenz und Dank an das Ursprungsprojekt, mit Schaltflächen für Update-Prüfung, Repository und Fehlermeldung. |
| **Verbindung nur auf Anforderung** | Der alte Hintergrund-Updater ist entfernt; die einzige ausgehende Anfrage ist die, die die Über-Seite beim Drücken ihrer Schaltfläche auslöst. |
| **Lesbareres Menü** | Größerer Titel mit der Version auf einer eigenen Zeile, fette Seitenleisten-Beschriftungen, eine Überschrift und eine Linie oben auf jeder Seite, Beschreibungen in gedämpftem Grau. Die Schaltflächen `+` / `-` für die Schriftgröße sind entfernt: sie ruckelten bei jedem Druck und verzogen das Layout. |
| **Aussehen nach Wunsch** | Neue Seite **Oberfläche**: Deckkraft für Panel, Karten und Text getrennt, Textschatten mit eigener Stärke, echtes Hintergrund-Weichzeichnen, acht Themenfarben plus freie Farbwahl für die letzte, abgerundete Ecken und optionaler Rahmen. |
| **Sofort sichtbar, sofort zurück** | Alles auf dieser Seite ändert das Menü beim Ziehen – ohne Neustart, ohne erneutes Öffnen – und eine Schaltfläche setzt das Ganze auf den Auslieferungszustand zurück. |

## Aussehen

Wie das Menü aussieht, steht komplett unter **F1 → Oberfläche**. Änderungen greifen beim Ziehen, und nichts auf dieser Seite berührt das Spiel.

| Regler | Wirkung | Auslieferung |
| --- | --- | --- |
| Themenfarbe | Schaltflächen, Tabs, Schieberegler, Häkchen und Rahmen. Sieben Voreinstellungen – Karmesinrot, Azurblau, Petrol, Smaragdgrün, Violett, Bernstein, Schiefer – plus ein Regenbogenfeld, das das Farbrad öffnet. | Azurblau |
| Panelrahmen | Eine dünne Linie in der Themenfarbe um das ganze Panel, mit eigener Stärke. | an, 1,4 px |
| Panelecken | Ein Rundungswert für Panel, Weichzeichnen und Rahmen, damit die drei nie auseinanderlaufen. | 8,5 px |
| Hintergrunddeckkraft | Wie deckend das Panel selbst ist, unabhängig von den Karten darin. | 65 % |
| Steuerelement-Deckkraft | Die Karte hinter jeder Option und die Kästchen darauf. Schieberegler behalten eine eigene Basis und werden nie zu massiven Balken. | 70 % |
| Textdeckkraft | Blendet nur den Text ab; Panel und Karten bleiben. | 100 % |
| Textschatten | Ein dunkler Umriss hinter jeder Glyphe, mit eigener Stärke – die günstige Versicherung für sehr transparente Panels. | an, 35 % |
| Hintergrund weichzeichnen | Zeichnet das Spiel hinter dem Panel in einem Viertel der Auflösung weich, die Kosten bleiben also auch auf integrierten GPUs gering. | an |

Das Panel zeichnet jetzt das Plugin selbst – deshalb ist der Rest möglich: Der Ziehgriff unten rechts ist eine einzige Klammer, die der Rundung folgt, und die Bildlaufleiste kommt nicht mehr von ImGui. Ein kurzer Griff, der mit der Steuerelement-Deckkraft verblasst, ohne graue Rinne und ohne schwarze Maske.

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

`LangVer` hält fest, in welcher Reihenfolge die Zahlen stehen. Eine `language.ini` aus einem älteren Build wird beim Laden automatisch umgestellt, die Datei muss also nicht gelöscht werden; seit der Änderung der Reihenfolge behalten nur Englisch, vereinfachtes und traditionelles Chinesisch ihre Zahl.

CJK-Glyphen stammen aus Systemschriften statt aus mitgelieferten Dateien, der Download bleibt also so groß wie beim Original-Plugin — die einzige eingebettete Schrift ist die lateinische, die das Original bereits enthielt. Lässt sich die Schriftkette einer Sprache nicht auflösen, wird diese Sprache im Dropdown ausgeblendet; ein unbekannter Wert in `language.ini` fällt auf Englisch zurück.

> **Zu den Übersetzungen.** Die Texte der Oberfläche und die Sprachfassungen dieser README wurden mit maschineller Übersetzung und KI-Sprachwerkzeugen entworfen und danach von Hand geprüft und korrigiert. Es sind keine professionellen Übersetzungen. Wenn eine Zeile in deiner Sprache falsch klingt, öffne ein Issue oder schick einen Pull Request.

## Installation

**Download:** nimm das `.zip` aus dem [neuesten Release](https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest) — es wird kein Build-Werkzeug gebraucht, es ist eine `dinput8.dll` zum Kopieren.

Voraussetzung ist die Steam-Fassung von 2014, Build `1.0.6` oder `1.1.0`, unter Windows 10 oder 11. Das Spiel ist 32-Bit; das Remake von 2023 wird nicht unterstützt.

1. Spiel schließen.
2. `Steam\steamapps\common\Resident Evil 4\Bin32` öffnen.
3. In diesen Ordner entpacken:
   - `dinput8.dll`
   - `dinput8.ini`
   - den kompletten Ordner `re4_tweaks`, inklusive `re4_tweaks/language.ini`
4. Spiel starten und **F1** drücken, um das Konfigurationsmenü zu öffnen.

Jede Option lässt sich auch von Hand in `dinput8.ini` ändern; die Datei erklärt sich selbst.

**Bestehende Installation aktualisieren** — nur `dinput8.dll` kopieren. Die Einstellungen liegen in `dinput8.ini`, die Sprachwahl in `re4_tweaks/language.ini`; beide entstehen beim ersten Start und gehören danach dir. Wer nur die DLL tauscht, behält alles Eingestellte, und Optionen, die ein Update hinzufügt, starten beim ersten Start mit ihrem neuen Standardwert. Die beiden Dateien im Zip sind die **Standardwerte**: wer das ganze Archiv darüber entpackt, setzt Einstellungen und Sprachwahl zurück.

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
