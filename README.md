![Space Wind Light for Omarchy. A red-sailed mail boat flies above an estuary between green hills.](docs/cover.webp)

**Space Wind Light** is a light theme for [Omarchy](https://omarchy.org/).
The morning post travels by sail, giant flowers lean into the wind, and a
survey plane rests above the clouds. The three landscapes share a palette
of ivory, deep teal and poppy red.

[Install](#install) · [Wallpapers](#wallpapers) · [Colors and contrast](#colors-and-contrast) · [Motion](#motion) · [Extras](#extras) · [Release 1.0.0](https://github.com/priard/omarchy-theme-spacewind-light/releases/tag/v1.0.0)

![Neovim and Foot on the 32∶9 Wind Post desktop. The mail boat remains visible between the windows.](docs/desktop.webp)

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

Download the [theme archive](https://github.com/priard/omarchy-theme-spacewind-light/releases/download/v1.0.0/space-wind-light-1.0.0.tar.gz)
and its [SHA-256 checksum](https://github.com/priard/omarchy-theme-spacewind-light/releases/download/v1.0.0/space-wind-light-1.0.0.tar.gz.sha256).
From that directory, verify the download and unpack into a fresh folder.

```sh
dest="$HOME/.config/omarchy/themes/space-wind-light"
sha256sum -c space-wind-light-1.0.0.tar.gz.sha256 &&
  mkdir -p "$HOME/.config/omarchy/themes" &&
  mkdir "$dest" &&
  tar -xzf space-wind-light-1.0.0.tar.gz --strip-components=1 -C "$dest"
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

![Wind Post over the valley, Glassreed Fen with a floating garden and Kestrel Works at sunset.](docs/valley.webp)

| Landscape | 32∶9 · 7680 × 2160 | 16∶9 · 3840 × 2160 | 16∶10 · 3456 × 2160 |
| --- | --- | --- | --- |
| Wind Post | [Panorama](backgrounds/1-wind-post.webp) | [Widescreen](editions/16x9/1-wind-post.webp) | [Laptop](editions/16x10/1-wind-post.webp) |
| Glassreed Fen | [Panorama](backgrounds/2-glassreed-fen.webp) | [Widescreen](editions/16x9/2-glassreed-fen.webp) | [Laptop](editions/16x10/2-glassreed-fen.webp) |
| Kestrel Works | [Panorama](backgrounds/3-kestrel-works.webp) | [Widescreen](editions/16x9/3-kestrel-works.webp) | [Laptop](editions/16x10/3-kestrel-works.webp) |

The installed panoramas fill narrower screens with a center crop. The
taller editions bring back more sky and foreground. In Wind Post, the
boat moves to the right to make room for the sail pumps.

Open the [offline gallery](docs/index.html) from a local checkout to compare
all four frames, including a 21∶9 crop. To try the taller Wind Post edition
from the repository root, run

```sh
omarchy theme bg set "$PWD/editions/16x10/1-wind-post.webp"
```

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
