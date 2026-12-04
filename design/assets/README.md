# UI assets

## images/ (1x and @2x, pixel-exact)
| File | Size at 1x | Use |
|---|---|---|
| background.png | 880 x 640 | Full-window sky: moon, stars, clouds, horizon |
| cloud-cream.png, cloud-blue.png | 128 x 48 | Loose sprites, e.g. for animation later |
| knob-body.png | 112 x 112 | Knob without pointer |
| knob-strip.png | 112 x 11312 | 101 frames, top = 0, bottom = 100 |
| knob-strip-bypassed.png | 112 x 11312 | Same, dimmed pointer |

Draw with nearest-neighbour resampling so pixels stay sharp
(JUCE: `g.setImageResamplingQuality(juce::Graphics::lowResamplingQuality)`).

Knob frame in JUCE: `int frame = juce::roundToInt(value01 * 100);` then draw from source y = `frame * 112`.

## fonts/ (SIL Open Font License 1.1, licence files included)
PressStart2P-Regular.ttf and VT323-Regular.ttf are the official, unmodified files from the
[Google Fonts repository](https://github.com/google/fonts/tree/main/ofl).

Not included as images: value arc, bypass button, sky dimming, label backings and focus outline. Draw them in code (see docs/UI.md).
VT323 is not used in the current design.
