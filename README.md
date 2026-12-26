![Space Wind Light for Omarchy. A courier in yellow waves a sealed letter at a flying mail boat.](docs/cover.webp)

**Space Wind Light** is a light theme for [Omarchy](https://omarchy.org/).
One letter is still in the satchel when the mail boat takes off.
The courier races up the headland, a swallow at her shoulder.
Follow them from the windy coast to the quiet of the glassreeds
and home to the hangar above the clouds.

**The 32-color edition** uses an 8 × 8 Bayer pattern across the entire
scene. [Download Wind Post as a 7680 × 2160 PNG](https://github.com/priard/omarchy-theme-spacewind-light/releases/download/v1.3.0/space-wind-light-1.3.0-wind-post-7680x2160.png)
or [choose a size for your display](#wallpapers).

[Install](#install) · [Wallpapers](#wallpapers) · [Colors and contrast](#colors-and-contrast) · [Motion](#motion) · [Extras](#extras) · [Release 1.3.0](https://github.com/priard/omarchy-theme-spacewind-light/releases/tag/v1.3.0)

![Neovim and Foot on the 32∶9 Wind Post desktop. The courier and mail boat are visible between the windows.](docs/desktop.webp)

## Install

Tested with Omarchy 4.6.3. Give the folder the name below so the picker shows
**Space Wind Light**. The second command applies the theme. Skip it to keep
your current desktop.

```sh
git clone https://github.com/priard/omarchy-theme-spacewind-light.git \
  "$HOME/.config/omarchy/themes/space-wind-light" &&
  omarchy theme set "Space Wind Light"
```

Open the theme picker with **Ctrl + Shift + Super + Space** and look for the
[airmail cover](preview.png). For a different view, run `omarchy theme bg next`.

<details>
<summary>Install the smaller release archive</summary>

Download the [theme archive](https://github.com/priard/omarchy-theme-spacewind-light/releases/download/v1.3.0/space-wind-light-1.3.0.tar.gz)
and its [SHA-256 checksum](https://github.com/priard/omarchy-theme-spacewind-light/releases/download/v1.3.0/space-wind-light-1.3.0.tar.gz.sha256).
From that directory, verify the download and unpack into a fresh folder.

```sh
dest="$HOME/.config/omarchy/themes/space-wind-light"
sha256sum -c space-wind-light-1.3.0.tar.gz.sha256 &&
  mkdir -p "$HOME/.config/omarchy/themes" &&
  mkdir "$dest" &&
  tar -xzf space-wind-light-1.3.0.tar.gz --strip-components=1 -C "$dest"
```

Select the theme when ready. The archive includes the panoramas, videos,
palette, shell, keyboard color, picker cover and optional text art. The
gallery, source artwork and alternate frames live in this repository.

</details>

<details>
<summary>Use the native installer or update an existing checkout</summary>

Omarchy 4.6.3 derives `theme-spacewind-light` from the repository name.
The native installer displays **Theme Spacewind Light** and immediately
applies it. It replaces any existing directory with that name. Use one
installation method to avoid duplicate entries in the picker.

```sh
omarchy theme install https://github.com/priard/omarchy-theme-spacewind-light.git
```

To update the recommended Git installation with Space Wind Light active,
run the following. Substitute `theme-spacewind-light` if you used the
native installer.

```sh
git -C "$HOME/.config/omarchy/themes/space-wind-light" pull --ff-only &&
  omarchy theme refresh
```

</details>

## Wallpapers

![The courier signals the mail boat, drifts beneath the glassreeds and watches the sunset from the hangar.](docs/valley.webp)

For the cleanest dot pattern, match your screen’s physical resolution.
Resizing a dithered image can soften the dots or create interference
patterns. Each size below was dithered separately and saved as lossless
WebP. The interface keeps its own ivory and teal palette.

Choose the ZIP that contains your screen resolution. Each folder includes
all three scenes, with 78 WebP files across the eight packs. The ultrawide
pack fits each panel individually, including 3440 × 1440 and 5120 × 2160.
Each size uses the panel’s exact proportions.

| Download all three scenes | Resolutions in the ZIP |
| --- | --- |
| [32∶9](https://github.com/priard/omarchy-theme-spacewind-light/releases/download/v1.3.0/space-wind-light-1.3.0-32x9.zip) | 7680 × 2160, 5120 × 1440, 3840 × 1080 |
| [32∶10](https://github.com/priard/omarchy-theme-spacewind-light/releases/download/v1.3.0/space-wind-light-1.3.0-32x10.zip) | 7680 × 2400, 3840 × 1200 |
| [Ultrawide](https://github.com/priard/omarchy-theme-spacewind-light/releases/download/v1.3.0/space-wind-light-1.3.0-21x9.zip) | 5120 × 2160, 3840 × 1600, 3440 × 1440, 2560 × 1080 |
| [16∶9](https://github.com/priard/omarchy-theme-spacewind-light/releases/download/v1.3.0/space-wind-light-1.3.0-16x9.zip) | 5120 × 2880, 3840 × 2160, 2560 × 1440, 1920 × 1080 |
| [16∶10](https://github.com/priard/omarchy-theme-spacewind-light/releases/download/v1.3.0/space-wind-light-1.3.0-16x10.zip) | 4608 × 2880, 3840 × 2400, 2880 × 1800, 2560 × 1600, 1920 × 1200 |
| [3∶2](https://github.com/priard/omarchy-theme-spacewind-light/releases/download/v1.3.0/space-wind-light-1.3.0-3x2.zip) | 4320 × 2880, 3000 × 2000 |
| [4∶3](https://github.com/priard/omarchy-theme-spacewind-light/releases/download/v1.3.0/space-wind-light-1.3.0-4x3.zip) | 3840 × 2880, 2732 × 2048, 2048 × 1536 |
| [9∶16](https://github.com/priard/omarchy-theme-spacewind-light/releases/download/v1.3.0/space-wind-light-1.3.0-9x16.zip) | 2160 × 3840, 1440 × 2560, 1080 × 1920 |

[Checksums for all packs](https://github.com/priard/omarchy-theme-spacewind-light/releases/download/v1.3.0/space-wind-light-1.3.0-packs.sha256) · [Browse individual editions](editions)

**The standard install uses the 7680 × 2160 panoramas.** Each scene has
three original compositions. The wide shots follow the coastline, the
desktop frames bring the action closer, and the portraits give the
clouds, flower canopy and hangar rafters room overhead.

![Three vertical scenes showing a courier, her swallow and a day on the mail route.](docs/portrait.webp)

Earlier releases include the [full-color illustrations](https://github.com/priard/omarchy-theme-spacewind-light/releases/tag/v1.2.0)
and the [landscapes without the courier](https://github.com/priard/omarchy-theme-spacewind-light/releases/tag/v1.1.0).

To try the 3440 × 1440 version after extracting the ultrawide pack, run
this command from the folder that contains the resolution directories.

```sh
omarchy theme bg set "$PWD/3440x1440/1-wind-post.webp"
```

Open the [gallery](docs/index.html) locally from a Git checkout. Choose
a scene and frame, press **1∶1** and scroll to inspect the details.
Choose **Full scene** to see the whole frame again. The images work
offline. The ZIP links point to GitHub.

<details>
<summary>Inspect the mail boat at full size</summary>

This 880 × 620 crop comes directly from the 7680 × 2160 wallpaper.
Look for the pilot at the wheel, the reflected clouds and the brass rivets.

![The pilot under a curved glass canopy with the clouds reflected in its panes.](docs/detail.png)

These exports use enlarged artwork and a separate high-resolution drawing
of the mail boat. [Source sizes and export process](artwork/README.md#the-valley)

</details>

## Colors and contrast

![ANSI slots 0 through 15 and the four main contrast readings.](docs/palette.png)

The [palette](colors.toml) pairs deep blue-green ink with warm ivory.
A sea-green to blue edge marks the focused window. Opaque [shell surfaces](shell.toml)
keep the artwork behind the menus, bar, launcher, notifications, password
prompt and lock field. Supported keyboards pick up a [mint backlight](keyboard.rgb).

| Color pair | Contrast |
| --- | ---: |
| Body text on ivory | 13.03∶1 |
| Selected text in Foot | 12.70∶1 |
| Ivory on the teal accent | 8.02∶1 |
| Lowest of the 15 ANSI inks on ivory | 6.25∶1 |
| Lowest syntax color on mint selection | 4.60∶1 |
| Lowest focus gradient sample on ivory | 5.54∶1 |

The [contrast check](artwork/check-colors.py) uses the [WCAG 2.2 contrast formula](https://www.w3.org/TR/WCAG22/#dfn-contrast-ratio).
Body and selected text exceed the [7∶1 enhanced threshold](https://www.w3.org/TR/WCAG22/#contrast-enhanced).
The other tested syntax pairs meet the [4.5∶1 text threshold](https://www.w3.org/TR/WCAG22/#contrast-minimum).
We check focus borders against the [3∶1 non-text threshold](https://www.w3.org/TR/WCAG22/#non-text-contrast).
The measurements cover specific pairs. App overrides, transparency, custom
syntax rules and other interface states can change what you see.

Omarchy generates the app settings from the palette, including Foot,
Kitty, Ghostty, Alacritty, Neovim, VS Code and T3 Code. Choose **Omarchy**
in T3 Code to follow desktop theme changes.

## Motion

The [Wind Post intro](backgrounds/intros/1-wind-post.mp4) carries seeds over
the valley for 4.5 seconds and settles on the first panorama. Omarchy plays
it when background intros and Hyprland animations are enabled.
The alternate editions have no matching intro.

[Seed Flight](backgrounds/4-seed-flight.mp4) is a separate 18-second loop
over Glassreed Fen. Both videos are silent, with a fixed camera.
The videos start from the dithered panoramas. The moving seeds and HEVC
compression introduce extra shades. The stills preserve the exact palette.
The [7680 × 2160 motion pack](https://github.com/priard/omarchy-theme-spacewind-light/releases/download/v1.3.0/space-wind-light-1.3.0-motion-32x9.zip)
is available separately for systems that can decode 10-bit HEVC at that
resolution. The included intro runs at 60 fps and the loop at 30 fps.
For a completely still desktop, use the second or third wallpaper.
To switch directly between the moving and still marsh, run either command.

```sh
omarchy theme bg set "$HOME/.local/state/omarchy/current/theme/backgrounds/4-seed-flight.mp4"
omarchy theme bg set "$HOME/.local/state/omarchy/current/theme/backgrounds/2-glassreed-fen.webp"
```

## Extras

The [mail boat](artwork/mark.svg) also comes as text art for
[About](extras/about.txt) and the [screensaver](extras/screensaver.txt).
Installing the theme leaves your existing branding and lock design alone.
Try the screensaver once without changing your idle settings.

```sh
omarchy launch screensaver force --effect beams \
  --input "$HOME/.local/state/omarchy/current/theme/extras/screensaver.txt"
```

To use the small mark, open `omarchy branding about text` and paste
the contents of `extras/about.txt`. Save your previous logo first.
Branding is shared across themes, and other branding hooks can change it.

[Artwork and verification](artwork/README.md) · [Changelog](CHANGELOG.md)
