#!/usr/bin/env bash
# Prepare the landscape and portrait enlargements. Keep the model path explicit.
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build/scale/cels
for painting in artwork/{masters,portraits,academy}/*.png; do
  stem=$(basename "$painting" .png)
  [[ $painting != artwork/portraits/* ]] || stem="$stem-portrait"
  [[ $painting != artwork/academy/* ]] || stem="$stem-academy"
  scaled="build/scale/cels/$stem.png"
  if [[ ! $scaled -nt $painting ]]; then
    bin=$(command -v "${REALESRGAN:-realesrgan-ncnn-vulkan}")
    models=${MODELS:-$(dirname "$(realpath "$bin")")/models}
    log="build/scale/cels/$stem.log"
    # Some builds exit successfully even if the network failed to load.
    "$bin" -i "$painting" -o "$scaled.tmp.png" -m "$models" -n realesrgan-x4plus-anime -t 512 2>&1 | tee "$log"
    if grep -qi failed "$log"; then exit 1; fi
    mv "$scaled.tmp.png" "$scaled"
  fi
  [[ $(magick identify -ping -format %wx%h "$scaled") == "$(magick "$painting" -format '%[fx:4*w]x%[fx:4*h]' info:)" ]]
done
