# QMK userspace

My QMK keymaps for a Falbatech Redox and a Boardsource Unicorne LP, kept outside the main QMK repository with [QMK External Userspace](https://docs.qmk.fm/newbs_external_userspace).

| Board | Target | Keymap |
|---|---|---|
| Redox (Pro Micro) | `redox/rev1/base` | `keyboards/redox/keymaps/francis` |
| Unicorne LP (RP2040) | `boardsource/unicorne` | `keyboards/boardsource/unicorne/keymaps/francis` |

Both boards type one layout, defined once in `users/francis/francis.h` as 42 keys per layer. Each keymap's `LAYOUT_wrapper` places those keys on its own board; the Redox leaves its 28 spare keys free apart from a gaming toggle, bottom right, and adds two gaming layers. Lighting follows the layer: underglow on the Redox, every key on the Unicorne.

## Setup

QMK is pinned as the `qmk_firmware` submodule. The Nix dev shell provides `qmk` and `keymap-drawer` and points `QMK_HOME` at the submodule, so nothing is installed globally.

1. Clone with `git clone --recurse-submodules`, or let `.envrc` fetch the submodule on first entry.
2. Run `direnv allow` once; entering the repo then loads the dev shell. Without direnv, use `nix develop` from the repo root.

## Build

- `qmk userspace-compile` builds every target listed in `qmk.json`, writing the `.hex` and `.uf2` files to the repo root.
- `qmk compile -kb <target> -km francis` builds one.

Every push also builds both in GitHub Actions, which uses the pinned submodule, and publishes them as the `latest` release.

## Draw the layout

`scripts/draw-layout.sh` draws every layer of each board with keymap-drawer, to `svg/redox.svg` and `svg/unicorne.svg`. It reads the board data from the pinned QMK, so it works offline.

- **Grid:** two rows, with Alphabet top centre and Symbols beneath it; Numbers and Function sit left, Navigation and Mouse right. The Redox adds its gaming layers in a fourth column. The order is `grid` at the top of the script.
- **Function layer:** reached by holding the Numbers and Navigation thumbs together (QMK's tri-layer). The drawing marks it as `FN` on the second thumb in each of those layers, and shows both thumbs held on Function.
- **Legends:** cut to four characters in `scripts/keymap-drawer.yaml`; add any new long keycode there.

Rerun it after changing a keymap and commit the SVGs with the change: Actions redraws them on every push and fails if the committed ones are stale or a keymap can't be drawn. In Hyprland, `SUPER + K` shows the plugged-in board's drawing as an overlay at the bottom of the screen, and closes it again.

## Flash

Flash as your own user: NixOS's `hardware.keyboard.qmk.enable` installs the udev rules. Plug in one half by USB, run the command, then enter that half's bootloader.

| Board | Command | Bootloader |
|---|---|---|
| Redox | `qmk flash -kb redox/rev1/base -km francis` | Press the reset button on the underside, or `QK_BOOT`, when it prints `reset your controller now`; Caterina waits about 8 s. Success ends with `bytes of flash verified`. |
| Unicorne LP | `qmk flash -kb boardsource/unicorne -km francis` | No reset button is reachable: press `QK_BOOT`, or hold the outer top key (top-left on the left half, top-right on the right) while plugging in. udiskie mounts `RPI-RP2` and qmk copies the `.uf2` onto it. |

`QK_BOOT` is the top-left key of the Function layer: hold the Numbers (Esc) and Navigation (Enter) thumbs together. It reboots only the half plugged in by USB, so the other half still needs its reset button or bootmagic.

- **Type with the left half plugged in.** Both boards treat the USB half as the left: the Redox sets `MASTER_LEFT`, and the Unicorne uses QMK's default.
- **One half or both?** A keymap change needs only the left half, which does the key lookup. Flash both after bumping QMK or changing split or hardware settings, since the link between halves can change between versions.
- **Redox TRRS:** connect or disconnect it only with both halves unpowered.
- **Check a flash:** `journalctl -k` shows each bootloader session, as `2341:0037` for the Redox and `2e8a:0003` for the Unicorne.

## Update QMK

```sh
git -C qmk_firmware pull origin master
git submodule update --init --recursive
qmk userspace-compile
```

Commit the new submodule pointer once both targets build.
