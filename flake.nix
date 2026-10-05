{
  description = "C++26 dev environment (GCC 16 + reflection)";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs =
    {
      self,
      nixpkgs,
      flake-utils,
    }:
    flake-utils.lib.eachDefaultSystem (
      system:
      let
        pkgs = import nixpkgs { inherit system; };
        stdenv = pkgs.gcc16Stdenv;
      in
      {
        devShells.default = (pkgs.mkShell.override { inherit stdenv; }) {
          packages =
            with pkgs;
            [
              # build
              cmake
              ninja
              ccache
              mold
              pkg-config

              # libs
              gtest
              gbenchmark

              # tooling
              clang-tools # clangd, clang-tidy, clang-format
              cmake-language-server
              cmake-format
              gdb
              valgrind
              hyperfine
            ]
            ++ lib.optionals stdenv.isLinux [ linuxPackages.perf ];

          CMAKE_GENERATOR = "Ninja";
          CMAKE_EXPORT_COMPILE_COMMANDS = "ON";
          CMAKE_CXX_COMPILER_LAUNCHER = "ccache";
        };
      }
    );
}
