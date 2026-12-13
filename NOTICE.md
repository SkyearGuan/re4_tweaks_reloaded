# Notice

**RE4 Tweaks Reloaded is a modified version of `re4_tweaks`.**

- Original work: *re4_tweaks* — Copyright (C) 2021 nipkow
  <https://github.com/nipkownix/re4_tweaks>
- This repository is based on the upstream 1.9.1 source tree and is maintained independently.
- It is **not** the original software, and it is not published, endorsed or supported by the original author.
- It is not affiliated with, endorsed by, or licensed by Capcom. *Resident Evil 4* and all related assets are property of their respective owners. No game assets are distributed here.

## What was changed

A summary — the full list is in [CHANGELOG.md](CHANGELOG.md):

1. Added a localization layer (`dllmain/ImGuiI18n*.h`) covering the entire interface in eight languages, with per-language font atlases built from system fonts.
2. Translated item names, categories, costumes, difficulties, room names, flag categories and flag descriptions for Simplified Chinese, Traditional Chinese, Japanese and Korean.
3. Extended the search boxes so they match translated strings as well as the English originals.
4. Rewrote the text input path to accept IME input on an ANSI window.
5. Replaced the background update checker with one that runs only when it is asked to, from the About page. Nothing contacts the network at startup.
6. Added an About page (version, credits, update check, issue tracker), and rebuilt the menu layout: page headings, bold labels, dimmed descriptions, a fixed content width that never shifts when a scrollbar appears.
7. **Restarted the version numbering at 2.0.0**, so this fork counts its own releases from there instead of continuing upstream's `1.9.1`, and reorganized the build tree (vendored third-party libraries, `tools/i18n/` translation pipeline).

## Translations

The interface strings, the game-data tables (item, room and flag names) and the localized READMEs were
drafted with machine translation and AI language tools, then reviewed and corrected by hand. They are
not the work of professional translators, and the maintainer does not speak all eight languages.

Corrections from native speakers take priority over any other kind of report. Open an issue or send a
pull request against the column for your language in `tools/i18n/data/strings.tsv`.

## Third-party components

`external/`, `dxvk/` and `includes/` contain code from other projects, each under its own license. Their copyright notices are kept in place. See the Credits section of the [README](README.md) for the list.

The license of the original project is reproduced verbatim in [LICENSE](LICENSE) and must not be removed or altered.
