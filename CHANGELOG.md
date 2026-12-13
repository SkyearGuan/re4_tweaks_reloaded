# Changelog

All notable changes to this project are documented here.
The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and the project uses a three-part version number.

## [2.2.0] — 2026-12-13

Turns the menu into something you can dress up: a new **Interface** page with three independent opacities, a text shadow with its own strength, real background blur, eight theme colours plus any colour you like, rounded panel corners and an optional outline. The panel and every card on it are drawn by the plugin now, not by ImGui's defaults, which is what made the rest possible.

### Added

- **Interface page** — a new sidebar entry (`F1 → Interface`), placed right after *Display*, carrying every appearance setting. It changes the menu as you drag; nothing on it touches the game.
- **Three opacities instead of one** — panel, cards and text fade independently. `WindowBg` and `ChildBg` follow *Panel opacity*; `FrameBg`, `Button`, `Header` and `Tab` follow *Control opacity*; text follows *Text opacity*, which fades glyphs only and leaves every filled rectangle alone. Slider grabs get a 70% base of their own, because a grab at full alpha turns into a solid bar over a translucent card.
- **Text shadow with strength** — three stacked passes at 1.00 / 1.85 / 2.70 px and 1.00 / 0.62 / 0.34 alpha, scaled by a *Text shadow strength* slider. Shadow triangles are appended to the existing command list, and any triangle whose UV is the atlas white pixel is skipped, so the shadow follows glyphs and never the rectangles behind them.
- **Background blur** — samples the frame behind the panel at a quarter of the resolution, twelve separable passes of a five-tap addition filter, then `StretchRect` resolves the MSAA source before a linear upscale. The rounded panel and the blur image share one radius value.
- **Theme colours** — seven presets (Crimson, Azure, Teal, Emerald, Violet, Amber, Slate) plus a rainbow swatch that opens a full hue-wheel picker. The choice repaints buttons, tabs, sliders, check marks, headers, the outline, the sidebar icons, the selected tab, page rules, the resize grip and every tab on the trainer page. Preset 0 restores the colours ImGui started with, captured on the first frame.
- **Panel outline** — a frame in the theme colour around the whole panel, with a width slider in the same card as its checkbox. It is drawn into the foreground draw list so nothing inside the window, text shadows included, can paint over it.
- **Panel corners** — one rounding value (0–20 px) shared by the panel fill, the blur layer and the outline, so the three can never disagree.
- **Restore defaults** — a button in the bottom-right corner of the Interface page that puts the ten appearance values back to the shipped set.
- **`menu_appearance_default`** — the shipped values live in one constexpr block in `Settings.h`; the member initialisers, the restore button and both copies of `settings.ini` all read from it.
- **`dllmain/UI_Appearance.h`** — a new header for all of the above (blur, shadow, opacity helpers, theme tables), kept out of the project file on purpose so the two `.vcxproj` files stay untouched.

### Changed

- **The menu draws its own panel** — `cfgMenu` renders with `NoBackground` and paints the left and right blocks itself, which is what lets the panel, the cards and the outline each have their own alpha and one shared radius.
- **Scrollbar redrawn** — the native one is gone (its through-coloured trough read as a black mask over a translucent panel). The menu draws a 26–52 dp handle 7 dp from the right edge instead, fading with the control opacity.
- **Resize grip follows the corners** — the bracket is now one path: a vertical arm, an arc, a horizontal arm, stroked once. Before, the arms and the arc were three separate strokes and their semi-transparent ends stacked where they met, leaving a dark knot at each joint. The arc radius and the centre are derived continuously from the panel radius, so dragging *Panel corners* has no jump at 8 px any more.
- **Descriptions are brighter** — option descriptions moved from a `0.62` grey to `0.80`, and `ImGuiCol_TextDisabled` from `0.62` to `0.72`. On a translucent panel the old values sank into the background.
- **Description wording carries no numbers** — the hints no longer tell you which value "looks best"; they explain what a control does. Sliders still have their own limits.
- **Separators are one flat grey line** — the short rule between an option's title and its description no longer takes the theme colour.
- **Shipped defaults** — Azure, 8.5 px corners, 70% controls, 65% panel, 100% text, blur on, outline on at 1.4 px, text shadow on at 35%.
- **New interface strings** — `strings.tsv` grew to 684 rows with eight translations each, including the new page, every control label, the strength slider and the restore button.

### Fixed

- **Outline width's description fell back to English** — the hint under the width slider had been reworded without a matching row in the string table, so the lookup missed and printed the key. Every `ImGui_DescWrapped` call on the Interface page is now checked against the generated header.
- **The panel edge lost its frame at fractional widths** — with 0.5 / 1.5 / 2.5 px outlines the shadow pass could paint over the inner edge of the frame, which read as the outline failing to contain the rounded background. Drawing the outline into the foreground list fixed it for every width.
- **The custom swatch was a hard-edged rectangle** — the rainbow was six `AddRectFilledMultiColor` calls, which only take square corners. It is now filled along the same `PathRect` + `FrameRounding` silhouette as the seven preset swatches, with the hue taken from each vertex's x position, so its shape matches its neighbours exactly.
- **The custom swatch had its own tooltip** — a hand-built colour button with a hex line. It now calls the same internal `ColorTooltip` the laser picker uses, so hovering shows the identical swatch, RGB, HSV and hex block.
- **The trainer page went black behind its cards** — a nested `BeginChild` added a second opaque `ChildBg` on top of the first. The inner one is transparent now and only the outer card paints.
- **Theme colour titles printed `##`** — this fork's `ImGui::Text` does not strip the `##` id suffix, so labels rendered as `Theme colour##…`. Every plain label on the page goes through `TextUnformatted(TrPlain(...))`.
- **The blur showed an uncovered strip on the right** — the mask and the blur image were sized from different rects, leaving a sliver of the grey backdrop visible once *Panel corners* was raised; both now use the same panel rect and the same radius.
- **The grab slider snapped to solid** — at 100% control opacity the grab was fully opaque and read as a solid bar. Its alpha now scales from a 70% base.

## [2.1.0] — 2026-12-13

Adds Korean, an About page and a working update check, and rebuilds the menu's visual hierarchy.

### Added

- **Korean interface** — a ninth column in `tools/i18n/data/strings.tsv`, bringing the UI table to 654 strings. Every table behind the trainer and the debug tools gained a Korean column too: 359 room names, 81 flag descriptions, 12 flag categories, 275 item and weapon names and 15 item categories. Korean has its own glyph slot (맑은 고딕 / 굴림 / 바탕, raster scale `0.97`).
- **About page** — a new sidebar entry showing the version, what the plugin does, author, license and upstream credit, with buttons for *Check for updates*, *Open GitHub page* and *Report an issue*.
- **Update check that works** — reads `https://github.com/.../releases/latest` and handles the `302` itself; the REST API is only a fallback. 5–6 second timeouts, TLS 1.2 forced, automatic proxy with a fallback to the default proxy.
- **Update dialog** — when a newer tag exists, a modal shows the version found, the version running, *Download* (opens the release page) and *Later*. Otherwise the page states that this is the latest version.
- **Page headings** — every settings page opens with its own name and a thin rule, which gives the menu three readable levels.

### Changed

- Language order is now English, 简体中文, 繁體中文, 日本語, 한국어, Español, Français, Deutsch in both the dropdown and `language.ini` (`Language=0..7`). `LangVer=3` records the layout; files written by 2.0.0 are remapped when they are read, so no manual edit is needed.
- The menu title is `RE4 Tweaks Reloaded` everywhere — menu, console tab, warning dialogs — and is drawn larger, with the version on the line below instead of appended to the title.
- Sidebar labels are drawn bold; option descriptions use a dimmed grey. Heading, option name and description are now three distinct levels instead of one flat block.
- Save and Discard are 38 dp tall and the icon is separated from its label.
- The language dropdown is inset from the left edge of the panel.
- Every settings page — and every nested window inside a page, such as the trainer and its sub-tabs — now lays itself out against one content width derived from the panel size, never from the scrollbar state. A page that fits without a scrollbar reserves exactly the space the scrollbar would take, so switching tabs no longer moves the content sideways, not even for a single frame.
- Every framed control — text fields, dropdowns, sliders — now keeps 7 dp of horizontal inner padding instead of 4 dp, so left-aligned text no longer touches the frame. One style value covers the whole menu: the trainer's money field, the flag editor's category dropdown, the debug tools' level and room fields, the language dropdown and the search boxes all inherit it, and the search boxes and the language dropdown no longer add a wider padding of their own.
- Option descriptions are dimmed a further step (a `0.62` grey) so heading, option name and description read as three levels rather than a flat white block. The trainer page now draws its descriptions with the same helper as every other page.
- The search box sits on its own row under *Pause game* and takes the rest of that row's width, so it no longer competes with the checkbox and its clear button can never be pushed past the panel edge. The unsaved-changes and restart notices moved below it, and *Pause game* itself is inset 6 dp from the top edge instead of sitting against it.
- Every search field now ends in the same clear button — a frame-coloured square, a *Clear* tooltip and a `×` drawn as two strokes centred on the square, instead of a bare `SmallButton` carrying a font glyph whose baseline sat low. The trainer, the item manager and the console had no tooltip at all.
- The menu shows a resize grip in the bottom-right corner: a small L-shaped bracket in a dimmed accent colour, one arm parallel to the right edge and one to the bottom edge, both 5 dp inside, so the two gaps are identical by construction. Its position is also clamped to the viewport, so a window pushed past the screen edge cannot draw the grip outside the frame.

### Removed

- The font-size `+` / `-` control and the `FontSizeScale` setting. It stuttered on every press and the resized layout looked worse than the default one. The menu is drawn at a fixed size again.

### Fixed

- Option descriptions fell back to English as soon as the language was switched: the helper introduced for the dimmed style skipped the translation lookup.
- The flag editor's category note stayed bright white while every other description had gone grey; it now uses the same helper.
- The trainer page sat a few pixels to the right of every other tab and its content ended short of the scrollbar. Its nested window added a second layer of padding and subtracted a second scrollbar; it now carries no horizontal padding and inherits the page width, so all pages line up.
- Switching trainer sub-tabs still nudged the content sideways. A sub-tab that fits on one screen stopped drawing the vertical scrollbar, which widened the content region by one scrollbar width, and everything measured from that width jumped. The trainer's inner window now keeps the scrollbar column reserved, and every table inside the trainer is sized from the page width rather than from the available width.
- The clear button beside the search box looked glued to the field and was clipped at the panel edge: it was laid out after the input, so a full-width input pushed it outside, and the zero gap made the two corner radii overlap. It is now positioned from the right edge first, with a normal gap between the two.
- The update check always reported a connection failure. `releases/latest` answers with a `302` and WinHTTP followed it silently, so the tag was never parsed.
- The Japanese `About` label was long enough to overflow its button (`このプラグインについて`, now `概要`).
- Long translated tab labels were clipped mid-word; they now shrink to fit the button instead.
- About page labels overlapped their values in Korean, German, French and Spanish, because the label column had a hard-coded width.
- **Flag editor category names were scrambled** (`DEBUG`, `STOP`, `STATUS`, `SYSTEM` …). The 12-entry table stored its columns in the order Korean, Japanese, Simplified, Traditional, but lookups indexed it by the language enum. Japanese showed Simplified Chinese, Simplified showed Korean, and switching back to Simplified produced `?` — the glyph collector followed the same wrong column, so those characters were never added to the Simplified font. The table now uses named fields, lookup is a `switch` on the language, and the collector reads the matching column.
- `Move Ashley to Player` was never translated: the table key spells `player` in lower case.
- Two English keys were duplicated in `strings.tsv` — `Em Manager` twice with different translations, `Globals` twice with identical ones. They are merged now, and `generate.ps1` refuses to build a table that contains a duplicate key.
- A flag without a description showed its internal symbol name (`SPF_CAMERA`) instead of falling back to the English text.
- Searching by the exact text on screen did not always work: the alias table held hand-written spellings, while the row on screen was often drawn from a different translation key (`FixWaterScaling` shows `ImproveWater`, for instance). The filter now also tests the string the row is currently drawing, and `gen_filter_extra.ps1` additionally derives candidates from the source: for every filter key it reads the `Tr` / `TrPlain` / description strings in that block and registers the matching row in all seven translations. Every one of the 98 filter keys now matches in all eight languages (2 702 translated cells checked).
- **Searching in Korean found nothing, and searching in Japanese missed four options.** The search alias table only carried English, Chinese, Japanese, Spanish, French and German spellings: the Korean column was never filled in, and `Audio volume`, `Invincibility`, `Infinite Ammo` and `Enemy HP multiplier` had no Japanese entry. Korean and Japanese aliases are now generated from `strings.tsv` by `tools/i18n/gen_filter_extra.ps1` into `dllmain/ImGuiI18nFilterExtra.h`, and the filter walks both tables, so every one of the 98 filter keys matches in all eight languages.

## [2.0.0] — 2026-12-13

Adds a multilingual interface to re4_tweaks. Based on upstream **1.9.1** (`7cfcf5c`).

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
