#!/usr/bin/env bash
# Export the three frames from a common 4x master, without stretching the image.
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build/scale backgrounds editions/{16x9,16x10}
for painting in artwork/masters/*.png; do
  name=$(basename "$painting" .png)
  [[ $# == 0 || $1 == "$name" ]] || continue
  scaled="build/scale/$name.png"
  if [[ ! $scaled -nt $painting ]]; then
    bin=$(command -v "${REALESRGAN:-realesrgan-ncnn-vulkan}")
    models=${MODELS:-$(dirname "$(realpath "$bin")")/models}
    log="build/scale/$name.log"
    # Some builds exit successfully even if the network failed to load.
    "$bin" -i "$painting" -o "$scaled.tmp.png" -m "$models" -n realesrgan-x4plus -t 512 2>&1 | tee "$log"
    if grep -qi failed "$log"; then exit 1; fi
    mv "$scaled.tmp.png" "$scaled"
  fi
  [[ $(magick identify -ping -format %wx%h "$scaled") == 8688x2896 ]]

  # Retain brush texture in the fields and keep the rigging crisp.
  magick "$scaled" \( "$painting" -filter Mitchell -resize 400% \) \
    -compose Blend -define compose:args=20 -composite -depth 8 "PNG24:build/scale/$name-print.png"
  print="build/scale/$name-print.png"
  frame() {
    magick "$print" -crop "$1" +repage -filter Lanczos -resize "$2" -strip \
      -quality 94 -define webp:use-sharp-yuv=true "$3/$name.webp"
  }
  # The taller editions keep the full sky and meadow. Offset the mail boat
  # to the right, retaining the group of sail pumps on the opposite headland.
  center=4344
  if [[ $name == 1-* ]]; then center=3740; fi
  frame 8672x2439+8+228 7680x2160 backgrounds
  frame 5136x2889+$((center - 2568))+3 3840x2160 editions/16x9
  frame 4624x2890+$((center - 2312))+3 3456x2160 editions/16x10
  echo "Exported $name"
done
