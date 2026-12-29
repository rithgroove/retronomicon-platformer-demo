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
| Jump, hold to jump higher. Again in the air for a double jump | Space or Z | A |
| Dash, on the ground or once in the air. Jump out of it to go further | Left Shift or V | B or R1 |
| Slide facing away from a wall | Hold toward the wall | Hold toward the wall |
| Fire a rocket punch while sliding | Hold toward the wall and press C | Hold toward the wall and press X |
| Wall jump. Hold dash for a longer one | Jump at a wall | Jump at a wall |
| Punch | X | Y |
| Rocket punch | C | X |
| Drop through a thin platform | Down | D-pad down |
| Pause | Escape | Start |
| Choose in a menu | Enter | A |

Punch enemies, or jump on them. The rocket punch flies out and comes back, and Miho cannot punch until it returns. Spikes, gaps and the sides of enemies send you back to the last flag. The level ends at the door.

### Change the controls

"Controls" in the title menu lists the keys and buttons of jump, dash, punch and rocket punch. Choose a move, then press its new key or button. Escape or Start gives up.

- A new key replaces the old ones of that move on the same device, keyboard or gamepad.
- If another move would lose its only key, the two moves swap.
- Directions, pause and the menu buttons cannot be changed.
- "Reset" brings back the keys in the table above.

The choice is saved in `controls.json` next to the program.

## Contents

- `game.cpp` sets up the game and holds the numbers for speed, jump and dash in `movement()`, `title_scene.cpp` is the first screen, `controls_scene.cpp` is the controls menu, and `main.cpp` adds the window, sound and buttons.
- `level/rooftop_run.json` holds the level as text. After changing it, run `platformer-demo-tests`: `level_search.h` tries every way through and reports if the end or a coin cannot be reached, or if the player can get stuck.
- `asset/sound/foley/` holds the effects, made by `tools/make_sounds.py`.
- `asset/platformer/` holds the art. `sprites.json` describes the frames and `hero-actions.json` the moves, so art with other sizes needs no code change.
- `tools/check_sprites.py` checks new art against `sprites.json`. `tools/make_placeholders.py` draws the placeholders again and **overwrites** the art. Both need Python with Pillow.

`asset/sprite/` holds old test images that are not cleared for publishing. Do not use or package them.
