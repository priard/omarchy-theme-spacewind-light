#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build backgrounds/intros
g++ -std=c++20 -Wall -Wextra -O3 -fPIC artwork/flight.cpp -o build/flight $(pkg-config --cflags --libs Qt6Gui)

flight() {
  local mode=$1 wall=$2 size=$3 rate=$4 output=$5
  build/flight "$mode" "$wall" "${size%x*}" | ffmpeg -y -loglevel error -f rawvideo -pix_fmt bgra \
    -s "$size" -r "$rate" -i - -an -vf 'scale=out_color_matrix=bt709,format=yuv420p10le,setsar=1' \
    -colorspace bt709 -color_trc bt709 -color_primaries bt709 -c:v libx265 -preset fast \
    -x265-params 'pools=8:frame-threads=3:log-level=error' -crf 16 -tag:v hvc1 \
    -movflags +faststart "build/$mode.mp4"
  mv "build/$mode.mp4" "$output"
}
flight intro backgrounds/1-wind-post.webp 5120x1440 60 backgrounds/intros/1-wind-post.mp4
flight loop backgrounds/2-glassreed-fen.webp 3840x1080 30 backgrounds/4-seed-flight.mp4
if [[ ${1:-} == --all ]]; then
  mkdir -p build/motion-32x9/intros
  flight intro backgrounds/1-wind-post.webp 7680x2160 60 build/motion-32x9/intros/1-wind-post.mp4
  flight loop backgrounds/2-glassreed-fen.webp 7680x2160 30 build/motion-32x9/4-seed-flight.mp4
fi
