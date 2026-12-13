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


## Wii ISO Builder (Dolphin on macOS)

The repository includes `tools/build-wii-iso.sh`. It places the compiled
`Wii-World.dol` into a temporary copy of a supplied Wii FST template and
uses Wiimm's ISO Tools (`wit`) to compose and verify a Wii `.iso` image.

Requirements:
- A working `Wii-World.dol` build.
- Wiimm's ISO Tools installed, with `wit` available on your PATH.
- A Wii FST template containing `sys/boot.bin`, `sys/apploader.img`, and
  `files/`. Supply only a template you are authorized to use.

Run:

```sh
chmod +x tools/build-wii-iso.sh
./tools/build-wii-iso.sh /path/to/wii-fst /path/to/Wii-World.dol ./Wii-World.iso
```

The builder never edits the original DOL or template. It replaces only
`sys/main.dol` inside a temporary working copy. It does not bundle Nintendo
disc system files or a copyrighted disc image. A successful ISO build still
needs to be tested in Dolphin.
