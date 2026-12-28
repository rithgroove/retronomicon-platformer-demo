# Miho: Rooftop Run

A small platformer built on [`retronomicon-platformer`](https://github.com/rithgroove/retronomicon-platformer). It runs with SDL or OpenGL. Cross the roofs, collect coins and reach the door. A first run takes one to two minutes.

## Play

From the parent workspace:

```sh
cmake -S . -B build-sdl -DRETRONOMICON_GRAPHICS_BACKEND=SDL -DRETRONOMICON_AUDIO_BACKEND=SDL_MIXER
cmake --build build-sdl --target platformer-demo
./build-sdl/bin/platformer-demo
```

| Action | Keyboard | Gamepad |
| --- | --- | --- |
| Run | Left and Right, or A and D | D-pad |
| Jump, hold to jump higher | Space or Z | A |
| Drop through a thin platform | Down | D-pad down |
| Pause | Escape | Start |
| Choose in a menu | Enter | A |

Jump on enemies to defeat them. Spikes, gaps and the sides of enemies send you back to the last flag. The level ends at the door.

## Contents

- `game.cpp` sets up the game, `title_scene.cpp` is the first screen, and `main.cpp` adds the window, sound and buttons.
- `level/rooftop_run.json` holds the level as text. After changing it, run `platformer-demo-tests`: `level_search.h` tries every way through and reports if the end or a coin cannot be reached, or if the player can get stuck.
- `asset/sound/foley/` holds the effects, made by `tools/make_sounds.py`.
- `asset/platformer/` holds the art. `sprites.json` describes the frames, so art with other sizes needs no code change.
- `tools/check_sprites.py` checks new art against `sprites.json`. `tools/make_placeholders.py` draws the placeholders again and **overwrites** the art. Both need Python with Pillow.

`asset/sprite/` holds old test images that are not cleared for publishing. Do not use or package them.
