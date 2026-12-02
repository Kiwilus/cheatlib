#!/usr/bin/env bash
set -euo pipefail

GITHUB_REPO="Kiwilus/cheatlib"
BRANCH="main"
BASE_URL="https://raw.githubusercontent.com/${GITHUB_REPO}/${BRANCH}"

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" &> /dev/null && pwd)"
INSTALL_DIR="${PREFIX:-$SCRIPT_DIR}"

echo "Installing cheatlib (sources) to $INSTALL_DIR..."

if [[ "$(uname -s)" != "Linux" ]]; then
    echo "Error: Only Linux is supported."
    exit 1
fi

TMP_DIR=$(mktemp -d)
trap 'rm -rf "$TMP_DIR"' EXIT

mkdir -p "$TMP_DIR/include"
mkdir -p "$TMP_DIR/src"

echo "Downloading include/cheatlib.hpp ..."
curl -fsSL "$BASE_URL/include/cheatlib.hpp" -o "$TMP_DIR/include/cheatlib.hpp"

echo "Downloading src/cheatlib.cpp ..."
curl -fsSL "$BASE_URL/src/cheatlib.cpp" -o "$TMP_DIR/src/cheatlib.cpp"

echo "Downloading MANUAL.txt ..."
curl -fsSL "$BASE_URL/MANUAL.txt" -o "$TMP_DIR/MANUAL.txt"

if [[ ! -f "$TMP_DIR/include/cheatlib.hpp" ]]; then
    echo "Error: cheatlib.hpp not found!"
    exit 1
fi

if [[ ! -f "$TMP_DIR/src/cheatlib.cpp" ]]; then
    echo "Error: cheatlib.cpp not found!"
    exit 1
fi

if [[ ! -f "$TMP_DIR/MANUAL.txt" ]]; then
    echo "Error: MANUAL.txt not found!"
    exit 1
fi

mkdir -p "$INSTALL_DIR/include"
mkdir -p "$INSTALL_DIR/src"

cp -a "$TMP_DIR/include/cheatlib.hpp" "$INSTALL_DIR/include/cheatlib.hpp"
cp -a "$TMP_DIR/src/cheatlib.cpp" "$INSTALL_DIR/src/cheatlib.cpp"
cp -a "$TMP_DIR/MANUAL.txt" "$INSTALL_DIR/MANUAL.txt"

echo ""
echo "cheatlib installed successfully!"
echo "Location: $INSTALL_DIR"
echo ""
echo "  header  -> $INSTALL_DIR/include/cheatlib.hpp"
echo "  source  -> $INSTALL_DIR/src/cheatlib.cpp"
echo "  manual  -> $INSTALL_DIR/MANUAL.txt"
