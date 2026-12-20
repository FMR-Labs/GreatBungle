# Great Bungle

**Big Fuzz. Bigger Possibilities.**

<p align="center">
  <img alt="Great Bungle" title="Great Bungle" src="docs/GreatBungle.png">
</p>

Love the unmistakable wall of sound of a Big Muff, but wish you had more control over its character? Great Bungle takes that legendary fuzz foundation and pushes it further.

A slightly tamed first gain stage, selectable clipping, an adjustable second-stage Compression control and switchable Tone shaping open up a much wider range of sounds.

From thick, saturated sustain to more controlled and articulate fuzz tones, Great Bungle keeps the aggressive personality of the original while giving you far more ways to shape it.

**Explore. Craft. Find. Enjoy your own sound!**

This plugin models a real analog pedal that we developed.

---

Distributed as a free **Windows VST3 & CLAP and macOS VST3, CLAP & AU** plugin by [FMR Labs](https://github.com/FMR-Labs). Built with **iPlug2**.

> [!WARNING]
> The **macOS build is untested**: it has only been compiled (GitHub Actions), never run on a real Mac or in a DAW. It is a **universal build (Apple Silicon and Intel), macOS 13 or later**, and neither architecture has been run yet. **Beta testers wanted**: if you have a Mac, please report your results (macOS version, Mac type Intel or Apple Silicon, DAW) by opening an issue or writing to FMRLabsVST@gmail.com.

---

## Features

* Controls: **Gain**, **Tone**, **Volume**, **Clip**, **Comp**, **Shape**, **Bypass**
* Mono or stereo (`1-1`, `2-2`), independent processing per channel
* Input level LED around bypass foot switch (green / orange / red)
* Star-shaped activation LED
* Click-free channel switching (short mute fade)
* Runs at any host sample rate: the engine works at 48 kHz, with automatic resampling when the host runs at another rate. The resampler latency is reported to the host.
* Lightweight: small recurrent neural network per model, no allocation or lock on the audio thread

## Signal chain

```
Host (any fs, 1-2 ch)
 → [fs ≠ 48 kHz] resampling → 48 kHz
 → neural model (driven by Gain and selectable by Clip)
 → neural model (driven by Comp)
 → Tone (selected by Shape)
 → Volume
 → [fs ≠ 48 kHz] resampling → host fs
```

## Level indicators

| Indicator | Measured | Green | Orange | Red |
|---|---|---|---|---|
| Input LED | Input Level | below -9 dB | below -3 dB | above |

Input LED thresholds are relative to a 4.5 full scale.

## Download

Download the latest `.zip` for your system from the **[Releases](../../releases)** page.

## About this repository (source code notice)

This repository contains the **iPlug2 wrapper and UI** of Neural Preamp: plugin class, parameters, UI layout, resources and CMake project.

* **The DSP engine is closed source and not included.** `CMakeLists.txt`, `GreatBungle.cpp`, `GreatBungleDSP.cpp` and `GreatBungleGUI.cpp` reference it through `../FMR_Library/` (neural network inference, weights, EQ, resampler, pot curves, filters, and a custom UI control). **The project cannot be compiled from this repository alone.**
* **Images are not included** (the knob and background bitmaps). See [THIRD_PARTY.md](THIRD_PARTY.md) for their origin and licenses.
* It is published to share iPlug2 UI and parameter patterns, track issues and host documentation. Pre-compiled binaries will be distributed through GitHub Releases.

### Layout

| File | Role |
|---|---|
| `GreatBungle.h / .cpp` | Plugin class, parameters |
| `GreatBungleDSP.h / .cpp` | Plugin audio callback |
| `GreatBungleGUI.h / .cpp` | Plugin UI |
| `config.h` | iPlug2 plugin configuration (IDs, channels, UI size, resources) |
| `CMakeLists.txt` | iPlug2 CMake project (VST3, CLAP and AU target) |
| `resources/` | Windows resources (`main.rc`, `resource.h`); images are not included |

### Building the wrapper structure (reference only)

Requires [iPlug2](https://github.com/iPlug2/iPlug2), CMake ≥ 3.14, a C++20 compiler, and the engine sources placed in `../FMR_Library/`:

```
cmake -B build -DIPLUG2_DIR=<path to iPlug2>
cmake --build build --config Release
```

## License

* **Source code in this repository** (iPlug2 UI and wrapper): [MIT License](LICENSE). The MIT license covers the code only. Fonts and images are not part of this repository and keep their own terms, see [THIRD_PARTY.md](THIRD_PARTY.md).
* **Compiled binaries (`.vst3`, `.clap`, `.component`)**: **Freeware**. Free to use in both personal and commercial music productions. You may redistribute the original, unmodified archive, free of charge. Reverse engineering, decompiling, reselling, or redistributing modified binaries is prohibited.

*VST is a trademark of Steinberg Media Technologies GmbH.*

*Audio Unit is a trademark of Apple, Inc.*

> **Note:** FMR Labs is an independent personal project and is not affiliated with FMR Audio.
