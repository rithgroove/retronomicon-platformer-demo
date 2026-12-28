# Repository Guidelines

## Project Structure & Module Organization

`retronomicon-platformer-demo` is a small game built on the platformer module. The code is in the root folder, levels are in `level/`, the art is in `asset/platformer/`, and fonts and sound are in `asset/font/` and `asset/sound/`. `asset/sprite/` holds old test images that are not cleared for publishing: do not use or package them.

## Build, Test, and Development Commands

Build from the parent workspace:

- `cmake --build build-sdl --target platformer-demo platformer-demo-tests`: builds the game and runs its tests.
- `python3 tools/check_sprites.py`: checks the art against `asset/platformer/sprites.json`.

When adding assets, confirm that runtime paths match the loader paths expected by `game.cpp` and the level files.

## Coding Style & Naming Conventions

Use lowercase, descriptive asset names with hyphens or underscores, and keep files grouped by type. Prefer stable paths such as `asset/sprite/player-idle.png` or `asset/sound/foley/jump.wav`; code and JSON in consuming projects may reference these paths directly. Preserve license files beside third-party assets.

## Testing Guidelines

Manual verification is required. Check that sprites load without missing-file errors, fonts render correctly, and audio plays at expected volume and format. For replacements, keep dimensions and transparent backgrounds compatible unless the consuming code is updated at the same time.

## Commit & Pull Request Guidelines

Use short imperative commit messages such as `add platformer sprite` or `update jump sound`. PRs should list added, removed, or renamed asset paths, include licensing/source notes, and provide screenshots or short recordings for visible or audible changes.
