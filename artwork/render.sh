#!/usr/bin/env bash
# With --all, also build the pixel-specific download packs outside the theme.
set -euo pipefail
cd "$(dirname "$0")/.."
[[ $# == 0 || ( $# == 1 && $1 == --all ) ]] || { echo "Usage: $0 [--all]" >&2; exit 2; }
artwork/scale.sh
opencv=opencv5
pkg-config --exists "$opencv" || opencv=opencv4
g++ -std=c++20 -O3 -Wall -Wextra artwork/print.cpp -o build/print \
  $(pkg-config --cflags "$opencv" libwebp) $(pkg-config --libs-only-L "$opencv" libwebp) \
  -lopencv_imgcodecs -lopencv_imgproc -lopencv_core -lwebp
for painting in artwork/masters/*.png; do
  build/print "$(basename "$painting" .png)" "${1:-primary}" &
  pids+=("$!")
done
result=0
for pid in "${pids[@]}"; do wait "$pid" || result=1; done
(( result == 0 )) || exit "$result"
artwork/index-frames.sh "$@"
