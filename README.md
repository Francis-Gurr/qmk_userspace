# QMK userspace

My QMK keymaps for a Falbatech Redox and a Boardsource Unicorne LP, kept outside the main QMK repository with [QMK External Userspace](https://docs.qmk.fm/newbs_external_userspace).

| Board | Target | Keymap |
|---|---|---|
| Redox (Pro Micro) | `redox/rev1/base` | `keyboards/redox/keymaps/francis` |
| Unicorne LP (RP2040) | `boardsource/unicorne` | `keyboards/boardsource/unicorne/keymaps/francis` |

## Setup

QMK is pinned as the `qmk_firmware` submodule. The Nix dev shell provides `qmk` and `keymap-drawer` and points `QMK_HOME` at the submodule, so nothing is installed globally.

1. Clone with `git clone --recurse-submodules`, or let `.envrc` fetch the submodule on first entry.
2. Run `direnv allow` once; entering the repo then loads the dev shell. Without direnv, use `nix develop` from the repo root.

## Build

- `qmk userspace-compile` builds every target listed in `qmk.json`, writing the `.hex` and `.uf2` files to the repo root.
- `qmk compile -kb <target> -km francis` builds one.

Every push also builds both in GitHub Actions, which uses the pinned submodule, and publishes them as the `latest` release.

## Update QMK

```sh
git -C qmk_firmware pull origin master
git submodule update --init --recursive
qmk userspace-compile
```

Commit the new submodule pointer once both targets build.
