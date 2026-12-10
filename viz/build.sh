#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd -P)"
REPO_ROOT="$(git -C "$SCRIPT_DIR" rev-parse --show-toplevel)"

"$REPO_ROOT/users/dotdash/viz/build.sh"
"$REPO_ROOT/kanata/viz/build.sh"
