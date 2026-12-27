# Artwork and verification

## The valley

A courier in a yellow jacket and a fork-tailed swallow share the mail
route. The morning light over the cliffs gives way to the green shade
of the fen and the sunset in the workshop. Each illustration pairs
the flat shadows and thin outlines of an animation cel with a painted
landscape. The characters, aircraft and settings are original to this
collection.

Each scene starts from three different drawings. The export sizes are
larger than the source paintings.

| Artwork | Original drawing | Used for |
| --- | ---: | --- |
| [Panoramas](masters) | 2172 × 724 | 32∶9, 32∶10, ultrawide |
| [Standard frames](academy) | 1448 × 1086 | 16∶9, 16∶10, 3∶2, 4∶3 |
| [Portraits](portraits) | 941 × 1672 | 9∶16 |

Real-ESRGAN x4plus-anime enlarges each drawing fourfold. The
[print pass](print.cpp) mixes in 12% of a bicubic enlargement to keep
some of the painted texture. In the first panorama, a separate
[1575 × 999 drawing](details/airmail.png) adds the pilot, glass canopy,
rigging and brass hinges to a 410 × 260 region. The original sky shows
through the lines between the sails.

Wind Post has three windmill details, one for each perspective
([panorama](details/windmill-wide.png), [standard](details/windmill-standard.png)
and [portrait](details/windmill-tall.png)). The print pass aligns the five
sails with the tower before cropping and dithering. The windmill lies
outside the ultrawide 21∶9 crop.

## Bayer dithering

The [frame list](frames.tsv) gives each display size an exact aspect-ratio
crop. The first size in each row lives in the repository. The extra sizes
go to the corresponding release ZIP.

The print pass saves the full-color frames at
quality 96 in `build/continuous/`. The [Bayer pass](bayer.mjs) uses these
same inputs for the whole scene, including the pilot, sky and foreground.
For each RGB555 color bin it picks a pair from 32 fixed colors and uses
the ranks of an 8 × 8 Bayer matrix to set their proportions. A matrix
cell covers 2 × 2 pixels on screens with a short edge of at least 2000
pixels, and one pixel on smaller displays.

The renderer applies the pattern after resizing. It saves lossless WebP,
decodes each export and checks every pixel against the result in memory.
All three 7680 × 2160 panoramas use the complete palette. A smaller
frame may use a subset.

Rebuilding uses a C++20 compiler, pkg-config, OpenCV 4 or 5,
libwebp, Node.js, ImageMagick 7 and Real-ESRGAN x4plus-anime. Keep the executable
`realesrgan-ncnn-vulkan` beside its `models/` directory and put it on
your path or set `REALESRGAN` to its absolute path. Set `MODELS` if
the weights are stored elsewhere. From the repository root, run

```sh
artwork/render.sh
```

Pass `--all` to also export the smaller sizes. Intermediate enlargements
stay in `build/scale/cels/`.

## Seed Flight

The [renderer](flight.cpp) projects each seed head as a ring of curved
filaments. The stalk tilts in the wind and the nearer seeds appear larger.
In the loop each seed leaves the frame before it wraps around. Its vertical
oscillation and spin complete whole cycles over the 18 seconds.
A small updraft lifts the seeds near the courier. In the intro they drift
left with the grasses and fade before the handoff to the still.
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

The [picker cover](../preview.png) pairs the [mail boat mark](mark.svg)
with the complete 4∶3 painting. Omarchy crops the 1536 × 864 preview
to a 768 × 475 card with slanted sides. The outer 150 pixels on each
side hold only paper and decorative stripes.

To rebuild the cover after `artwork/render.sh`, install `rsvg-convert`,
Inter and Source Serif 4 Display, then run

```sh
node artwork/preview.mjs
```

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

The full check uses Bash, Omarchy 4.6.3, ImageMagick, Node.js, FFmpeg and jq.
It verifies image dimensions and palette membership, then compares each
panorama with its source.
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
the nine archives, exports Wind Post as a full-resolution PNG and writes
their checksums in `build/releases/`.
