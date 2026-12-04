# UI design (version 2)

![Haze Reverb UI v2](../design/haze-ui-v2.png)

- Live mockup: https://claude.ai/artifact/XFw9ccJuNbwtZKLUTQKBZm
- Source of the mockup: [design/Main.dc.html](../design/Main.dc.html). It needs the design canvas to run, so it will not work if opened straight in a browser.
- The picture is a snapshot from 2026-12-03 at the default settings.

## Style
8-bit night sky, based on my 8-Bit UI Kit (Night theme). Hard pixel edges, no blur, no gradients. The knobs are the one exception to the kit's "no round shapes" rule.

## Colors
| Use | Hex |
|---|---|
| Sky background | `#2e2350` |
| Ink: knob outline, text backings | `#1b1530` |
| Cream: clouds, button, text | `#f2d6b3` |
| Tan: cloud shade, knob face | `#c79a73` |
| Brown: knob shadow | `#8c6a52` |
| Blue clouds / shade | `#58a6e8` / `#2e6a9e` |
| Pink: knob pointer, title shadow | `#e8456b` |
| Yellow: title, stars, focus ring | `#f5c542` |
| White: knob highlight | `#ffffff` |
| Pointer when bypassed | `#6b5a50` |
| Button shadow | `#000000` |
| Horizon back layer, unlit arc, label border | `#4a3d75`, `#6b5f94` |

## Type
| Font | Where | Size |
|---|---|---|
| Press Start 2P | Title | 32 px |
| Press Start 2P | Labels, values, button | 12 px |
| VT323 | Not used in the current design | |

Both fonts are OFL; the official files are in design/assets/fonts.

## Layout
Window 880 x 640, controls placed absolutely. Knob columns are 160 px wide.

| Column | left, top (px) |
|---|---|
| Decay | 82, 100 |
| Pre-delay | 360, 100 |
| Tone | 638, 100 |
| Mix | 360, 338 |

Title at 32, 28. Bypass button 152 x 48 at the top right.

## Components
- **Sky:** moon, stars, scattered clouds and a two-layer cloud horizon. Clouds stay clear of labels. Static.
- **Knob:** 112 x 112 on an 8 px grid, centred in a 144 x 144 box. 3 pink pointer squares, 270 degree sweep.
- **Value arc:** 11 squares (8 px) at radius 68 around the box centre; lit yellow up to the value, `#6b5f94` beyond. Draw in code.
- **Label and value:** cream on ink with a 2 px `#6b5f94` border.
- **Bypass button:** yellow when ACTIVE; grey `#9a93b0` when BYPASSED, and the sky dims (ink at 55%).

## Controls
| Control | Range (proposed) | Default |
|---|---|---|
| Decay | 1 to 30 s | 16 s |
| Pre-delay | 0 to 1500 ms | 90 ms |
| Tone | 0 to 100% | 56% |
| Mix | 0 to 100% | 38% |

## Interaction
- Drag a knob up or down; arrow keys work when it is focused.
- Focused knob gets a 4 px yellow outline.
- Bypassed: sky, pointers, arc and button dim.

## Later
Mod, Diffusion, Low End. The previous look is kept in design/v1/.

## Assets
Images and fonts: [design/assets/](../design/assets/README.md)
