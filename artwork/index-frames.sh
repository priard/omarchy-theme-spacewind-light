#!/usr/bin/env bash
# Process one scene at a time so that memory use is independent of pack size.
set -euo pipefail
cd "$(dirname "$0")/.."
[[ $# == 0 || ( $# == 1 && $1 == --all ) ]] || { echo "Usage: $0 [--all]" >&2; exit 2; }
scene() {
  local name=$1 mode=$2 group primary rest size folder
  while read -r group primary rest; do
    for size in $primary $rest; do
      if [[ $size != "$primary" ]]; then
        [[ $mode == --all ]] || break
        folder="build/sizes/$size"
      elif [[ $group == 32x9 ]]; then
        folder=backgrounds
      else
        folder="editions/$group"
      fi
      node artwork/bayer.mjs "build/continuous/$size/$name.webp" "$size" "$folder/$name.webp"
      echo "$name $size"
    done
  done < artwork/frames.tsv
}
for painting in artwork/masters/*.png; do
  scene "$(basename "$painting" .png)" "${1:-primary}" &
  pids+=("$!")
done
result=0
for pid in "${pids[@]}"; do wait "$pid" || result=1; done
exit "$result"
