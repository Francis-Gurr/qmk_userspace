#!/usr/bin/env bash
# Draws every layer of each board to svg/<board>.svg, straight from its keymap.
set -euo pipefail

cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

# Drawn in two rows, top then bottom: Alphabet top centre, Symbols under it, the rest beside the hand that holds them.
# A board skips the layers it lacks; layers not listed go last.
grid=(NUMBERS ALPHABET NAVIGATION GAME1 FUNCTION SYMBOLS MOUSE GAME2)

title() { echo "${1:0:1}$(tr '[:upper:]' '[:lower:]' <<<"${1:1}")"; }

draw() {
    local board=$1 kb=$2 keymap=keyboards/$3/keymaps/francis/keymap.c
    local preprocessed=$tmp/$board.c json=$tmp/$board.json

    # c2json runs cpp without include paths, so expand users/francis first.
    cpp -P -DQMK_KEYBOARD_H='"/dev/null"' -I users/francis "$keymap" >"$preprocessed"

    # The layers this board defines, in keymap order: the shared enum can hold layers it lacks.
    local layers
    layers=$(grep -o '\[_[A-Z0-9_]*\] *= *LAYOUT' "$preprocessed" | sed 's/^\[_\([A-Z0-9_]*\)\].*/\1/' || true)
    if [[ -z $layers ]]; then
        echo "$keymap: no [_LAYER] = LAYOUT... entries found" >&2
        return 1
    fi

    qmk c2json -kb "$kb" -km francis - <"$preprocessed" >"$json"

    # QMK's tri-layer is invisible to keymap-drawer, so mark the third layer on the keys that reach it.
    local tri
    tri=$(grep -oh 'update_tri_layer_state(state, *_[A-Z0-9_]*, *_[A-Z0-9_]*, *_[A-Z0-9_]*)' users/francis/*.c "$(dirname "$keymap")"/*.c 2>/dev/null |
        grep -o ', *_[A-Z][A-Z0-9_]*' | sed 's/^, *_//' || true)
    jq --argjson keymap "$(jq -Rn '[inputs]' <<<"$layers")" --argjson tri "$(jq -Rn '[inputs | select(. != "")]' <<<"$tri")" '
        def at($name): $keymap | index($name);
        def holds($layer): [.layers[0] | to_entries[] | select(.value | test("^(LT|MO)\\(_" + $layer + "\\b")) | .key][0];
        def mark($on; $pos; $to):
            if $pos == null then . else
                .layers[at($on)][$pos] |= (if test("^(KC_TRNS|KC_TRANSPARENT|_______)$") then "MO(_" + $to + ")" else . end)
            end;
        if ($tri | length) == 3 and ($tri | all(at(.) != null)) then
            holds($tri[1]) as $b | holds($tri[0]) as $a | mark($tri[0]; $b; $tri[2]) | mark($tri[1]; $a; $tri[2])
        else . end
    ' "$json" >"$json.new"
    mv "$json.new" "$json"

    # keymap-drawer only follows layer keys that name a layer by its position in the keymap.
    local i=0 layer names=()
    for layer in $layers; do
        sed -i "s/\b_$layer\b/$i/g" "$json"
        names+=("$(title "$layer")")
        i=$((i + 1))
    done

    # The board's info JSON keeps keymap-drawer offline.
    qmk info -kb "$kb" -f json >"$tmp/$board.info.json"
    keymap -c scripts/keymap-drawer.yaml parse -q "$json" -l "${names[@]}" >"$tmp/$board.yaml"

    # Reorder only after parsing: keymap-drawer takes the first layer as the base when it marks held keys.
    local drawn=()
    for layer in "${grid[@]}"; do
        if grep -qx "$layer" <<<"$layers"; then
            drawn+=("$(title "$layer")")
        fi
    done
    for layer in "${names[@]}"; do
        if [[ " ${drawn[*]} " != *" $layer "* ]]; then
            drawn+=("$layer")
        fi
    done
    yq -o json "$tmp/$board.yaml" |
        jq --argjson drawn "$(printf '%s\n' "${drawn[@]}" | jq -Rn '[inputs]')" \
            '.layers as $layers | .layers = ([$drawn[] | {key: ., value: $layers[.]}] | from_entries)' >"$tmp/$board.drawn.json"

    # Two rows of layers fit a wide, short screen.
    printf 'draw_config:\n  n_columns: %d\n' $(((i + 1) / 2)) >"$tmp/$board.columns.yaml"
    keymap -c scripts/keymap-drawer.yaml draw -j "$tmp/$board.info.json" "$tmp/$board.drawn.json" "$tmp/$board.columns.yaml" >"svg/$board.svg"
}

mkdir -p svg
draw redox redox/rev1/base redox
draw unicorne boardsource/unicorne boardsource/unicorne
