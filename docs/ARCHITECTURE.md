# Architecture (all choices proposed)

```
IN --+------------------------------------------- dry ----+
     |                                                   |
     v                                                   v
 [pre-delay] -> [low cut] -> [all-pass diffusers] -> [8-line FDN] -> [MIX] -> OUT
                                                       |   ^
                                                       v   |
                                          damping -> gains -> mix matrix
```

## Layers
```
JUCE wrapper (parameters, host)  ->  ReverbEngine (plain C++, no JUCE)  ->  DelayLine, AllPass, Damping
                                          ^
                                   offline tests
```

## Decisions
- **C++17 + JUCE + CMake:** one codebase for AU, VST3 and Standalone. Check the JUCE licence terms before distributing.
- **DSP core has no JUCE dependency:** it can be tested offline. Interface: `prepare`, `reset`, `process`.
- **8-line FDN with Householder mixing:** well documented and energy preserving. Revisit if the tail stays grainy.
- **Build static first, modulate later:** modulation hides bugs and makes tests harder.

## Math
Per-line gain: `g = 10^(-3*M / (t60*fs))`. M is the total delay in the loop, in samples.

Example: M = 4801, fs = 48000, t60 = 10 s gives g = 0.933.

Starting line lengths at 48 kHz: 4801, 5237, 5711, 6229, 6791, 7411, 8081, 8803 (scale with sample rate).

## Audio callback rules
No allocation, locks, file, network or UI work. Allocate in `prepareToPlay`, smooth knob changes, disable denormals.
