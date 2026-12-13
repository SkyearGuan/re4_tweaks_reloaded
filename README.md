<div align="center">

# RE4 Tweaks Reloaded

**Bug fixes, display tweaks and a fully localized UI for the UHD port of Resident Evil 4.**

[![Download](https://img.shields.io/github/v/release/SkyearGuan/re4_tweaks_reloaded?style=flat-square&label=download&color=2ea44f)](https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest)
[![Build](https://github.com/SkyearGuan/re4_tweaks_reloaded/actions/workflows/ci.yml/badge.svg)](https://github.com/SkyearGuan/re4_tweaks_reloaded/actions/workflows/ci.yml)
[![Platform](https://img.shields.io/badge/platform-Windows%20x86-lightgrey?style=flat-square)](#installation)
[![Languages](https://img.shields.io/badge/languages-8-orange?style=flat-square)](#languages)
[![License](https://img.shields.io/badge/license-zlib--style-green?style=flat-square)](LICENSE)

[English](README.md) · [简体中文](docs/readme/README.zh-CN.md) · [繁體中文](docs/readme/README.zh-TW.md) · [日本語](docs/readme/README.ja.md) · [한국어](docs/readme/README.ko.md) · [Español](docs/readme/README.es.md) · [Français](docs/readme/README.fr.md) · [Deutsch](docs/readme/README.de.md)

</div>

---

## About

RE4 Tweaks Reloaded is an independent continuation of [re4_tweaks](https://github.com/nipkownix/re4_tweaks) by **nipkownix**, started from the 1.9.1 source.

The fixes and tweaks are the ones the original plugin already had; that list is further down and was not rewritten. What this fork adds is localization: a translated interface, glyph rendering per language, and text input that accepts IMEs.

The project is not affiliated with Capcom. It ships no game assets: it is a single `dinput8.dll` that hooks into the game at runtime.

It is a one-person project, so a reply can take a few days.

## What's new in 2.1

| Change | Detail |
| --- | --- |
| **Korean interface** | A Korean column was added to every translation table. The menu, the trainer item list, room names and flag descriptions now switch to 한국어 along with the other seven languages. |
| **About page** | A new page in the left sidebar: version, what the plugin does, author, license, upstream credit, and buttons for checking updates, opening the repository and reporting an issue. |
| **Update check that works** | It reads `releases/latest` directly and follows the redirect itself; if the network is out it gives up on a timeout and says so. A newer version opens a dialog with a download link, otherwise the page says you are up to date. |
| **Clearer hierarchy** | Larger title with the version on its own line, bold tab labels, a heading and a rule at the top of every page, and descriptions in a softer grey. |
| **Font size buttons removed** | The `+` / `-` control in the top-left corner stuttered and distorted the layout. It is gone, along with the `FontSizeScale` setting. |
| **Fixed language order** | English, 简体中文, 繁體中文, 日本語, 한국어, Español, Français, Deutsch — one order for the dropdown and for `language.ini`. |

## What's new in 2.0

| Change | Detail |
| --- | --- |
| **Complete UI localization** | Every menu, option, tooltip, trainer page, flag editor and debug window is translated into English, 日本語, 简体中文, 繁體中文, Español, Français and Deutsch. |
| **Glyphs per language** | Each language is drawn with its own system font (微软雅黑 for Simplified, 微軟正黑體 for Traditional, 游ゴシック for Japanese) instead of one shared CJK typeface. |
| **Localized game data** | Item and weapon names, category filters, costumes, difficulty names, all 352 room names, flag categories and flag descriptions are translated for Chinese and Japanese. |
| **Multilingual search** | Every search box matches the English original *and* the translations at once. Type `Water`, `水面` or `水面の` and you get the same row. |
| **IME input fixed** | Chinese and Japanese text entered through an IME is decoded as Unicode instead of being read one byte at a time. Both DBCS byte pairs and full code points are handled. |
| **No background network access** | The old auto-updater is gone. The only outbound request is the "Check for updates" button on the About page, and it only fires when pressed. |

## Screenshots

<p align="center">
  <a href="docs/images/menu-zh-cn.webp"><img src="docs/images/menu-zh-cn.webp" width="32%" alt="Simplified Chinese configuration menu"></a>
  <a href="docs/images/menu-ja.webp"><img src="docs/images/menu-ja.webp" width="32%" alt="Japanese configuration menu"></a>
  <a href="docs/images/trainer-zh-cn.webp"><img src="docs/images/trainer-zh-cn.webp" width="32%" alt="Localized trainer with translated item names"></a>
</p>

## Languages

The interface language is chosen in the in-game menu (**F1 → Language**) and stored in `re4_tweaks/language.ini`:

```ini
[IMGUI]
Language=0
LangVer=3
```

| Value | Language | Font used for CJK glyphs |
| --- | --- | --- |
| `0` | English *(default)* | — |
| `1` | 简体中文 | 微软雅黑 / 黑体 / 等线 / 宋体 |
| `2` | 繁體中文 | 微軟正黑體 / 細明體 |
| `3` | 日本語 | 游ゴシック / Meiryo / MS ゴシック |
| `4` | 한국어 | 맑은 고딕 / 굴림 / 바탕 |
| `5` | Español | — |
| `6` | Français | — |
| `7` | Deutsch | — |

The values changed in 2.1. An older `language.ini` is migrated automatically through its `LangVer` key, so the file does not have to be deleted: English, Simplified and Traditional Chinese kept their numbers, while Japanese, Spanish, French and German moved.

CJK glyphs come from system fonts instead of bundled files, so the download stays the same size as the original plugin. The only embedded typeface is the Latin one upstream already shipped. If a language's font chain cannot be resolved, that language is hidden from the dropdown, and an unknown value in `language.ini` falls back to English.

> **About the translations.** The interface text and the localized versions of this README were drafted with machine translation and AI language tools, then reviewed and edited by hand. They are not professional translations. If a line reads wrong in your language, an issue or a pull request is welcome.

## Installation

**Download:** grab the `.zip` from the [latest release](https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest). No build tools are needed; it is a drop-in `dinput8.dll`.

Requires the Steam release of **Resident Evil 4 (2005) / UHD** on Windows 10 or 11. The game itself is 32-bit.

1. Close the game.
2. Open `Steam\steamapps\common\Resident Evil 4\Bin32`.
3. Extract into that folder:
   - `dinput8.dll`
   - `dinput8.ini`
   - the whole `re4_tweaks` folder, including `re4_tweaks/language.ini`
4. Start the game and press **F1** to open the configuration menu.

Every option can also be edited by hand in `dinput8.ini`; the file documents itself.

**Linux / Proton** — add this to the game's launch options:

```
WINEDLLOVERRIDES="dinput8=n,b" %command%
```

**Running another `dinput8.dll` mod** — plugins cannot share a file name. If you also use Raz0r's *Ultimate Trainer Companion* or any other `dinput8` mod, rename this one to `winmm.dll` or `xinput1_3.dll` and rename its ini to match.

**Uninstalling** — delete `dinput8.dll`, `dinput8.ini` and the `re4_tweaks` folder. Saves and game settings are untouched.

## Features

Everything from the original plugin is still here.

<details>
<summary><b>Display &amp; performance</b></summary>

- Increase FOV
- Fix ultrawide aspect ratio (21:9 and 32:9)
- Remove black bars in 16:10
- Fix DPI scaling and high-DPI resolution issues
- Disable V-Sync
- Fix the fullscreen black screen issue on non-60 Hz displays
- Fix blurry image (vertex buffer precision)
- Disable film grain
- Enable GC blur and GC scope blur
- Borderless window mode
- Replace the frame limiter with a lower-CPU-usage one
- Vulkan renderer through DXVK
- Multithreaded DirectX 9 fixes
- EnableFastMath, PrecacheModels, RaiseVertexAlloc, RaiseInventoryAlloc
</details>

<details>
<summary><b>Input</b></summary>

- Mouse turning (RE5-style)
- Raw mouse input
- Keyboard and mouse item flipping in the inventory
- Jet Ski tricks with keyboard and mouse
- Rebindable QTE keys with matching on-screen prompts
- Controller sensitivity and XInput deadzone control
- Detach camera from aim, fix sniper zoom and sniper focus
- Fix the "Retry/Load" mouse selector bug
- Allow reloading without aiming
- Sprint toggle
</details>

<details>
<summary><b>Gameplay, fixes &amp; restoration</b></summary>

- 60 FPS fixes (falling items, doors, drawers, QTE timing, backwards turn, Ashley physics)
- Override laser color, including Rainbow Laser
- Restore pickup screen transparency
- Disable the broken Filter03 orange tint
- Separate music / SFX / cutscene volume sliders
- Restore demo videos
- NTSC mode
- Skip intro logos
- Ashley's Japanese-only fixed camera angles
- Leon's mafia outfit in cutscenes
- Violence level override, silent armored Ashley, Ashley suplex
- Quickturn while holding the Matilda
- Key icon fallback for non-US keyboard layouts
- Savegame transfers (SteamID check removed)
- 4GB patch applied automatically
</details>

<details>
<summary><b>Modding &amp; debug</b></summary>

- Enable the unused in-game debug menu ("tool menu") with extra entries
- ModExpansion hooks (enemy speed and scale on spawn)
- Command-line parameter support
- Ditman glitch fix
- Disable QTE / automatic QTE mashing
- High resolution SFD movie support
- **Trainer** — health, ammo, item manager, flag editor, room jump and more, now fully translated
</details>

## Building from source

Visual Studio 2022 with the **Desktop development with C++** workload is required.

```bat
git clone https://github.com/SkyearGuan/re4_tweaks_reloaded.git
cd re4_tweaks_reloaded
msbuild re4_tweaks.sln /p:Configuration=Release /p:Platform=Win32 /p:PostBuildEventUseInBuild=false
```

The build produces `Release\dinput8.dll`. To assemble a distributable folder:

```bat
copy settings\settings.ini dinput8.ini
xcopy /E /I dist\Bin32\re4_tweaks Release\re4_tweaks
```

All third-party libraries are vendored under `external/`, so no submodule initialisation is needed. `dllmain/gitparams.h` is generated from the current git revision during the build and is not tracked.

Translations are never edited in the generated header. The single source of truth is `tools/i18n/data/strings.tsv`; after editing it, run:

```powershell
pwsh -File tools/i18n/generate.ps1
```

The script checks every `printf` placeholder against the English original and rewrites `dllmain/ImGuiI18n.h`. Column layout and the steps for adding a language are in [docs/LANGUAGES.md](docs/LANGUAGES.md).

Publishing a new version (version bump, tag, package) is described in [docs/RELEASING.md](docs/RELEASING.md).

## Known limitations

- The codebase is based on upstream **1.9.1**. Upstream commits after that release are not merged yet.
- Glyph rendering depends on system fonts. On a Windows install stripped of CJK fonts, those languages cannot be selected.
- The IME candidate window does not follow the text field, and the composition string only appears after it is committed. That is a limitation of the immediate-mode UI layer, not of the translations.
- Tested on Windows 10 and 11 with the Steam release. Other store versions are untested.

## Credits

- **nipkow / [nipkownix](https://github.com/nipkownix)** — author of the original [re4_tweaks](https://github.com/nipkownix/re4_tweaks).
- **[emoose](https://github.com/emoose)** — the reverse engineering and research behind most of the fixes.
- **MeganGrass** — reverse engineering assistance.
- Every upstream contributor whose patches are still part of this tree.

Bundled third-party code: [Dear ImGui](https://github.com/ocornut/imgui), [spdlog](https://github.com/gabime/spdlog), [SimpleIni](https://github.com/brofield/simpleini), [DirectXMath](https://github.com/microsoft/DirectXMath), [nlohmann/json](https://github.com/nlohmann/json), [injector](https://github.com/thelink2012/injector), [ModUtils](https://github.com/CookiePLMonster/ModUtils), [Logging](https://github.com/elishacloud/Logging), [ImGuiFileDialog](https://github.com/aiekick/ImGuiFileDialog), [freetype](https://freetype.org/), [miniz](https://github.com/richgel999/miniz), [DXVK](https://github.com/doitsujin/dxvk).

## License

Released under the same zlib-style license as the original project — see [LICENSE](LICENSE). This is a modified version of re4_tweaks; the changes are documented in [CHANGELOG.md](CHANGELOG.md) and [NOTICE.md](NOTICE.md), as the license requires.
