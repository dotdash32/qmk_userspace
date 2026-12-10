#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd -P)"
REPO_ROOT="$(git -C "$SCRIPT_DIR" rev-parse --show-toplevel)"

cd "$REPO_ROOT"
keymap -c viz/config.yaml draw kanata/viz/keymap_laptop.yaml \
    > kanata/viz/keymap_laptop.svg
echo "Built kanata/viz/keymap_laptop.svg"
