{
  description = "Local ZMK build environment for torabo-tsuki LP";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-25.05";

  outputs = { nixpkgs, ... }:
    let
      systems = [ "x86_64-linux" "aarch64-darwin" ];
      devShell = pkgs:
        let
          python = pkgs.python3.withPackages (ps: with ps; [
            west
            pyelftools
            pyyaml
            pykwalify
            packaging
            intelhex
            protobuf
            grpcio-tools
            setuptools
          ]);
        in pkgs.mkShell {
          packages = with pkgs; [
            python
            cmake
            ninja
            dtc
            gcc-arm-embedded
            protobuf
            git
          ];
          ZEPHYR_TOOLCHAIN_VARIANT = "gnuarmemb";
          GNUARMEMB_TOOLCHAIN_PATH = "${pkgs.gcc-arm-embedded}";
        };
    in {
      devShells = nixpkgs.lib.genAttrs systems (system: {
        default = devShell nixpkgs.legacyPackages.${system};
      });
    };
}
