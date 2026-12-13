# Wii World

An original low-poly sandbox game project targeting Nintendo Wii homebrew.

## Current milestone: 0.1.0
- Establish a native macOS development workflow.
- Build a minimal Wii executable (`.dol`) using devkitPPC and libogc.
- Confirm Wii Remote input and video initialization before adding gameplay.

## Requirements
- macOS (Apple Silicon or Intel)
- Xcode Command Line Tools (`clang`, `make`, Git)
- devkitPro pacman
- devkitPPC and libogc (`wii-dev` package group)

## Build
Open Terminal in this folder after installing the toolchain:

```sh
make
```

The output should be `Wii-World.dol`.

## Notes
This starter is a real Wii homebrew project scaffold, not the complete 300 MB game.
The 300 MB figure is a content-size target. Measure the final packaged output later.
