# Keymaps visualized (Kanata / MacBook)

Separately maintained keymap visualizations to make it easier to see what's happening under the hood. These are based on `kanata/keymaps/hrm-prior-idle.kbd` overlaid on the Apple MacBook ANSI laptop keyboard layout (`macbook_ansi.json`), sharing styling from `viz/config.yaml`.

### building

```bash
./kanata/viz/build.sh
```

Or run `keymap-drawer` directly:

```bash
cd qmk_userspace
keymap -c viz/config.yaml draw kanata/viz/keymap_laptop.yaml \
    > kanata/viz/keymap_laptop.svg
```
