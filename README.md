# SplashAdwaita

The SplashOS libadwaita: upstream [libadwaita](https://gitlab.gnome.org/GNOME/libadwaita)
1.10.0 with the SplashOS desktop's look built in, so the shell, the login
screen and apps get it from the platform library instead of each carrying
its own CSS. It installs as `libadwaita-1` with the same soname and API: a
drop-in replacement, existing apps and the Rust `libadwaita` crate work
unchanged.

## What SplashOS adds

**Stylesheet** (`src/stylesheet/widgets/_splashos.scss`): GNOME 47's shell
sizes with Apple's restraint in the finish. Surfaces over windows and the
desktop (panel, menus, notifications, on-screen display) are **frosted**
neutral graphite with one hairline and a soft shadow; what is touched is a
flat white **fill** at 12 / 18 / 26% (rest, hover, pressed). No sheens, bevels
or tints: color comes from the wallpaper and the accent. Window colors
(`_colors.scss`) are neutral as well.

The compositor blurs behind a surface by its opacity (Wayfire's `blur` plugin,
patched in BuildScripts, set up in SplashShell's `data/wayfire.ini`): below
30% nothing (window shadows), fully from 56%. Keep new tints at 56% or more.

Style classes, meant for dark backdrops:

| Class / node | For |
|--------------|-----|
| `.frosted-glass` (`.liquid-glass`: the same as a pill) | a floating surface |
| `.glass-card` | a group on a frosted surface (notification, media player); with `.frosted-glass` it floats by itself |
| `button.glass` | a round button on either |
| `.panel`, `.panel.translucent` | the top bar (frosted; transparent over the overview) |
| `button.panel-button`, `menubutton.panel-button` | GNOME's 26px pill buttons in the 32px panel |
| `workspace-indicator` | the Activities dots (GNOME: 8px, inactive at 75%) |
| `popover.glass`, `.calendar-date` | frosted panel menus (the calendar) |
| `.quick-settings`, `popover.quick-settings-popover` | the quick settings menu |
| `.slider-row` | icon + slider rows (volume, brightness) |
| `.osd-level` | the volume / brightness on-screen display |
| `entry.pill`, `searchentry.pill` | fully rounded glass entries |
| `.dash`, `.dash-item`, `.dash-separator`, `.running-dot` | the dash (GNOME: 12px padding, 28px radius, 64px icons) |
| `popover.dash-menu` | the dash / app grid icon menu |
| `.app-grid`, `.app-tile`, `.overview-glass` | the app grid (96px icons, 24px tiles) and its tint |
| `window.frosted` | an app window with a glass sidebar (below) |

**Frosted app windows**: `AdwNavigationSplitView` and `AdwOverlaySplitView`
put `.frosted` on their window while they are in it (counted, so several
split views share it; `adw-widget-utils.c`). Such a window paints no
background of its own: the content pane paints the window background, the
sidebar a translucent one, so a hint of the blurred desktop
shows through the sidebar like on macOS. A collapsed overlay sidebar stays opaque (it lies
over the content). Flatpak apps use the runtime's libadwaita and keep the
stock look.

**Reduced graphics**: with `reduced-graphics` on in the GSettings schema
`com.splashos.desktop` (`data/`, installed with the library), running apps
paint every glass surface solid (`src/stylesheet/reduced.css`). SplashShell
switches the compositor's blur off with the same key; it is in Settings'
Appearance page. A new translucent surface needs a solid color there.

**Maximize button**: with `maximize-menu` on in the same schema it shows
another icon (`src/stylesheet/maximize-menu.css`), live as well. SplashShell
sets it while the button opens its menu instead of filling the screen.

**No accent color**: `ADW_ACCENT_COLOR_NONE`, a neutral gray, for the switch
in Settings' Appearance page. The accent color comes from the settings
portal (`accent-color`; SplashOS patches xdg-desktop-portal-gtk to offer it).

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

Tests: `tests/test-feature-toggle.c`, `tests/test-workspace-indicator.c`,
the frosted class in `tests/test-navigation-split-view.c`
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
desktop-splash edition, replacing upstream libadwaita 1.10.0; the bootloader
edition keeps the upstream one. `.github/workflows/package.yml` publishes the
source tarball SourceStream picks up.

To move to a newer libadwaita: extract the new release over this tree, keep
the files above (and their lines in `src/meson.build`, `src/adwaita.h`,
`src/stylesheet/meson.build`, `src/stylesheet/_widgets.scss`,
`tests/meson.build`) and re-apply the frosted-window hooks (the
`adw_widget_frosted_*` calls in the two split views' root/unroot, the
helpers at the end of `adw-widget-utils.c`, the test in
`tests/test-navigation-split-view.c`), delete the release's prebuilt `src/stylesheet/*.css`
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
meson setup _build -Ddocumentation=true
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

