#!/usr/bin/env bash
# Run the project build from any working directory.
set -euo pipefail
repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
exec make -C "$repo_root" clean "$@"
