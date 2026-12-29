# Miho action sprites

`hero-actions.json` describes the optional animations separately from the
demo's movement catalog. All indices start at zero. Read frames left to right,
then down. Timing uses 60 ticks per second. Miho faces right in 64 × 64 cells.
Keep her feet at (32, 60) when switching sheets. Mirror the entire pose for left.

| Sheet | Playback |
| --- | --- |
| `hero-wall-slide.png` | Slide facing out with the rear hand and both boots braced against the left wall. Mirror for the right wall. |
| `hero-wall-rocket-punch.png` | Charge, launch, recoil and catch while sliding. Shares the frame layout, timing and glove offsets of `hero-rocket-punch.png`. |
| `hero-air-dash.png` | Jump, tuck into a horizontal boost, then unfold into a fall. |
| `hero-dash.png` | Use row 0 with both gloves or row 1 while the rocket fist is away. Both rows use the same timing and foot position. |
| `hero-double-jump.png` | Tuck, fire the boot jets on frame 2, rise, then transition to fall. |
| `hero-punch.png` | Play once. The glove reaches full extension on frames 3 and 4. |
| `hero-rocket-punch.png` | Six columns per row. Frames 0–4 charge and extend, 5–6 recoil, 7–8 wait, 9–11 catch and recover. |
| `hero-glove-away.png` | Use instead of the regular movement poses during flight. The near hand wears a blue liner. The far glove stays red. |
| `rocket-fist.png` | Four 32 × 32 cells per row. Loop row 0 outbound, play row 1 once to brake, then loop row 2 for the return. |

## Air dash and wall slide

Both sheets use row 0 with the rocket glove attached and row 1 while it is
away. Preserve the frame index when changing rows. Each action starts with
frames 0–1, loops frames 2–5 only while sustained, and exits through 6–7.

- **Air dash** starts from the jump pose. Play one pass in 18 ticks or repeat
  the eight-tick boost loop for a longer dash. Switch to fall after release.
  On wall contact, switch directly to wall slide frame 0.
- **Wall slide** faces away from the wall. On a left wall Miho looks right,
  with the bracing hand and both soles in column 22. On a right wall she looks
  left and the mirrored contact is in column 41. Keep the feet centered 10 pixels from
  the wall. Use the 16-tick slide loop during descent. On release, transition
  to fall. On landing, switch directly to the grounded pose.

## Ground dash

Play frames 0–1 to crouch and ignite the jets, 2–5 to slide and 6–7 to brake
and recover. One pass takes 18 ticks (0.30 seconds). For a longer dash,
repeat only frames 2–5. Keep the same frame when changing glove state.
If the fist returns mid-dash, aim at Miho's updated position and transition
to the rocket punch catch pose before reattaching the glove.

## Launch and catch

During a wall slide, use the wall rocket sheet to fire out into the level.
After recoil and the first waiting frame, resume the glove-free slide loop.
Return to frame 8 of the wall rocket sheet when the fist approaches. If
Miho leaves the wall, continue the same attack with the regular poses.

1. On entry to rocket punch frame 5, spawn one glove at the previous frame's
   knuckles, 25 pixels forward and 30 above the feet. Its pivot is (16, 16).
2. Keep the glove's orientation through the turn. Its cuff leads on the way
   back. Mirror it with Miho for a left-facing launch. While the glove is out,
   use frames 7–8 or the glove-away movement sheet. Keep the other punch
   actions unavailable until the glove locks.
3. Aim for the current hand, 24 pixels forward and 30 above the feet. Negate
   the horizontal offsets for left-facing poses. Switch to frame 8 as the
   glove approaches. Hold it until the glove reaches the wrist.
4. Remove the projectile and show frame 9 on the same tick. The attached
   glove is already drawn there. Finish frames 10–11 and resume normal poses.
