{ pkgs, lib, config, inputs, ... }:

{
  # https://devenv.sh/basics/
  env.GREET = "Lepi Labs synth badge";

  # https://devenv.sh/packages/
  packages = with pkgs; [
    arduino-ide
    #blender
    git
    git-lfs
    inkscape
    kicad
    python3
  ];

  scripts.hello.exec = ''
    echo hello from $GREET
  '';

  scripts.launch-arduino.exec = ''
    arduino-ide > /dev/null 2>&1 &
  '';

  # https://devenv.sh/basics/
  enterShell = ''
    hello
  '';

  # See full reference at https://devenv.sh/reference/options/
}
