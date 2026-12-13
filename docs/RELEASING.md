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

- Commit and push to `main`. The `CI` workflow builds both configurations on every push; wait for it
  to go green before tagging.

## 2. Publish the release

On GitHub: **Releases → Draft a new release**.

| Field | Value |
| --- | --- |
| Tag | `v2.0.1` — choose "Create new tag on publish", target `main` |
| Title | `RE4 Tweaks Reloaded v2.0.1` |
| Description | The text of the new `CHANGELOG.md` section |
| Pre-release | Tick for a beta, `rc` or any build that is not meant for everyone |

Press **Publish release**. The tag is created at that moment, which starts the `Release` workflow.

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
