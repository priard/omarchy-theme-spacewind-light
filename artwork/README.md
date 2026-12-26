# Artwork and verification

## The valley

The three [source illustrations](masters) were created for this theme.
The first scene started with a boat hanging beneath two curved sails,
the second with a floating island of flowers and the third with a survey
plane on runners. The illustrations use new settings, machinery and plant
forms. No film frames or existing character designs were used as source art.

The [landscape sources](masters) measure 2172 × 724. Real-ESRGAN x4plus
enlarges them to 8688 × 2896. The [print pass](print.cpp) retains 21% of
a bicubic enlargement to preserve the original brush texture. Four
[detail paintings](details) supply new linework in the most visible areas.

| Detail | Region in the original | New illustration |
| --- | ---: | ---: |
| Mail boat and sails | 640 × 296 | 1844 × 853 |
| Wind pumps | 388 × 280 | 1476 × 1065 |
| Flowers and reflections | 672 × 384 | 1659 × 948 |
| Aircraft and workshop | 920 × 352 | 2025 × 776 |

Optical flow aligns the edges of each detail with the surrounding landscape.
The print pass matches broad color changes along the joins and keeps the
fine lines in the central area. The [portrait compositions](portraits) start
from their own 1060 × 1484 or 1065 × 1477 illustrations. The listed wallpaper
resolutions describe the final exports.

Each target in [frames.tsv](frames.tsv) gets an exact aspect-ratio crop
from the uncompressed print, followed by one WebP encode at quality 96
with high-quality chroma subsampling. The first size in each row is in
the repository. The extra sizes go to the corresponding release ZIP.

Rebuilding uses a C++20 compiler, pkg-config, OpenCV with the video module,
libwebp, ImageMagick 7 and Real-ESRGAN x4plus. Keep the executable
`realesrgan-ncnn-vulkan` beside its `models/` directory and put it on
your path or set `REALESRGAN` to its absolute path. Set `MODELS` if
the weights are stored elsewhere. From the repository root, run

```sh
artwork/render.sh
```

Pass `--all` to also export the smaller sizes. Intermediate enlargements
stay in `build/scale/`.

## Seed Flight

The [renderer](flight.cpp) projects each seed head as a ring of curved
filaments. The stalk tilts in the wind and the nearer seeds appear larger.
In the loop each seed leaves the frame before it wraps around. Its vertical
oscillation and spin complete whole cycles over the 18 seconds.
The intro lets the seeds fade away before handing off to the still.
Neither shot moves the landscape.

Build with a C++20 compiler, Qt 6 Gui with WebP support, pkg-config and
FFmpeg with 10-bit libx265. Both videos use HEVC Main 10.

```sh
artwork/motion.sh
```

| Output | Dimensions | Frame rate | Frames |
| --- | --- | --- | --- |
| Wind Post intro | 5120 × 1440 | 60 fps | 270 |
| Seed Flight | 3840 × 1080 | 30 fps | 540 |

Run `artwork/motion.sh --all` to also render both clips at 7680 × 2160
for the separate motion pack. The frame counts and rates stay the same.

## Desktop preview

The [desktop](../docs/desktop.webp) combines captures from a headless Sway
session with the Wind Post panorama. The two Foot windows use Geist Mono
and the generated terminal palette. Neovim runs Aether with the generated
colors. The sample Lua file, prompt, window positions and frames were staged.
The [picker cover](../preview.png) uses a tighter crop, the [mail boat mark](mark.svg)
and Source Serif 4 Display.

## Verify and package

Run these commands from the repository root. The first uses only Python 3.11
or newer. The second includes the first and runs against the local Omarchy
installation with an isolated home and headless theme selection.

```sh
artwork/check-colors.py
artwork/check.sh
```

The contrast tests and archive workflow build on
[Spacedock Light](https://github.com/priard/omarchy-spacedock-light-theme).
The tests measure ANSI slots 1–15, syntax colors across six backgrounds,
shell text, selected rows, password prompts and focus indicators.
Slot 0 is the terminal background. Contrast ratios are compared before
rounding.

The full check uses Bash, Omarchy 4.6.3, ImageMagick, FFmpeg and jq.
It checks image dimensions and compares each panorama with its source.
Omarchy's still-image inspector receives a poster frame for the loop and
writes `build/desktop.png`. The real media files go through theme staging,
intro resolution and video decoding. The test compares the intro's last
frame with the wallpaper in BT.709 and measures the change in luminance
across the loop boundary.

After committing the runtime files and `VERSION`, run `artwork/package.sh`.
It creates a versioned archive and SHA-256 checksum under `build/releases/`,
then compares the extracted files with the checkout.


## Build the screen packs

After `artwork/render.sh --all` and `artwork/motion.sh --all`, run
`artwork/packs.sh`. This needs zip, unzip, webpinfo and FFmpeg.
The script collects all 26 screen sizes in `build/sizes/`, tests
the nine archives and writes their checksums in `build/releases/`.
