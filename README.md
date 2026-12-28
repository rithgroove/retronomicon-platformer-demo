# Platformer demo

A small platformer built on [`retronomicon-platformer`](https://github.com/rithgroove/retronomicon-platformer). It runs with SDL or OpenGL. For now it has one test course and simple placeholder art.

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

Jump on enemies to defeat them. Spikes, gaps and the sides of enemies send you back to the last flag. The course ends at the door.

## Contents

- `game.cpp` sets up the game, and `main.cpp` adds the window, sound and buttons.
- `level/` holds the levels. `test_game.cpp` proves that the course can be finished.
- `asset/platformer/` holds the art. `sprites.json` describes the frames, so art with other sizes needs no code change.
- `tools/check_sprites.py` checks new art against `sprites.json`. `tools/make_placeholders.py` draws the placeholders again and **overwrites** the art. Both need Python with Pillow.

`asset/sprite/` holds old test images that are not cleared for publishing. Do not use or package them.
