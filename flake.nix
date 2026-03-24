{
  description = "Pong game using eepp";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixpkgs-unstable";

    eepp = {
      url = "github:rucadi/eepp";
      inputs.nixpkgs.follows = "nixpkgs";
    };
  };

  outputs = { self, nixpkgs, eepp }:
    let
      systems = [ "x86_64-linux" "aarch64-linux" ];
      forEachSystem = f: nixpkgs.lib.genAttrs systems (system:
        f {
          pkgs = import nixpkgs { inherit system; };
          eeppPkg = eepp.packages.${system}.eepp;
        }
      );
    in {

      packages = forEachSystem ({ pkgs, eeppPkg }: {
        default = pkgs.stdenv.mkDerivation {
          name = "pong";
          pname = "pong";
          src = self;

          buildInputs = [
            eeppPkg
            pkgs.glew
          ];

          buildPhase = ''
            g++ -std=c++23 pong.cpp -l eepp -o pong
          '';

          installPhase = ''
            mkdir -p $out/bin
            cp pong $out/bin/
          '';
        };
      });


    };
}