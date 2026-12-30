#!/usr/bin/env bash
# Package the mod into a .pak using Unreal's UnrealPak.
# Adjust UE_ROOT and GAME_ROOT to your install paths.

UE_ROOT="${UE_ROOT:-/opt/UnrealEngine}"
MOD_NAME="BendableBreakableBricks"
STAGE_DIR="$(cd "$(dirname "$0")/.." && pwd)/Staged"
OUTPUT="$(cd "$(dirname "$0")/.." && pwd)/${MOD_NAME}.pak"

mkdir -p "$STAGE_DIR"
cp -r "$(dirname "$0")/../Content" "$STAGE_DIR/" 2>/dev/null
cp -r "$(dirname "$0")/../Config" "$STAGE_DIR/" 2>/dev/null

UNREALPAK="$UE_ROOT/Engine/Binaries/Linux/UnrealPak"
"$UNREALPAK" "$OUTPUT" -Create="$STAGE_DIR" -compress

echo "Done: $OUTPUT"
