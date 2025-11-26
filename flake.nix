{
  description = "FLTK-based Federated Wiki fat client (C++/FLTK dev shell)";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-24.05";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs = { self, nixpkgs, flake-utils, ... }:
    flake-utils.lib.eachDefaultSystem (system:
      let
        pkgs = import nixpkgs { inherit system; };
      in {
        devShells.default = pkgs.mkShell {
          name = "fltk-fedwiki-client";

          buildInputs = with pkgs; [
            cmake
            ninja
            pkg-config
            fltk
            git
            gdb
            clang-tools
          ];

          shellHook = ''
            echo "🧱 fltk-fedwiki-client dev shell for ${system}"
            # Prefer clang on macOS; harmless on Linux too
            export CC=clang
            export CXX=clang++
          '';
        };
      });
}
