# Repository Guidelines

## Project Structure & Module Organization

`retronomicon-platformer-demo` contains demo assets for the platformer module. The main content is under `asset/`: fonts in `asset/font/`, audio in `asset/sound/foley/` and `asset/sound/music/`, and sprites in `asset/sprite/`. There is no CMake project or source tree in this repository at present.

## Build, Test, and Development Commands

This repository is asset-focused and has no local build command. Verify demo changes from the parent workspace:

- `./build-sandbox.sh`: rebuilds the workspace and copies shared assets.
- `./play.sh`: launches the sandbox for visual and audio checks.

When adding assets, confirm that runtime paths match the loader paths expected by the sandbox or parent project.

## Coding Style & Naming Conventions

Use lowercase, descriptive asset names with hyphens or underscores, and keep files grouped by type. Prefer stable paths such as `asset/sprite/player-idle.png` or `asset/sound/foley/jump.wav`; code and JSON in consuming projects may reference these paths directly. Preserve license files beside third-party assets.

## Testing Guidelines

Manual verification is required. Check that sprites load without missing-file errors, fonts render correctly, and audio plays at expected volume and format. For replacements, keep dimensions and transparent backgrounds compatible unless the consuming code is updated at the same time.

## Commit & Pull Request Guidelines

Use short imperative commit messages such as `add platformer sprite` or `update jump sound`. PRs should list added, removed, or renamed asset paths, include licensing/source notes, and provide screenshots or short recordings for visible or audible changes.
