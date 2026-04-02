{
  description = "A very basic flake";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";
  };
  outputs =
    { self, nixpkgs }:
    let
      system = "aarch64-darwin";
      pkgs = import nixpkgs { inherit system; };
    in
    {

      packages.${system} = rec {
        main = pkgs.stdenv.mkDerivation (attrs: {
          pname = "termidraw";
          version = "0";

          src = ./.;
          nativeBuildInputs = with pkgs; [
            gcc
            gnumake
            pkg-config
          ];
          buildInputs = with pkgs; [
            ncurses.dev
          ];
        });
        default = main;
      };
    };
}
