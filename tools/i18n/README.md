# Translation pipeline

`dllmain/ImGuiI18n.h` is generated. It is not edited by hand.

```
tools/i18n/
├── data/strings.tsv          every UI string, one row each
├── template/head.txt         everything above the table (enum, helpers, Tr/TrPlain)
├── template/tail.txt         everything below it (lookup, search matching, glyph hooks)
└── generate.ps1              validates the TSV and writes dllmain/ImGuiI18n.h
```

## Why a generator

Three things make this table easy to break by hand:

- **Encoding.** The header stores every non-ASCII character as a UTF-8 octal escape, so it stays pure ASCII and cannot be corrupted by an editor's code page, a compiler flag or a git conversion. Nobody should type `"\346\227\245"` manually.
- **Placeholders.** A missing `%s` in one of seven languages is a crash or a garbled line at runtime, not a compile error. The generator compares the placeholder set of every translation against the English original and refuses to write the file when they differ.
- **Widget ids.** `Tr()` appends `##english-key` to keep ImGui ids stable across languages. A translation that already contains `##` would silently break the id, so the generator rejects it.

## Row format

Tab-separated, one row per string, no header row inside the data (the leading `#` lines are comments and are skipped):

```
id <TAB> en <TAB> zh-CN <TAB> zh-TW <TAB> ja <TAB> es <TAB> fr <TAB> de
```

- `id` — stable integer. Rows are sorted by it; a gap is fine, a duplicate is rejected.
- `en` — the key. It must match the literal used in the code (`Tr("...")`) character for character.
- The column order in the generated C++ is `ja, zh-CN, zh-TW, es, fr, de`, matching the enum.

## Usage

```powershell
pwsh -File tools/i18n/generate.ps1

# or point it at a different checkout
pwsh -File tools/i18n/generate.ps1 -RepoRoot D:\code\re4_tweaks_reloaded
```

Output on success:

```
rows:       635
placeholders: ok
written:    ...\dllmain\ImGuiI18n.h
```

On a placeholder mismatch it prints one line per problem and exits without touching the header, so the tree stays buildable.

## Adding a language

The language list is part of `template/head.txt` and the generation loop in `generate.ps1`. Both need the new column, plus a font chain in `dllmain/ImGuiI18nFonts.h`. The full walkthrough is in [docs/LANGUAGES.md](../../docs/LANGUAGES.md#adding-a-language).
