# Build your own cloud reverb plugin

Strymon has published how its Cloud reverb behaves, but I found **no published delay lengths, coefficients, filter designs or exact topology**. What is known: it is a late-1970s-style network of all-pass and delay loops, with extra diffusion on the input and inside the reverb, plus modulation. So you cannot copy it from public documents, but you can build an original reverb in the same family from well-documented open designs. On a Mac, a sensible route is a plain C++ reverb class wrapped in JUCE and shipped as AU and VST3. Start with one feedback delay (the worked example below), then grow it in stages. Strymon already sells official plugins of this sound, so treat yours as a learning and portfolio project with its own name.

## Strymon discloses the ingredients, not the recipe

"Cloud" is a reverb type inside the BigSky pedals, and Cloudburst is the standalone pedal derived from it ([Strymon FAQ](https://www.strymon.net/?p=202836)). Strymon's Pete Celi describes **"interconnected loops of all-pass filters and delays"**, a 1970s technique he credits to David Griesinger at Lexicon, and says Cloud is not based on a specific Lexicon unit ([interview](https://blog.ambertech.com.au/amberblog/strymon-cloudburst-interview)).

Three terms cover most of it. A **delay line** plays its input back later. An **all-pass filter** is a delay with feedback and feedforward that smears a click into many echoes while leaving steady tones' levels unchanged. **RT60** (or T60) is the time the tail takes to fall by 60 dB.

The [BigSky manual](https://www.strymon.net/manuals/BigSky_UserManual_RevD.pdf) gives the behavior to aim for:

| Control | What it does on BigSky Cloud |
|---|---|
| Decay | 1 s to over 50 s; input diffusion makes the audible tail longer than shown, most at low settings |
| Pre-delay | 0 to 1.5 s before the reverb starts |
| Diffusion | Adds diffusers before and inside the reverb; low is grainy, high is smooth |
| Mod | Up to 2:00, sets modulation amount on the input diffusers; past 2:00, raises modulation speed |
| Low End, Tone | Amount of low and high frequency content |
| Mix | Dry/wet balance |

Cloudburst changes three things: it reaches much shorter decays, adds **Ensemble** (a string-like pad generated from your playing), and sets Low End and Diffusion automatically from Decay ([Strymon FAQ](https://www.strymon.net/?p=202836)). A Strymon engineer says Ensemble makes no assumptions about note fundamentals ([interview](https://blog.ambertech.com.au/amberblog/strymon-cloudburst-interview)). A reviewer reports it splits the signal into 48 bands and generates new harmonics ([Sound On Sound](https://www.soundonsound.com/reviews/strymon-cloudburst)); I did not see Strymon confirm that. Leave Ensemble until last, because its implementation is undisclosed.

I also found no independent measurements of Cloud's decay by frequency, echo density or modulation rates. These notes rest on tool-extracted text of the manuals, so check ranges against the PDFs before hard-coding them.

## The signal flow: smear first, then recirculate

This is **my proposed design**, based on the behavior above. It is not Strymon's circuit.

```
 IN --+--------------------------------------------------- dry ----+
      |                                                          |
      v                                                          v
  [pre-delay] -> [low cut] -> [all-pass diffusers] -> (+) ---> [ MIX ] -> OUT
                               ^ slow LFO modulation   ^         ^
                                                       |         | wet
                                                       |    stereo taps
                                                       |         |
                              +---------- TANK --------+---------+----+
                              |  8 delay lines                        |
                              |    -> damping filters (Tone, Low End) |
                              |    -> decay gains g1..g8 (Decay)      |
                              |    -> mixing matrix                   |
                              |    -> back into the delay lines       |
                              +---------------------------------------+
```

The tank here is a **feedback delay network** (FDN): several delay lines whose outputs are mixed together and fed back. The mixing matrix must not add or remove energy (orthogonal); Householder and Hadamard are two standard choices. Build it with all decay gains at 1 first, check that a click turns into smooth noise, then add decay ([J.O. Smith](https://www.dsprelated.com/freebooks/pasp/FDN_Reverberation.html)).

You do not have to invent your first tank. Open references include:

| Reference | Why read it | License |
|---|---|---|
| [Dattorro paper](https://ccrma.stanford.edu/~dattorro/EffectDesignPart1.pdf) and [C port](https://github.com/el-visio/dattorro-verb) | Fully specified figure-eight loop; easiest to check against | Port is MIT |
| [CloudSeedCore](https://github.com/GhostNoteAudio/CloudSeedCore) | Built for huge spaces: modulated diffuser into parallel delay lines | MIT |
| [Clouds reverb.h](https://github.com/pichenettes/eurorack/blob/master/clouds/dsp/fx/reverb.h) | Small, cheap Griesinger/Dattorro-style loop | MIT |
| [Signalsmith examples](https://github.com/Signalsmith-Audio/reverb-example-code) | Clear diffuser plus FDN | No license found: read, don't copy |

Despite the names, I found nothing showing that CloudSeed or Mutable Instruments' Clouds replicates Strymon's algorithm.

## Worked example: turning decay time into feedback gain

A delay line of M samples feeds back into itself, multiplied by g each trip:

```
 click --> (+) --> [ delay: M samples ] --+--> out
            ^                             |
            +----------- x g -------------+
```

You want the echoes to be 60 dB quieter after t60 seconds. The formula is **g = 10^(-3·M / (t60·fs))**, where fs is the sample rate ([J.O. Smith](https://www.dsprelated.com/freebooks/pasp/FDN_Reverberation.html)). Take M = 4801, fs = 48,000 and t60 = 10 s.

```
1. One trip lasts      4801 / 48000    = 0.1000 s
2. Trips in 10 s       10 / 0.1000     = about 100
3. Loss per trip       60 dB / 100     = 0.60 dB
4. dB to gain          10^(-0.60/20)   = 0.933
```

The same line needs g = 0.708 for a 2 s tail and 0.977 for 30 s. Longer lines lose more per trip, so **each line gets its own g**: an 8803-sample line at 10 s needs 0.881.

```
level (dB), t60 = 10 s
   0 |*
 -15 |     ****
 -30 |          *****
 -45 |               *****
 -60 |                    ****
     +------------------------- time (s)
      0    2.5    5    7.5   10
```

Run it yourself (standard Python, no libraries). I ran this and it prints `g = 0.9332` and `reaches -60.01 dB at 10.10 s`, the first echo past the 10 s mark.

```python
import math

fs  = 48000      # samples per second
M   = 4801       # delay length in samples (about 100 ms)
t60 = 10.0       # seconds to fall by 60 dB

g = 10 ** (-3 * M / (t60 * fs))

buf, i = [0.0] * M, 0            # circular buffer = the delay line
echoes = []
for n in range(int(11 * fs)):
    x = 1.0 if n == 0 else 0.0   # a single click
    y = buf[i]                   # read what went in M samples ago
    buf[i] = x + g * y           # write input plus scaled feedback
    i = (i + 1) % M
    if y != 0.0:
        echoes.append((n / fs, 20 * math.log10(abs(y))))

print(f"g = {g:.4f}")
for t, db in echoes:
    if db <= -60:
        print(f"reaches {db:.2f} dB at {t:.2f} s")
        break
```

One line sounds like a metallic echo, not a reverb. Density comes from more lines with mutually prime lengths, and a guideline is total delay of at least 0.15·t60·fs samples ([J.O. Smith](https://www.dsprelated.com/freebooks/pasp/FDN_Reverberation.html)). My suggested set, {4801, 5237, 5711, 6229, 6791, 7411, 8081, 8803}, totals 53,064 samples, enough by that rule for about 7.4 s. For 10 to 30 s clouds, add all-pass filters and modulation inside the loop, or use longer or more lines. Count in-loop all-pass delay in M, or the tail will run longer than the knob says.

The diffuser's building block is just as short: `d = delayed; v = x - g*d; write v; y = d + g*v` ([code](https://github.com/el-visio/dattorro-verb)). Its g sets smearing, not decay time. Short chains of these can ring metallically; modulation helps longer ones but can cause chorusing in short ones ([Valhalla DSP](https://valhalladsp.com/2011/01/21/reverbs-diffusion-allpass-delays-and-metallic-artifacts/)).

## Seven stages from one echo to a plugin

Each stage ends with a check, so you always know whether it works. The order and starting values are my suggestions; tune by ear.

| Stage | Build | Done when |
|---|---|---|
| 1 | Python: one feedback delay, then an all-pass | Measured decay matches the formula |
| 2 | Python: 8-line FDN, Householder mix; write a WAV | Gains of 1 stay bounded and noise-like; decay then matches |
| 3 | Add 6 to 12 series all-passes (g 0.6 to 0.7, about 5 to 90 ms) and damping (high cut 4 to 8 kHz, low cut 80 to 200 Hz) | A click blooms smoothly |
| 4 | Port to a plain C++ class: `prepare`, `reset`, `process` | Unit tests: no NaNs, same output as Python (compare before adding modulation) |
| 5 | JUCE wrapper: AU, VST3, Standalone; Decay, Pre-delay, Mix, Tone | Passes pluginval and auval |
| 6 | Modulation (0.1 to 1 ms at 0.1 to 1.5 Hz, interpolated reads), Diffusion, Low End, Freeze, stereo | Long tails stay stable and smooth |
| 7 | Optional: shimmer or a pad layer, custom UI, signing | Installs cleanly on another Mac |

For shimmer, put an octave-up pitch shifter in a feedback loop with the reverb ([Valhalla DSP](https://valhalladsp.com/2010/05/11/enolanois-shimmer-sound-how-it-is-made/)). That is a different effect from Ensemble.

**Why JUCE.** It builds AU, VST3 and Standalone from CMake ([JUCE CMake API](https://raw.githubusercontent.com/juce-framework/JUCE/master/docs/CMake%20API.md)). It is available under AGPLv3 or a commercial license ([license](https://raw.githubusercontent.com/juce-framework/JUCE/master/LICENSE.md)), with a free Starter tier up to $20,000 in annual revenue or funding; the free Educational tier bars professional or promotional use ([JUCE 9 EULA](https://juce.com/legal/juce-9-licence/)). Read how the EULA counts revenue before relying on Starter. In general, Logic and GarageBand load AU, so build that format. CLAP can come later through [an extension](https://github.com/free-audio/clap-juce-extensions); skip AAX, which needs an Avid agreement and a physical iLok ([Avid](https://developer.avid.com/aax/)).

A starting `CMakeLists.txt` (untested, with JUCE added as a git submodule):

```cmake
cmake_minimum_required(VERSION 3.22)
project(MyReverb VERSION 0.1.0)
set(CMAKE_CXX_STANDARD 17)
add_subdirectory(JUCE)
juce_add_plugin(MyReverb
    COMPANY_NAME "YourName"
    PLUGIN_MANUFACTURER_CODE Yrnm
    PLUGIN_CODE Rvb1
    FORMATS AU VST3 Standalone
    COPY_PLUGIN_AFTER_BUILD TRUE
    PRODUCT_NAME "My Reverb")
target_sources(MyReverb PRIVATE Source/PluginProcessor.cpp Source/PluginEditor.cpp)
target_link_libraries(MyReverb PRIVATE juce::juce_audio_utils juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags)
```

Build with `cmake -B build -G Xcode && cmake --build build --config Release` (needs Xcode).

**Rules for the audio callback.** Do not allocate memory, lock, or do file, network or UI work there ([Ross Bencina](http://www.rossbencina.com/code/real-time-audio-programming-101-time-waits-for-nothing)). Allocate delay buffers in `prepareToPlay`, smooth knob changes, and keep g below 1 outside Freeze. Use `juce::ScopedNoDenormals`: tiny numbers in a fading tail can spike CPU use ([JUCE forum](https://forum.juce.com/t/state-of-the-art-denormal-prevention/16802)). Scale delay lengths when the sample rate changes.

**Checks and shipping.** Run [pluginval](https://github.com/Tracktion/pluginval) at strictness 5 or higher, and `auval -v aufx <subtype> <manufacturer>` for the AU ([Apple](https://developer.apple.com/library/archive/technotes/tn2204/_index.html)). Local development needs no paid membership. Clean distribution to others uses the **$99/year** Apple Developer Program ([Apple](https://developer.apple.com/programs/whats-included/)) and [notarization](https://developer.apple.com/documentation/security/customizing-the-notarization-workflow).

## Match by ear and measurement, under your own name

Official versions exist: a [Cloudburst plugin](https://www.soundonsound.com/reviews/strymon-cloudburst-plug) (listed at $79) and a [BigSky plugin](https://www.strymon.net/product-category/plugins/) ($199) that includes Cloud.

If you have a pedal, record it fully wet with long single sine sweeps, clicks and noise bursts, then compare decay per frequency band, tail spectrum and echo build-up against yours. Sweeps measure impulse responses well, but averaging assumes a system that does not change over time ([Farina](https://angelofarina.it/Public/papers/226-AES122.pdf)), and a static impulse response cannot capture modulation ([Sound On Sound](https://www.soundonsound.com/node/4933551)). Measure with Mod at minimum first, and do not expect your output to cancel against the pedal's. Level-matched blind listening is the better final test. Before using the official plugin as a reference, read its license; I did not retrieve it.

This is not legal advice. Copyright does not protect methods or systems ([17 U.S.C. 102(b)](https://www.law.cornell.edu/uscode/text/17/102)), so writing your own reverb from public DSP knowledge is the low-risk path. Do not decompile firmware or plugins, which raises contract and anti-circumvention issues ([EFF](https://www.eff.org/issues/coders/reverse-engineering-faq), [17 U.S.C. 1201](https://www.law.cornell.edu/uscode/text/17/1201)). STRYMON is a [registered trademark](https://www.trademarkia.com/strymon-77551825): keep it, "BigSky" and "Cloudburst" out of your product and repo names, and copy no artwork, manual text or demo audio. **No patent clearance was done**, so search before selling anything. If you reuse MIT code, keep its copyright and license notice.

## Conclusion

The useful target is a set of behaviors you can test, not a hidden circuit: a slow bloom, a tail that stays smooth at long decay, and modulation that thickens without obvious wobble. "Sounds in the same family" is a realistic goal; "identical to Strymon" cannot be verified from what is public. For a portfolio, the strongest evidence of your work is the testing: decay plots against the knob, a stability test at maximum settings, and a short note on what you tried and rejected.

## Your practice task

**Quest: a 5-second line.**

1. By hand, using the four steps above, compute g for M = 6229, fs = 48,000, t60 = 5 s.
2. Change `M` and `t60` in the script and run it. Your hand value should match the printed g to about two or three decimals.
3. Explain in one sentence why the script reports a time slightly later than 5 s.
4. Stretch: run two delay lines (4801 and 6229), each with its own g, add their outputs, and plot the echoes. This is not yet an FDN because the lines do not mix; that is your Stage 2.

<details><summary>Check your answers</summary>

g is about 0.836. The script reaches -60.73 dB at 5.19 s because echoes only occur every 0.13 s, so it reports the first one after the level has passed -60 dB.
</details>
