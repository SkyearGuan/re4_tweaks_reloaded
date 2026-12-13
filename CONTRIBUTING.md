# Contributing

Thanks for taking the time to help. Bug reports, translations and patches are all welcome.

## Reporting a bug

Open an issue and include:

- The version, which is under the menu title and again on the About page (`RE4 Tweaks Reloaded`, version on the line below).
- Your interface language, Windows version and whether the game is the Steam release.
- What you expected and what happened instead.
- A screenshot if the problem is visual.
- `Bin32\dinput8.log` if the game crashed or the plugin failed to load.

Before reporting a crash, check the [RE4HD known issues page](https://www.re4hd.com/?p=9454) and verify your game files — most load failures come from a corrupt install, not from the plugin.

## Translating

All UI strings live in one file: [`tools/i18n/data/strings.tsv`](tools/i18n/data/strings.tsv).

1. Edit the column for your language. Columns are `id`, `en`, `zh-CN`, `zh-TW`, `ja`, `ko`, `es`, `fr`, `de`, separated by tab characters.
2. Keep every `%s`, `%d` and `%%` exactly as it is in the English column; the generator refuses to build otherwise.
3. Do not append anything to a translation — widget identifiers are added automatically.
4. Regenerate the headers and commit them along with the TSV:

```powershell
pwsh -File tools/i18n/generate.ps1
pwsh -File tools/i18n/gen_filter_extra.ps1
```

The second one rebuilds the search aliases from the strings each option actually draws, so a retranslated line stays findable by typing what you now see on screen. Run it even when you only touched one cell; it is fast and it fails loudly rather than shipping a dead alias.

5. Build and check the menu in the game, then open a pull request.

Things that are intentionally **not** translated:

- Internal symbol names (`SPF_CAMERA`, `SYS_SOFT_RESET`, flag identifiers) — they have to match community documentation.
- Memory addresses, IDs, room numbers such as `Ch.2R-01`, and the nine developer easter-egg room names.
- Weapon and item names in Spanish, French and German, which the community uses in English.

Adding a whole new language touches more than the TSV: the enum in `ImGuiI18n.h`, a font chain in `ImGuiI18nFonts.h` and the language name table. [docs/LANGUAGES.md](docs/LANGUAGES.md) walks through it.

The translations that ship today started as machine translation drafts and were corrected by hand, so
mistakes are expected. A native speaker who fixes one line is more useful than a paragraph of feedback:
edit the cell, run the generator, open the pull request.

## Where things live

- `dllmain/`: the plugin. `ImGuiI18n*.h` are the translation tables.
- `external/`, `dxvk/`: third-party code (ImGui, freetype, spdlog, DXVK and friends). It is vendored
  rather than pulled in as submodules, so a clone builds with one command and no `--recursive` step.
  Documentation, test suites and Vulkan codegen data were removed from them, which keeps the tree
  readable without touching anything that gets compiled.
- `dist/`, `settings/`: the files that ship next to the DLL.
- `docs/`, `tools/i18n/`: project notes and the translation generator.

## Code contributions

- Target the existing toolchain: Visual Studio 2022, platform toolset `v143`, `Win32` configuration, C++17.
- Keep the diff focused. A fix for one feature should not reformat unrelated files.
- Do not add new third-party dependencies; the ones already vendored are enough.
- Make sure `msbuild re4_tweaks.sln /p:Configuration=Release /p:Platform=Win32` succeeds before opening a pull request.
- Describe what the change does and how you verified it. "Compiles" is not verification for anything that changes behaviour — say what you tested in the game.

## Commit messages

Short imperative subject line, then a body explaining the reason for the change if it is not obvious. Mention the affected subsystem (`Trainer:`, `i18n:`, `input:`, `Settings:`).

## Scope

The project is a continuation of `re4_tweaks` and stays inside its remit: fixes and tweaks for the 2014 Steam release of Resident Evil 4 (build `1.0.6` / `1.1.0`, sold as *Ultimate HD Edition*, now listed as *Resident Evil 4 (2005)*), plus localization. Content mods, texture packs and model replacements belong in their own projects. The 2007 PC port and the 2023 remake are out of scope.
