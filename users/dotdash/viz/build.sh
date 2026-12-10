#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd -P)"
REPO_ROOT="$(git -C "$SCRIPT_DIR" rev-parse --show-toplevel)"

cd "$REPO_ROOT"
keymap -c viz/config.yaml draw users/dotdash/viz/keymap_3x5_3.yaml \
    > users/dotdash/viz/keymap_3x5_3.svg
echo "Built users/dotdash/viz/keymap_3x5_3.svg"
