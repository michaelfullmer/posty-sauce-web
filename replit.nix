{ pkgs }:
{
  deps = [
    pkgs.curl
    pkgs.libGL
    pkgs.mesa
    pkgs.xorg.libXcomposite
    pkgs.xorg.libXcursor
    pkgs.xorg.libXrandr
    pkgs.xorg.libXinerama
    pkgs.xorg.libXext
    pkgs.xorg.libX11
    pkgs.alsa-lib
    pkgs.freetype
    pkgs.git
    pkgs.pkg-config
    pkgs.cmake
   ];
}
