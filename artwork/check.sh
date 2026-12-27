#!/usr/bin/env bash
# Verify in a disposable profile. Never switch the running session.
set -euo pipefail
cd "$(dirname "$0")/.."
artwork/check-colors.py
mkdir -p build
work=$(mktemp -d "$PWD/build/check.XXXXXXXX")
trap 'rm -rf "$work"' EXIT
slug=space-wind-light
intro=backgrounds/intros/1-wind-post.mp4
loop=backgrounds/4-seed-flight.mp4
still=backgrounds/1-wind-post.webp
size() { magick identify -ping -format %wx%h "$1"; }
[[ $(size preview.png) == 1536x864 ]]
# The picker crops to 768 x 475 and masks two 28 px corners. Allow only
# the airmail stripes above and below the paper in the side margins.
for edge in west east; do
  [[ $(magick preview.png -gravity "$edge" -crop 150x816+0+0 +repage -format '%k' info:) == 1 ]] || {
    echo "Picker content crosses the $edge margin." >&2
    exit 1
  }
done
for file in 1-wind-post 2-glassreed-fen 3-kestrel-works; do
  while read -r group expected rest; do
    src="editions/$group"
    if [[ $group == 32x9 ]]; then src=backgrounds; fi
    [[ $(size "$src/$file.webp") == "$expected" ]] || {
      echo "Expected $expected for $src/$file.webp" >&2; exit 1;
    }
    node artwork/bayer.mjs --check "$expected" "$src/$file.webp"
  done < artwork/frames.tsv
  # Compare the exported panorama to its source at thumbnail size. A missing
  # upscaler model can produce a valid file containing a nearly black picture.
  # Wind Post gives the meadow priority over the upper sky.
  top=25
  if [[ $file == 1-wind-post ]]; then top=47; fi
  magick "artwork/masters/$file.png" -resize '960x270^' -crop "960x270+0+$top" +repage "$work/master.png"
  magick "backgrounds/$file.webp" -resize 960x270 "$work/print.png"
  magick compare -metric RMSE "$work/master.png" "$work/print.png" null: 2>"$work/error" || [[ $? == 1 ]]
  awk -F '[()]' -v file="$file" 'NF>=3 {ok=1; print file, "normalized RMSE", $2; if ($2 > 0.12) exit 1} END{if (!ok) exit 1}' "$work/error"
done

# The native inspector expects each top-level file to be a still.
# Supply frame zero of the loop here, then test the real videos below.
mkdir -p "$work/$slug/backgrounds"
cp colors.toml shell.toml keyboard.rgb preview.png "$work/$slug/"
cp backgrounds/*.webp "$work/$slug/backgrounds/"
ffmpeg -v error -i "$loop" -frames:v 1 "$work/$slug/backgrounds/4-seed-flight.png"
omarchy agent look theme "$work/$slug" --out "$PWD/build/desktop.png"

(
  export HOME="$work/profile" XDG_RUNTIME_DIR="$work/runtime" OMARCHY_THEME_HEADLESS=1
  export XDG_CACHE_HOME="$HOME/.cache" XDG_CONFIG_HOME="$HOME/.config"
  export XDG_DATA_HOME="$HOME/.local/share" XDG_STATE_HOME="$HOME/.local/state"
  unset WAYLAND_DISPLAY DISPLAY HYPRLAND_INSTANCE_SIGNATURE SWAYSOCK
  theme="$XDG_CONFIG_HOME/omarchy/themes/$slug"
  state="$XDG_STATE_HOME/omarchy"
  current="$state/current"
  mkdir -p "$theme/.git" "$current" "$XDG_RUNTIME_DIR" "$state/toggles"
  cp -R colors.toml shell.toml keyboard.rgb preview.png backgrounds extras "$theme/"
  omarchy theme set "Space Wind Light"
  [[ $(omarchy theme current) == "Space Wind Light" ]]
  [[ $current/background -ef $current/theme/$still ]]
  for part in colors.toml keyboard.rgb shell.toml preview.png; do cmp "$part" "$current/theme/$part"; done
  [[ ! -e $XDG_CONFIG_HOME/omarchy/branding && ! -e $XDG_CONFIG_HOME/omarchy/hooks ]]
  for app in foot.ini kitty.conf alacritty.toml ghostty.conf neovim.lua hyprland.lua t3code.json t3code.css vscode-theme.json; do
    [[ -s $current/theme/$app ]] && ! grep -Fq '{{' "$current/theme/$app" || { echo "Invalid template output for $app"; exit 1; }
  done
  grep -Fxq 'selection-foreground=031924' "$current/theme/foot.ini"
  grep -Fxq 'selection-background=a8e5d6' "$current/theme/foot.ini"
  grep -Fq '"rgba(007365ff)", "rgba(125296ff)" }, angle = 35' "$current/theme/hyprland.lua"
  jq -e '.appearance == "light" and .canvas == "#fcfbef" and .accent == "#00575c" and
     .colors.terminalSelection == "#a8e5d6" and .colors.text == "#15323a"' "$current/theme/t3code.json" >/dev/null
  omarchy-theme-switcher --print-rows > "$work/rows"
  cover="$XDG_CACHE_HOME/omarchy/theme-selector/previews/$slug.png"
  grep -Fq "$cover" "$work/rows"
  [[ $cover -ef "$theme/preview.png" ]]
  echo 'Verified picker, theme name, first wallpaper, generated app colors and T3 Code'

  # Simulate both values of the session animation toggle.
  mkdir "$work/bin"
  printf '%s\n' '#!/bin/sh' 'echo "{\"bool\":$ANIMATIONS}"' > "$work/bin/hyprctl"
  chmod +x "$work/bin/hyprctl"
  export PATH="$work/bin:$PATH" ANIMATIONS=true
  [[ $(omarchy-theme-bg-boot-intro --resolve-startup) == "$current/theme/$intro" ]]
  touch "$state/toggles/background-intros-off"
  [[ -z $(omarchy-theme-bg-boot-intro --resolve-startup) ]]
  rm "$state/toggles/background-intros-off"
  [[ -z $(ANIMATIONS=false omarchy-theme-bg-boot-intro --resolve-startup) ]]
  [[ -z $(omarchy-theme-bg-boot-intro --resolve-only "$loop") ]]
  (( $(LC_ALL=C.UTF-8 wc -L < extras/about.txt) <= 43 ))
  omarchy launch screensaver --headless --input extras/screensaver.txt --effect beams \
    --cols 80 --rows 24 --frames 200 --seed 6 | grep 'frames=200'
)

probe() {
  local data
  data=$(ffprobe -v error -show_entries stream=codec_name,profile,codec_type,width,height,display_aspect_ratio,pix_fmt,r_frame_rate,nb_frames \
    -of csv=p=0 "$1")
  echo "$1 $data"
  [[ $data == "$2" ]]
}
probe "$intro" 'hevc,Main 10,video,5120,1440,32:9,yuv420p10le,60/1,270'
probe "$loop" 'hevc,Main 10,video,3840,1080,32:9,yuv420p10le,30/1,540'
# Compare the final intro frame to the still and the loop seam to in-cycle motion.
# Compare the two sources directly in the clip's 10-bit BT.709 space. WebP
# uses a BT.601 matrix, so converting through an untagged PNG skews chroma.
ffmpeg -xerror -v error -i "$intro" -i "$still" -lavfi \
  "[0:v]select='eq(n,269)',setpts=PTS-STARTPTS,scale=2560:720:flags=lanczos,format=yuv420p10le[a]; \
   [1:v]scale=2560:720:flags=lanczos:in_color_matrix=bt601:out_color_matrix=bt709,format=yuv420p10le[b]; \
   [a][b]ssim=stats_file=-" -f null - | awk '{print; split($5,v,":"); if (v[2]+0 < 0.99) exit 1} END {if(!NR) exit 1}'
ffmpeg -xerror -v error -stream_loop 1 -i "$loop" -frames:v 541 -vf \
  "scale=1280:360,format=yuv420p,signalstats,metadata=print:key=lavfi.signalstats.YDIF:file=-" \
  -f null - | awk -F= '
    /YDIF=/ {
      if (++frame == 541) seam=$2
      else if(frame<541 && $2>peak) peak=$2
    }
    END {
      print "Mean absolute luma change at wrap",seam,"in-cycle peak",peak
      if (frame<541 || peak<=0 || seam<=0 || seam>1.5*peak) exit 1
    }'
echo 'Space Wind Light verification passed.'
