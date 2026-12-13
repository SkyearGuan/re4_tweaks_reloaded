# Translation pipeline

Two headers are generated and neither is edited by hand:

- `dllmain/ImGuiI18n.h` — every UI string.
- `dllmain/ImGuiI18nFilterExtra.h` — the search aliases for the 98 filtered options.

```
tools/i18n/
├── data/strings.tsv          every UI string, one row each
├── template/head.txt         everything above the table (enum, helpers, Tr/TrPlain)
├── template/tail.txt         everything below it (lookup, search matching, glyph hooks)
├── generate.ps1              validates the TSV and writes dllmain/ImGuiI18n.h
└── gen_filter_extra.ps1      reads the TSV plus the menu source, writes ImGuiI18nFilterExtra.h
```

## Why a generator

Three things make this table easy to break by hand:

- **Encoding.** The header stores every non-ASCII character as a UTF-8 octal escape, so it stays pure ASCII and cannot be corrupted by an editor's code page, a compiler flag or a git conversion. Nobody should type `"\346\227\245"` manually.
- **Placeholders.** A missing `%s` in one of seven translations is a crash or a garbled line at runtime, not a compile error. The generator compares the placeholder set of every translation against the English original and refuses to write the file when they differ.
- **Widget ids.** `Tr()` appends `##english-key` to keep ImGui ids stable across languages. A translation that already contains `##` would silently break the id, so the generator rejects it.

## Row format

Tab-separated, one row per string, no header row inside the data (the leading `#` lines are comments and are skipped):

```
id <TAB> en <TAB> zh-CN <TAB> zh-TW <TAB> ja <TAB> ko <TAB> es <TAB> fr <TAB> de
```

- `id` — stable integer. Rows are sorted by it; a gap is fine, a duplicate is rejected.
- `en` — the key. It must match the literal used in the code (`Tr("...")`) character for character.
- The column order in the generated C++ is `zh-CN, zh-TW, ja, ko, es, fr, de`, matching the dropdown and the enum.

## Usage

```powershell
pwsh -File tools/i18n/generate.ps1

# or point it at a different checkout
pwsh -File tools/i18n/generate.ps1 -RepoRoot D:\code\re4_tweaks_reloaded
```

Output on success:

```
rows:       654
placeholders: ok
written:    ...\dllmain\ImGuiI18n.h
```

On a placeholder mismatch it prints one line per problem and exits without touching the header, so the tree stays buildable.

## Search aliases

`gen_filter_extra.ps1` exists because a search box has to match what is on screen, and what is on screen is not always the string the filter key names. For each `ImGuiI18n_FilterMatch` call it reads the `Tr` / `TrPlain` / description strings in that block, looks them up in `strings.tsv`, and registers the whole row in every translation. Hand-written candidates in `dllmain/ImGuiI18nFilter.h` stay as a fallback.

```powershell
pwsh -File tools/i18n/gen_filter_extra.ps1
```

Run it after touching any translation or renaming an option. It prints how many keys have candidates per language; a key with no Korean or Japanese candidate is worth a look, but a pure-kanji Japanese string will not trip the kana check and that warning is a false positive.

## Adding a language

The language list is part of `template/head.txt`, the generation loop in `generate.ps1` and the alias builder in `gen_filter_extra.ps1`. All three need the new column, plus a font chain in `dllmain/ImGuiI18nFonts.h`. The full walkthrough is in [docs/LANGUAGES.md](../../docs/LANGUAGES.md#adding-a-language).
