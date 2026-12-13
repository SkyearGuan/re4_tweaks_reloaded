# Localization

Everything the player sees in the plugin comes from one of these headers in `dllmain/`:

| Header | Contents | Edited how |
| --- | --- | --- |
| `ImGuiI18n.h` | 684 UI strings: menu labels, option titles, tooltips, console, trainer, flag editor, debug windows | `tools/i18n/data/strings.tsv` + `tools/i18n/generate.ps1` |
| `ImGuiI18nItems.h` | 275 item and weapon names, 15 category names | edit the arrays in place |
| `ImGuiI18nGameData.h` | 359 room names, 81 flag descriptions, 12 flag categories | edit the table rows in place |
| `ImGuiI18nFilter.h` | hand-written search aliases: extra spellings for each filtered option, used as a fallback | edit the candidate arrays in place |
| `ImGuiI18nFilterExtra.h` | generated search aliases: the text each filtered row actually draws, in all seven translations | `tools/i18n/data/strings.tsv` + the menu source, via `tools/i18n/gen_filter_extra.ps1` |
| `ImGuiI18nFonts.h` | font chains and rasterisation scaling per language | edit by hand |

Two of them are generated, and both generators are worth running after any translation change. `ImGuiI18n.h` has one because a mistake there is silent and costly (sorted ids, escaped Unicode, `printf` placeholders). `ImGuiI18nFilterExtra.h` has one because it is derived from the source and would be wrong within a day if anybody maintained it by hand. The other three are plain arrays that can be read and edited directly.

## How a lookup works

```cpp
ImGui::Text(Tr("Increase FOV"));         // translated, with a widget id appended
ImGui::Text(TrPlain("Increase FOV"));    // translated, no widget id
```

The **English string is the key**. `Tr` walks `kImGuiI18nTable` for an exact match, then returns column `nLang - 1`:

```
column 0 = 简体中文     column 3 = 한국어      column 6 = Deutsch
column 1 = 繁體中文     column 4 = Español
column 2 = 日本語       column 5 = Français
```

If the key is missing, or the current language is English, the original string is returned unchanged. That is why a partially translated table degrades into English instead of showing blank labels. It also means a typo in the key silently does nothing, so always copy the exact string out of the source.

Strings are stored as UTF-8 **octal escapes** (`"\346\227\245"` for 日). The generated header stays pure ASCII, so no code page or editor setting can corrupt it, and the project keeps compiling on machines with a non-UTF-8 locale. `generate.ps1` does the escaping; never type escapes by hand.

## How a search box matches

Every filtered option calls `ImGuiI18n_FilterMatch(szKey, filter)` once per frame, and the key it passes is the name used in the code, not necessarily the text on screen. The check runs in this order:

1. **What the row is drawing right now.** `TrPlain(szKey)`, and every `Tr` / `TrPlain` / `ImGui_Desc*` string inside that option's block. This exists because a row's label often comes from a different key than the filter key — `FixWaterScaling` draws `ImproveWater`, so a hand-written list of candidates for `FixWaterScaling` used to miss the words the user could actually see.
2. **The hand-written candidates** in `ImGuiI18nFilter.h`, kept as a fallback for spellings nobody would think of.
3. **The generated candidates** in `ImGuiI18nFilterExtra.h`, which carry the whole `strings.tsv` row for the option in all seven translations.

Matching is substring based, so `Water`, `水面` and `물` all reach the same row. If you add, rename or retranslate an option, re-run both generators: an alias that matches nothing fails silently, it does not warn.

## Editing a UI string

1. Open `tools/i18n/data/strings.tsv`. One row per string: `id`, then `en`, `zh-CN`, `zh-TW`, `ja`, `ko`, `es`, `fr`, `de`, separated by tabs. The column order follows the language order, so the file reads in the same sequence as the dropdown.
2. Change the cell for your language. Keep placeholders (`%s`, `%d`) exactly as in the English cell, and never append `##` — the widget id is added by `Tr` at runtime.
3. Run:

```powershell
pwsh -File tools/i18n/generate.ps1
```

The script validates every placeholder, refuses to write on a mismatch, and rewrites `dllmain/ImGuiI18n.h`.

Adding a **new** UI string means adding it in code as `Tr("New English string")`, then adding a row with a new unused id. Any id that is not yet in the file is free; ids are only a stable way to keep rows from being merged by accident.

## Editing item, room or flag text

These tables are keyed by position (items) or by the English original (rooms, flags), so the rule is simple: keep the row count and the `en` column untouched, and only replace the translation cells.

```cpp
static const ImGuiI18nRoomEntry kImGuiI18nRoomTable[] =
{
    { "Water Processing", "水处理厂", "水處理廠", "水処理場" },
    ...
};
```

The `en` field is matched against the string the game returns at runtime, character for character — trailing spaces included. If a room name shows up in English while the interface is Chinese, the key is not an exact match.

## Fonts

`ImGuiI18nFonts.h` builds one glyph atlas per language slot. Each slot is a chain of system fonts: the first one is primary, the rest fill in missing glyphs. No CJK font is bundled (only the Latin face that upstream already embedded), so the download stays small and there is no extra font licensing question.

```cpp
static const char* const aKoFonts[] =
{
    "C:\\Windows\\Fonts\\malgun.ttf",   // 맑은 고딕
    "C:\\Windows\\Fonts\\gulim.ttc",    // 굴림
    ...
};

static const char* const aZhCnFonts[] =
{
    "C:\\Windows\\Fonts\\msyh.ttc",   // 微软雅黑
    "C:\\Windows\\Fonts\\simhei.ttf", // 黑体
    ...
};
```

Two details worth knowing before touching this file:

- Do not let the Latin layer claim the kana block (`U+3000`–`U+30FF`). If the small built-in Latin font owns kana while a CJK font draws the kanji, Japanese ends up with two visibly different glyph sizes on the same line.
- `aSlotRasterScale` shrinks a slot at rasterisation time to even out how "full" different fonts look at the same point size. Japanese is at `0.86` because 游ゴシック fills its em box far more than 微软雅黑 does; Korean is at `0.97`, a little under 1.0 because 맑은 고딕 sits slightly wide next to the Latin face.

The atlas is 2048×2048 at the default font size (4096 wide above 24 px). If you add a lot of new strings with rare characters, check `io.Fonts->TexDesiredWidth` and that the atlas does not overflow.

## Language order and `LangVer`

The enumerator order in `I18N_LANG_*` is both the dropdown order and the column index, so moving a language around rewrites what stored settings mean. `re4_tweaks/language.ini` carries a `LangVer` key for that reason: when the order changes, bump `LangVer` and add the old number-to-new number mapping to `LoadMenuLanguage`, which then rescans the file on the next start. 2.1 uses `LangVer=3`; files with no key, or with a lower one, are remapped instead of being taken at face value.

## Adding a language

1. Add the enumerator to `ImGuiI18nLanguage` in the **template**, `tools/i18n/template/head.txt`, before `I18N_LANG_COUNT`. Order matters: it is both the column index and the dropdown order.
2. Add a column to every row of `strings.tsv`, then add the extra cell to `generate.ps1` (the `$cells` array and the `columns` validation list) and to `kI18nLanguageNames` in the template.
3. Add a font chain and a raster scale in `ImGuiI18nFonts.h`, and map the new slot to `I18N_FONT_SLOT_*`.
4. Add the language name to `kI18nLanguageNames` (it is generated from the template, so edit it there).
5. Translate the columns in `ImGuiI18nItems.h`, `ImGuiI18nGameData.h` and `ImGuiI18nFilter.h`, or leave them empty to fall back to English.
6. Run both generators (`generate.ps1`, then `gen_filter_extra.ps1`), build, and check the dropdown. A language whose font chain cannot be resolved on the test machine is hidden from the list at runtime.

Untranslated cells fall back to English rather than to another language, so a half-finished language is usable.

## What is deliberately left in English

- Internal identifiers: `SPF_CAMERA`, `SYS_SOFT_RESET`, `bVerboseLog` and the rest of the flag symbols. They appear in community guides and cheat tables; renaming them in the UI would break cross-referencing.
- Memory addresses, IDs, and room numbers such as `Ch.2R-01`.
- The nine developer easter-egg room names (people's names).
- Controller-facing presets in the depth/blur filters (`NEAR`, `NORMAL`, `Filter01`), which are the game's own preset names.
- Item and weapon names in Spanish, French and German: those communities use the English names.
