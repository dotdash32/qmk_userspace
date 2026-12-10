# Keymaps Visualized

Separately maintained `keymap-drawer` visualizations to make it easier to see what's happening under the hood across both QMK and Kanata layouts. Both diagrams share [`viz/config.yaml`](config.yaml).

## Layouts

- **[QMK / Minidox 3x5+3](dotdash_user/README.md)** (`users/dotdash/viz/keymap_3x5_3.svg`) — Core 36-key split layout based on `dotdash.h` and `dotdash_layers.h`.
- **[Kanata / MacBook ANSI](kanata/README.md)** (`kanata/viz/keymap_laptop.svg`) — `kanata/keymaps/hrm-prior-idle.kbd` overlaid on the Apple MacBook internal keyboard (`macbook_ansi.json`).

## Building

Requires [`keymap-drawer`](https://github.com/caksoylar/keymap-drawer) (`keymap` on `PATH`).

To rebuild all visualizations at once:

```bash
./viz/build.sh
```

See the individual READMEs linked above ([QMK / Minidox](dotdash_user/README.md), [Kanata / MacBook](kanata/README.md)) for per-layout build instructions.
