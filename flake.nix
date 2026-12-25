{
  description = "Development environment for RmlUi-Accessibility";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-26.11";

  outputs =
    { nixpkgs, ... }:
    {
      devShells = nixpkgs.lib.genAttrs [ "x86_64-linux" "aarch64-linux" ] (
        system:
        let
          pkgs = nixpkgs.legacyPackages.${system};
        in
        {
          default = pkgs.mkShell {
            packages = with pkgs; [
              cmake
              ninja
              pkg-config
              git
              cargo
              rustc
              freetype
              sdl3
              sdl3-image

              # Isolated AT-SPI and Orca integration tests.
              dbus
              glib
              gobject-introspection
              gtk3
              at-spi2-core
              xorg-server
              orca
              (python3.withPackages (p: [ p.pygobject3 p.pytest ] ++ orca.pythonPath))
            ];

            shellHook = ''
              export PATH="${pkgs.at-spi2-core}/libexec:$PATH"
              export XDG_DATA_DIRS="$GSETTINGS_SCHEMAS_PATH:$XDG_DATA_DIRS"
            '';

            RMLUI_ACCESSIBILITY_LAVAPIPE = "${pkgs.mesa}/share/vulkan/icd.d/lvp_icd.${pkgs.stdenv.hostPlatform.parsed.cpu.name}.json";
          };
        }
      );
    };
}
