# Releasing

A release is one commit plus one form on GitHub. The package is built and attached by
`.github/workflows/release.yml`, so nothing is compiled or uploaded by hand.

## 1. Prepare the version

- `dllmain/resource.h` — set `APP_MAJOR`, `APP_MINOR`, `APP_BUILDNUMBER`. The menu title and the
  version check both read these three numbers.
- `CHANGELOG.md` — add a section for the new version, newest first, with the release date:

  ```markdown
  ## [2.0.1] — 2026-01-20

  ### Fixed
  - ...
  ```

- `README*.md` — nothing to do. The READMEs describe the build as a whole against upstream 1.9.1 and
  carry no "what's new in <version>" section; a release must not add one. Version history lives in
  `CHANGELOG.md` and in the release description. The files are `README.md` plus the seven translations
  in `docs/readme/`.
- Commit and push to `main`. The `CI` workflow builds both configurations on every push; wait for it
  to go green before tagging.

## 2. Publish the release

On GitHub: **Releases → Draft a new release**.

| Field | Value |
| --- | --- |
| Tag | `v2.0.1` — choose "Create new tag on publish", target `main` |
| Title | `RE4 Tweaks Reloaded v2.0.1` |
| Description | Bilingual notes — see [Release description](#release-description) below |
| Pre-release | Tick for a beta, `rc` or any build that is not meant for everyone |

### Names, exactly

Every pre-release follows one pattern, so a list of releases reads as a sequence and a download
link never lies about which build it is.

| Thing | Pattern | Example |
| --- | --- | --- |
| Tag | `v<major>.<minor>.<patch>-rc<n>` | `v2.1.0-rc3` |
| Title | `RE4 Tweaks Reloaded v<same as tag> (pre-release)` | `RE4 Tweaks Reloaded v2.1.0-rc3 (pre-release)` |
| Asset | `RE4Tweaks-Reloaded-<version>[-rc<n>].zip` | `RE4Tweaks-Reloaded-2.1.0-rc3.zip` |
| Body opening | `**<First/Second/Third…> pre-release build of <version>.**` | `**Third pre-release build of 2.1.0.**` |

The `v` in the title is not decoration: it is what makes the title match the tag, and the
`(pre-release)` suffix is the only place a reader on a phone can see the flag without scrolling.
A release that drops either one — `RE4 Tweaks Reloaded 2.1.0-rc3`, for instance — is wrong and
gets corrected before anyone is told about it.

Renaming a tag after a release exists is a trap: the API creates a **new** tag at whatever
`target_commitish` says and leaves the release detached (`/download/untagged-…/`). Move the tag
with `git push origin :refs/tags/<old>` and `git push origin <sha>:refs/tags/<new>`, then delete and
recreate the release so it attaches to a tag that exists.

Press **Publish release**. The tag is created at that moment, which starts the `Release` workflow.

### Release description

The description is what people read on a phone between two trains. Keep it short, keep it human,
and put the thing they came for at the top.

- **Download link and install steps first**, before anything else. Nobody should have to scroll past a
  wall of bullets to find the zip, and nobody should have to ask where the files go.
- **Every note is a delta, and the baseline lives in the subheading.** `What's new since rc2`,
  `What's new since 2.0.0` — that is the whole announcement. No preamble sentence under the heading
  explaining what a delta is, and no italic aside about who has already seen it; the heading says it.
- **A preview is incremental.** Each `rc` lists only what changed since the build immediately before it —
  `rc2` against `rc1`, `rc3` against `rc2` — so a reader who followed the whole series never reads the same
  bullet twice. If the previous build's notes already covered something, it does not appear again.
- **A stable release is the summary.** It collapses the entire preview series into one list against the
  previous stable version, because that is where most readers are coming from.
- **Write about the software, not the repository.** README restructuring, docs, CI, generator internals,
  the wording of this file — none of it belongs in a release note. If a change does not alter what the
  build does or how it looks, it goes in the changelog and nowhere else.
- **Check the upgrade sentence against the zip.** The package ships `dinput8.ini` and
  `re4_tweaks/language.ini` as the **defaults**, so "just overwrite everything" is wrong: extracting the
  zip over an existing install resets the user's settings and their language choice. Only copying
  `dinput8.dll` keeps them. A fresh install extracts the lot. Say which case is which, every time.
- **Two languages, English first, then Simplified Chinese.** Every release gets both, whatever language
  the code or the commit message happens to be in. The two halves are separated by a blank line and
  their own `##` heading only — no `---` rule between them, the page is already full of lines.
- **Short, but still laid out.** A handful of bullets, not the changelog: every point that matters is
  there, the ones that only matter to whoever reads the diff are not, and no sentence has to carry a
  number just to prove it was checked — that is what `CHANGELOG.md` is for. Being brief is not a reason
  to flatten the page, though: `###` subheadings, one **bold lead phrase** per bullet, short paragraphs
  and blank lines between blocks. A wall of prose is a worse release note than a long list, because
  nobody can skim it.
- **No credit line.** The README and the About page already say that this is built on nipkow's
  `re4_tweaks` 1.9.1 and that Capcom has nothing to do with it. Repeating it under every release adds
  nothing and pushes the download link further down. Mention it only when a release is actually about
  the upstream baseline.

Anything worth writing in detail — the cause of a bug, a number that was checked, a file that moved —
belongs in `CHANGELOG.md`. If the description and the changelog disagree, the changelog is right.

A published description can be edited at any time from the release page, so a thin one is worth
rewriting instead of leaving it.
## 3. What the workflow does

1. Checks out the tag.
2. Reads `resource.h` and **fails if the tag does not match**, so a `v2.0.1` tag can never ship a DLL
   that still calls itself 2.0.0.
3. Builds `Release|Win32`.
4. Assembles the package: `dinput8.dll`, `dinput8.ini` and the `re4_tweaks` folder
   (`default_settings`, `setting_overrides`, `sideload`, `language.ini`).
5. Zips it as `RE4Tweaks-Reloaded-<version>.zip` and attaches it to the release that triggered it.

It takes about five minutes. Refresh the release page and the asset is there.

The Pre-release tick is respected: the workflow copies the flag from the release that triggered it, so
publishing `v2.1.0` with the box ticked keeps it a pre-release after the asset is attached. A tag with a
hyphen (`v2.1.0-rc.1`) is marked as a pre-release as well.

GitHub keeps pre-releases out of "latest", so the download badge on the README keeps pointing at the
last stable build, and in-game *Check for updates* keeps telling pre-release users that they are up to
date. That is deliberate: a pre-release is not something to push at everyone.

## 4. Links

| What | URL |
| --- | --- |
| Newest stable release | `.../releases/latest` |
| One specific version | `.../releases/tag/v2.0.1` |
| Direct download of the newest asset | `.../releases/latest/download/<asset file name>` |

The badge at the top of the README already points at `releases/latest`, so it never needs editing.

## 5. Rebuilding a release

If a build fails, or the source of a tag changes:

**Actions → Release → Run workflow**, enter the tag (`v2.0.1`), run it. The workflow rebuilds and
uploads the asset again.

Running the workflow twice replaces the asset of the same name.

## 6. Tagging mistakes

A tag can not be moved once people have downloaded it. That is the point of a tag. If a release was
published with the wrong content, bump the patch number and publish that instead. Delete a tag only
while the release is still unreleased or minutes old.
