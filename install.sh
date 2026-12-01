#!/usr/bin/env bash
set -euo pipefail

# Configuration
GITHUB_REPO="Kiwilus/cheatlib"

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" &> /dev/null && pwd)"
INSTALL_DIR="${PREFIX:-$SCRIPT_DIR}"

echo "Installing cheatlib to $INSTALL_DIR..."

# Check OS
if [[ "$(uname -s)" != "Linux" ]]; then
    echo "Error: Only Linux is supported."
    exit 1
fi

# Check architecture
if [[ "$(uname -m)" != "x86_64" ]]; then
    echo "Error: Only x86_64 is supported."
    exit 1
fi

# Get latest release
API="https://api.github.com/repos/${GITHUB_REPO}/releases/latest"

RELEASE=$(curl -fsSL "$API")

DOWNLOAD_URL=$(python3 -c '
import json, sys

release = json.load(sys.stdin)
asset = "cheatlib-linux-x86_64.tar.gz"

for item in release["assets"]:
    if item["name"] == asset:
        print(item["browser_download_url"])
        break
else:
    sys.exit("Release archive not found!")
' <<< "$RELEASE")

if [[ -z "$DOWNLOAD_URL" ]]; then
    echo "Error: Download URL not found."
    exit 1
fi

# Temporary directory
TMP_DIR=$(mktemp -d)
trap 'rm -rf "$TMP_DIR"' EXIT

# Download
echo "Downloading latest release..."
curl -fL "$DOWNLOAD_URL" -o "$TMP_DIR/cheatlib.tar.gz"

# Extract
tar -xzf "$TMP_DIR/cheatlib.tar.gz" -C "$TMP_DIR"

# Validate
if [[ ! -f "$TMP_DIR/include/cheatlib/main.hpp" ]]; then
    echo "Error: main.hpp not found!"
    exit 1
fi

if ! compgen -G "$TMP_DIR/lib/libcheatlib.so*" > /dev/null; then
    echo "Error: libcheatlib.so not found!"
    exit 1
fi

# Install
mkdir -p "$INSTALL_DIR/include/cheatlib"
mkdir -p "$INSTALL_DIR/lib"

cp -a "$TMP_DIR/include/cheatlib/." "$INSTALL_DIR/include/cheatlib/"
cp -a "$TMP_DIR/lib/libcheatlib.so"* "$INSTALL_DIR/lib/"

echo ""
echo "cheatlib installed successfully!"
echo "Location: $INSTALL_DIR"
