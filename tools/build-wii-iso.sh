#!/usr/bin/env bash
set -euo pipefail

usage() {
  cat <<'USAGE'
Wii World ISO Builder

Usage:
  ./tools/build-wii-iso.sh <wii-fst-template> <Wii-World.dol> [output.iso]

The template must be an extracted Wii FST directory containing:
  sys/boot.bin
  sys/apploader.img
  files/

The builder copies the template to a temporary directory and replaces only
sys/main.dol there. Your source DOL and template are never modified.

Requirements:
  - Wiimm's ISO Tools (the 'wit' command) available on PATH
  - A Wii FST template you are authorized to use

Example:
  ./tools/build-wii-iso.sh ./my-wii-fst ./Wii-World.dol ./Wii-World.iso
USAGE
}

fail() { printf 'ERROR: %s\n' "$*" >&2; exit 1; }

if [[ $# -lt 2 || $# -gt 3 ]]; then
  usage
  exit 2
fi

TEMPLATE="$(cd "$1" 2>/dev/null && pwd)" || fail "Template directory not found: $1"
DOL="$(cd "$(dirname "$2")" 2>/dev/null && pwd)/$(basename "$2")"
OUTPUT="${3:-Wii-World.iso}"

[[ -f "$DOL" && -s "$DOL" ]] || fail "DOL file is missing or empty: $DOL"
[[ -f "$TEMPLATE/sys/boot.bin" ]] || fail "Missing sys/boot.bin in template."
[[ -f "$TEMPLATE/sys/apploader.img" ]] || fail "Missing sys/apploader.img in template."
[[ -d "$TEMPLATE/files" ]] || fail "Missing files/ directory in template."

command -v wit >/dev/null 2>&1 || fail "Wiimm's ISO Tools ('wit') is not installed or not on PATH."

OUT_DIR="$(dirname "$OUTPUT")"
mkdir -p "$OUT_DIR"
OUTPUT="$(cd "$OUT_DIR" && pwd)/$(basename "$OUTPUT")"
[[ "$OUTPUT" != "$DOL" ]] || fail "Output path must not overwrite the source DOL."
[[ "$OUTPUT" != "$TEMPLATE"* ]] || fail "Choose an output path outside the template directory."

WORK_DIR="$(mktemp -d "${TMPDIR:-/tmp}/wii-world-iso.XXXXXX")"
cleanup() { rm -rf "$WORK_DIR"; }
trap cleanup EXIT

mkdir -p "$WORK_DIR/fst"
ditto "$TEMPLATE/." "$WORK_DIR/fst/"
mkdir -p "$WORK_DIR/fst/sys"
cp "$DOL" "$WORK_DIR/fst/sys/main.dol"

printf 'Building Wii World ISO...\n'
wit copy --iso --id=WWLD01 --name="Wii World" "$WORK_DIR/fst" "$OUTPUT"

[[ -s "$OUTPUT" ]] || fail "WIT did not create a non-empty ISO."
printf '\nVerifying generated image...\n'
wit verify "$OUTPUT"

printf '\nSUCCESS: %s\n' "$OUTPUT"
printf 'Source DOL preserved: %s\n' "$DOL"
