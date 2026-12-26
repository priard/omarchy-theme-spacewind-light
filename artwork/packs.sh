#!/usr/bin/env bash
# Build the release ZIPs from original exports, without a second encode.
set -euo pipefail
cd "$(dirname "$0")/.."
version=$(cat VERSION)
[[ $version =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]
out="$PWD/build/releases"
mkdir -p "$out" build/sizes
temp=$(mktemp -d "$out/pack.XXXXXXXX")
trap 'rm -rf "$temp"' EXIT
base="space-wind-light-$version"
archives=()
while read -r group primary rest; do
  src="editions/$group"
  if [[ $group == 32x9 ]]; then src=backgrounds; fi
  mkdir -p "build/sizes/$primary"
  for f in "$src"/*.webp; do cp --reflink=auto "$f" "build/sizes/$primary/"; done
  read -ra sizes <<< "$primary $rest"
  files=()
  for sz in "${sizes[@]}"; do
    for name in 1-wind-post 2-glassreed-fen 3-kestrel-works; do
      file="$sz/$name.webp"
      [[ $(magick identify -ping -format %wx%h "build/sizes/$file") == "$sz" ]] || {
        echo "Missing or wrong dimensions for $file. Run artwork/render.sh --all." >&2; exit 1;
      }
      webpinfo -quiet "build/sizes/$file"
      node artwork/bayer.mjs --check "$sz" "build/sizes/$file"
      files+=("$file")
    done
  done
  pack="$base-$group.zip"
  (cd build/sizes; zip -q -0 -X "$temp/$pack" "${files[@]}")
  unzip -tq "$temp/$pack"
  archives+=("$pack")
done < artwork/frames.tsv
for file in intros/1-wind-post.mp4 4-seed-flight.mp4; do
  [[ $(ffprobe -v error -show_entries stream=codec_type,width,height -of csv=p=0 "build/motion-32x9/$file") == video,7680,2160 ]]
done
motion="$base-motion-32x9.zip"
(cd build/motion-32x9; zip -q -0 -X "$temp/$motion" intros/1-wind-post.mp4 4-seed-flight.mp4)
unzip -tq "$temp/$motion"
# Offer the selected panorama as a direct PNG download as well.
png="$base-wind-post-7680x2160.png"
magick backgrounds/1-wind-post.webp -strip -define png:compression-level=4 "png24:$temp/$png"
cmp <(magick backgrounds/1-wind-post.webp -depth 8 rgb:-) <(magick "$temp/$png" -depth 8 rgb:-)
assets=("${archives[@]}" "$motion" "$png")
(
  cd "$temp"
  sha256sum "${assets[@]}" > "$base-packs.sha256"
  sha256sum -c "$base-packs.sha256"
  mv "${assets[@]}" "$base-packs.sha256" "$out/"
)
