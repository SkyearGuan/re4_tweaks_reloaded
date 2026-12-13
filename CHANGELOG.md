# Changelog

All notable changes to this project are documented here.
The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and the project uses a three-part version number.

## [2.0.0] — 2025

The release that turns re4_tweaks into a multilingual plugin. Based on upstream **1.9.1** (`7cfcf5c`).

### Added

- **Seven-language interface** — English, 日本語, 简体中文, 繁體中文, Español, Français and Deutsch. 635 translated strings covering the configuration menu, every option title and tooltip, the console, the trainer, the flag editor and all debug windows.
- **Per-language font slots** — each language builds its own glyph atlas from a chain of system fonts: 微软雅黑 / 黑体 / 等线 / 宋体 for Simplified, 微軟正黑體 / 細明體 for Traditional, 游ゴシック / Meiryo / MS ゴシック / BIZ UDゴシック for Japanese. The Latin layer keeps the font upstream already embedded. No CJK font file is shipped.
- **Localized game data** — 275 item and weapon names, 15 item categories, costumes and difficulty names, 352 room names, 12 flag categories and 81 flag descriptions, translated for Simplified, Traditional and Japanese.
- **Multilingual search** — every search box in the config menu, trainer and item manager matches the English original and the translations of the current language, so either spelling finds the row.
- **`re4_tweaks/language.ini`** — stores the selected language (`[IMGUI] Language=0..6`) separately, so `dinput8.ini` stays byte-identical to the upstream default.
- `tools/i18n/` — the translation data (`strings.tsv`), the header template and `generate.ps1`, which rebuilds `dllmain/ImGuiI18n.h` and validates every `printf` placeholder against the English source.

### Changed

- Option titles, tooltips and on-screen prompts are now resolved per frame instead of being cached as static text, so switching language takes effect immediately.
- Widget widths that were previously measured from English strings are measured from the translated text, preventing sliders and combo boxes from overlapping in longer languages.
- Version is now `2.0.0` and is displayed as three parts in the menu title.

### Removed

- The online update checker — `AutoUpdater.cpp` / `AutoUpdater.h`, the background thread started from `dllmain.cpp`, the update window drawing code, and the `NeverCheckForUpdates` setting. The DLL no longer references `api.github.com` and performs no outbound requests.

### Fixed

- **Chinese and Japanese input in text fields** produced Latin garbage (`Äã` instead of 你). The `WM_CHAR` handler no longer assumes one byte per character: full Unicode code points are accepted as-is, and for ANSI windows DBCS lead bytes are paired and converted through the system code page before being appended.
- Room names showed `?` when the interface language had been English at startup. Each language slot now collects glyphs from its own column instead of the currently selected language's column.
- Special-room names (`*` suffix) and single-word room names were missing from the translation table.
- Icon glyphs were registered from a stack-allocated range array that ImGui read after it went out of scope, which dropped every icon from the atlas.
- Option titles and the configuration menu header were drawn with a font that did not match the selected language, causing some characters to fall back to a smaller face.
- A Spanish option was left in Simplified Chinese (`服裝`), and full-width parentheses in the Spanish, French and German strings were replaced with half-width ones.

## [1.9.1]

Upstream baseline by nipkow. See the [original changelog](https://github.com/nipkownix/re4_tweaks/blob/master/README.md).
