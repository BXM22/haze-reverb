# Plan

- **Problem:** I want to learn audio DSP by building a long, smooth ambient reverb.
- **User:** me, playing guitar through a DAW.
- **Done:** an AU plugin loads, passes validation, and its measured decay matches the Decay knob.

## Constraints and top 3 risks
Constraints: spare time only; original code and name; no firmware or plugin decompiling.

1. **Sounds metallic.** Mitigate: listen and plot at every stage; add diffusion and modulation one at a time.
2. **Unstable or glitchy audio.** Mitigate: bounded-output tests; no allocation or locks in the audio callback.
3. **Scope creep (shimmer, pads, custom UI).** Mitigate: nothing optional until v1 passes.

## Thinnest end-to-end slice
Audio in -> one feedback delay with a Decay knob -> audio out, running as a plugin in a host.

## Stories and acceptance criteria
| ID | Story | Check |
|---|---|---|
| US-1 | I set Decay and the tail lasts that long | Measured RT60 within 10% of the setting at 2, 5 and 10 s, modulation off, damping off |
| US-2 | The tail never blows up | 60 s of noise at max settings: no NaN or Inf, peak stays under a fixed limit |
| US-3 | I can set Pre-delay, Mix and Tone | Click arrives within 1 ms of Pre-delay; Mix 0% equals the input; lower Tone reduces energy above 5 kHz |
| US-4 | The plugin works in a host | pluginval strictness 5 and auval both pass |
| US-5 | Sample rate changes do not change the sound's timing | US-1 passes at 44.1, 48 and 96 kHz |

**Non-goals for v1:** copying any product exactly, shimmer, pad/ensemble layer, presets, custom UI, AAX, Windows, selling it.

## Verification
- Offline C++ tests render impulse responses and check the table above.
- Plot decay curves and keep them with a short note on what changed.
- Level-matched listening for metallic ringing and wobble.
