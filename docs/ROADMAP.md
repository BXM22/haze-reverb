# Roadmap

| Stage | Build | Done when |
|---|---|---|
| 1 | One feedback delay, then one all-pass (C++, command line) | Measured decay matches the formula |
| 2 | 8-line FDN, write a WAV | Bounded with gains at 1; decay then matches |
| 3 | Diffusers and damping | A click blooms smoothly |
| 4 | `ReverbEngine` class with tests | US-1, US-2, US-5 pass |
| 5 | JUCE wrapper | US-3, US-4 pass |
| 6 | Modulation, Diffusion, Low End | Long tails stay stable and smooth |
| 7 | Optional extras | Only after v1 |

## First 3 tasks
- [ ] **T1:** Feedback delay program. Pass: M = 6229, t60 = 5 s prints g = 0.836.
- [ ] **T2:** All-pass filter. Pass: impulse response energy sums to 1.0 within 0.001.
- [ ] **T3:** Write an impulse response to a WAV file. Pass: it opens in a DAW and you hear the echoes.

## Practice quest (under 2 hours)
Do T1: work out g by hand first, then write the code and compare.

## UI track (in progress, started 2026-12-03)
Runs ahead of the audio stages above: a plain JUCE app first, moved into the plugin later.

- [ ] 0. Check tools: Xcode, Homebrew, CMake
- [ ] 1. Folder and JUCE, build file, open a window
- [ ] 2. Background image
- [ ] 3. Title and pixel font
- [ ] 4. One knob
- [ ] 5. Four knobs and value arcs
- [ ] 6. Bypass button
- [ ] 7. Move the screen into the plugin
