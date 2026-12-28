#!/bin/zsh
set -euo pipefail

ROOT="$(cd "$(dirname "$0")" && pwd)"
mkdir -p "$ROOT/out"

echo "[1/3] Compiling ParadePortReset.c -> x86_64 COFF..."
clang -target x86_64-unknown-windows \
  -std=c11 \
  -ffreestanding \
  -fno-builtin \
  -fno-stack-protector \
  -mno-red-zone \
  -mno-stack-arg-probe \
  -fno-asynchronous-unwind-tables \
  -fno-exceptions \
  -fshort-wchar \
  -O2 \
  -Wall -Wextra -Werror \
  -c "$ROOT/src/ParadePortReset.c" \
  -o "$ROOT/out/ParadePortReset.obj"

echo "[2/3] Linking COFF -> UEFI PE32+ Boot Service Driver (ParadePortReset.efi)..."
python3 "$ROOT/tools/coff2efi.py" "$ROOT/out/ParadePortReset.obj" "$ROOT/out/ParadePortReset.efi" EfiMain

echo "[3/3] Inspecting output binary..."
file "$ROOT/out/ParadePortReset.efi"
shasum -a 256 "$ROOT/out/ParadePortReset.efi"
