{
  description = "QMK userspace dev shell";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-26.05";

  outputs =
    { nixpkgs, ... }:
    let
      forAllSystems = nixpkgs.lib.genAttrs [
        "x86_64-linux"
        "aarch64-linux"
      ];
    in
    {
      devShells = forAllSystems (
        system:
        let
          pkgs = nixpkgs.legacyPackages.${system};
        in
        {
          # Plain mkShell, not mkShellNoCC: `qmk c2json` needs a host cpp.
          default = pkgs.mkShell {
            packages = [
              pkgs.qmk
              pkgs.keymap-drawer
              # Mark tri-layer keys and reorder layers before drawing.
              pkgs.jq
              pkgs.yq-go
            ];
            # Build against the pinned submodule, not a global ~/qmk_firmware.
            shellHook = ''
              export QMK_HOME="$PWD/qmk_firmware"
            '';
          };
        }
      );
    };
}
