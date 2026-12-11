# SplashAdwaita

The SplashOS libadwaita: upstream [libadwaita](https://gitlab.gnome.org/GNOME/libadwaita)
1.6.2 with the SplashOS desktop's look built in, so the shell, the login
screen and apps get it from the platform library instead of each carrying
its own CSS. It installs as `libadwaita-1` with the same soname and API: a
drop-in replacement, existing apps and the Rust `libadwaita` crate work
unchanged.

## What SplashOS adds

**Stylesheet** (`src/stylesheet/widgets/_splashos.scss`), style classes in
GNOME 47 shapes, meant for dark backdrops:

| Class / node | For |
|--------------|-----|
| `.panel`, `.panel.translucent` | the top bar (black; transparent over the overview) |
| `button.panel-button`, `menubutton.panel-button` | flat pill buttons in the panel |
| `.quick-settings`, `popover.quick-settings-popover` | the quick settings menu |
| `.slider-row` | icon + slider rows (volume, brightness) |
| `.osd-level` | the volume / brightness on-screen display |
| `entry.pill`, `searchentry.pill` | fully rounded translucent entries |
| `.dash`, `.dash-item`, `.dash-separator`, `.running-dot` | the dash |
| `.app-grid`, `.app-tile` | the app grid |

**Widgets** (C, exported like every `adw_*` symbol, with GObject
introspection):

- `AdwFeatureToggle` (CSS `feature-toggle`): a quick settings tile with an
  icon, title, subtitle, on/off state (`active`, accent color) and an
  optional arrow (`has-menu`). `toggled` fires only for user clicks, never
  when `active` is set from code, so it can mirror system state without
  echoing it back. `menu-activated` fires for the arrow.
- `AdwWorkspaceIndicator` (CSS `workspace-indicator` > `dot`, `dot.active`):
  the workspaces as dots, the current one as a pill (`n-workspaces`,
  `current`).

Tests: `tests/test-feature-toggle.c`, `tests/test-workspace-indicator.c`
(`meson test -C _build`; with a GTK 3-era `~/.config/gtk-4.0/settings.ini`
set `XDG_CONFIG_HOME` to an empty directory, warnings are fatal there).

Rust: SplashShell binds the two widgets in `src/adwx.rs`.

## Building

The prebuilt stylesheet of the release tarball is removed: it is compiled
from SCSS at build time, which needs `sassc` (meson falls back to the
`sassc` subproject when it is missing and downloads are allowed).

    meson setup _build -Dintrospection=disabled -Dvapi=false
    ninja -C _build

In SplashOS it is the `splash_adwaita` package (BuildScripts) of the
desktop-splash edition, replacing upstream libadwaita 1.6.2; the bootloader
edition keeps upstream 1.5.6. `.github/workflows/package.yml` publishes the
source tarball SourceStream picks up.

To move to a newer libadwaita: extract the new release over this tree, keep
the files above (and their lines in `src/meson.build`, `src/adwaita.h`,
`src/stylesheet/meson.build`, `src/stylesheet/_widgets.scss`,
`tests/meson.build`), delete the release's prebuilt `src/stylesheet/*.css`
(except `empty.css`), and bump the BuildScripts/configuration version.

---

# Adwaita

Building blocks for modern GNOME applications.

## License

Libadwaita is licensed under the LGPL-2.1+.

## Building

We use the Meson (and thereby Ninja) build system for libadwaita. The quickest
way to get going is to do the following:

```sh
meson setup _build
ninja -C _build
ninja -C _build install
```

For build options see [meson_options.txt](./meson_options.txt). E.g. to enable documentation:

```sh
meson setup _build -Dgtk_doc=true
ninja -C _build
```

## Usage

There's a C example:

```sh
_build/run _build/demo/adwaita-1-demo
```

## Documentation

The documentation can be found online
[here](https://gnome.pages.gitlab.gnome.org/libadwaita/doc/).

## Getting in Touch

Matrix room: [#libadwaita:gnome.org](https://matrix.to/#/#libadwaita:gnome.org)
