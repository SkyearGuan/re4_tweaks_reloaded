<div align="center">

# RE4 Tweaks Reloaded

**Bug fixes, display tweaks and a fully localized UI for the 2014 Steam release of Resident Evil 4.**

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

The fixes and tweaks are the ones the original plugin already had; that list is further down and was not rewritten. What this fork adds is localization — a translated interface, glyph rendering per language, and text input that accepts IMEs — plus an About page with a version check, and a menu rebuilt for readability.

The project is not affiliated with Capcom. It ships no game assets: it is a single `dinput8.dll` that hooks into the game at runtime.

It is a one-person project, so a reply can take a few days.

## The game this targets

One release only: the Windows version Capcom put on Steam in February 2014, **app 254700**. It shipped as **Resident Evil 4 Ultimate HD Edition** and was renamed in the Steam store to **Resident Evil 4 (2005)** on 22 December 2022; the Japanese and Korean storefronts list it as **Biohazard 4 (2005)**. Modders usually just say *RE4 UHD*.

It is not the 2007 PC port, not the 2011 Xbox 360 / PlayStation 3 remaster and not the 2023 remake — the DLL hooks `bio4.exe` inside `Bin32` and has nothing to attach to anywhere else.

**Supported game builds:** `1.0.6`, the 2014 build, and `1.1.0`, the February 2018 update, including the Japanese `1.0.6j`, the censored German `1.0.6g` and the debug build. The version is read from the string the title screen prints. Any other build, such as the old `1.0.2`, gets a "This version of Resident Evil 4 is not supported" dialog and the DLL turns itself off instead of hooking blindly.

## What's different from 1.9.1

Every fix and tweak the original plugin had is still here; the full list is under [Features](#features). On top of that, this build adds:

| Change | Detail |
| --- | --- |
| **Eight-language interface** | English, 简体中文, 繁體中文, 日本語, 한국어, Español, Français and Deutsch. The menu, every option and tooltip, the console, the trainer, the flag editor and every debug window are translated. |
| **Glyphs per language** | Each language draws from its own chain of system fonts (微软雅黑 for Simplified, 微軟正黑體 for Traditional, 游ゴシック for Japanese, 맑은 고딕 for Korean) instead of one shared CJK typeface, so no font file is shipped. |
| **Localized game data** | 275 item and weapon names, 15 item categories, costumes, difficulty names, 359 room names, 12 flag categories and 81 flag descriptions. |
| **Multilingual search** | Every search box matches the English original and the translation, so `Water`, `水面` or `물` all find the same row. |
| **IME input** | Chinese, Japanese and Korean text typed through an IME is read as Unicode instead of byte by byte. |
| **About page** | Version, author, license and upstream credit, with buttons for checking updates, opening the repository and reporting an issue. |
| **Network only on request** | The old background updater is gone; the only outbound request is the one the About page makes when its button is pressed. |
| **Menu readability** | Larger title with the version on its own line, bold sidebar labels, a heading and a rule at the top of every page, descriptions in a softer grey. The `+` / `-` font-size control is removed: it stuttered on every press and distorted the layout. |
| **Appearance you can tune** | A new **Interface** page: panel, card and text opacity as three separate sliders, a text shadow with its own strength, real background blur, eight theme colours with a full picker for the last one, rounded panel corners and an optional outline. |
| **Live, and reversible** | Every control on that page changes the menu as you drag — no restart, no reload — and one button puts the whole set back to the shipped look. |

## Appearance

Everything the menu looks like lives on **F1 → Interface**. Changes land as you drag the slider, and nothing on that page touches the game itself.

| Control | What it does | Ships at |
| --- | --- | --- |
| Theme colour | Buttons, tabs, sliders, check marks and the outline. Seven presets — Crimson, Azure, Teal, Emerald, Violet, Amber, Slate — plus a rainbow swatch that opens a hue-wheel picker. | Azure |
| Panel outline | A thin frame in the theme colour around the whole panel, with its own width. | on, 1.4 px |
| Panel corners | One rounding value shared by the panel, the blur layer and the outline, so the three can never drift apart. | 8.5 px |
| Panel opacity | How solid the panel itself is, independent of the cards inside it. | 65% |
| Control opacity | The card behind every option and the boxes on it. Sliders keep a base of their own so they never turn into solid bars. | 70% |
| Text opacity | Fades the text only; the panel and the cards stay where they are. | 100% |
| Text shadow | A dark outline behind every glyph, with its own strength — the cheap way to keep a very transparent panel readable. | on, 35% |
| Blur background | Blurs the game behind the panel at a quarter of the resolution, so the cost stays negligible even on integrated graphics. | on |

The panel paints itself, which is what makes the rest possible: the resize grip in the bottom-right corner follows the corner radius as one continuous bracket, and the scrollbar is drawn by the menu instead of ImGui — a short handle that fades with the control opacity, with no grey trough and no black mask behind it.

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

`LangVer` records which order the numbers follow. A `language.ini` written by an older build is migrated automatically on load, so the file never has to be deleted; since the order changed, only English, Simplified Chinese and Traditional Chinese keep their numbers.

CJK glyphs come from system fonts instead of bundled files, so the download stays the same size as the original plugin. The only embedded typeface is the Latin one upstream already shipped. If a language's font chain cannot be resolved, that language is hidden from the dropdown, and an unknown value in `language.ini` falls back to English.

> **About the translations.** The interface text and the localized versions of this README were drafted with machine translation and AI language tools, then reviewed and edited by hand. They are not professional translations. If a line reads wrong in your language, an issue or a pull request is welcome.

## Installation

**Download:** grab the `.zip` from the [latest release](https://github.com/SkyearGuan/re4_tweaks_reloaded/releases/latest). No build tools are needed; it is a drop-in `dinput8.dll`.

Requires the 2014 Steam release, game build `1.0.6` or `1.1.0`, on Windows 10 or 11. The game is 32-bit; the 2023 remake is not supported.

1. Close the game.
2. Open `Steam\steamapps\common\Resident Evil 4\Bin32`.
3. Extract into that folder:
   - `dinput8.dll`
   - `dinput8.ini`
   - the whole `re4_tweaks` folder, including `re4_tweaks/language.ini`
4. Start the game and press **F1** to open the configuration menu.

Every option can also be edited by hand in `dinput8.ini`; the file documents itself.

**Updating an existing install — copy `dinput8.dll` only.** Your settings live in `dinput8.ini` and your language choice in `re4_tweaks/language.ini`; both are created on first run and then owned by you. Replacing the DLL keeps every value you ever set, and any option an update adds simply starts at its new default the first time you run it. The copies in the zip are the *defaults*: extracting the whole archive over an existing install resets your settings and your language back to factory.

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
