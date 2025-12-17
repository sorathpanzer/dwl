{
  description = "A development shell for dwl, pinned to NixOS 25.05 with all dependencies and pkg-config override.";

  inputs = {
    # Pinned to the 'nixos-25.05' stable branch for compatibility.
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-25.05";
    
    # A utility library for cross-system flakes
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs = { self, nixpkgs, flake-utils }:
    flake-utils.lib.eachDefaultSystem (system:
      let
        pkgs = nixpkgs.legacyPackages.${system};

        # List of dependencies needed to compile dwl
        dwlBuildInputs = with pkgs; [
          # Essential build tools
          gcc
          gnumake
          pkg-config
          
          # Core Wayland server development files
          wayland 
          
          # dwl dependencies
          fcft
          libdrm
          libinput
          wlroots_0_19 # Provides the correct headers/libraries
          libxkbcommon 
          wayland-protocols
	        wayland-scanner 
          pixman 
          lua5_4_compat
          fontconfig
          xorg.libX11
          xorg.libXft
          xorg.libXinerama
          
          # Optional for XWayland support (uncomment if you need it)
          # libxcb 
          # libxcb-wm
          # xorg.libX11
          # xorg.libXrandr
        ];

      in {
        # This is the environment you enter with 'nix develop'
        devShells.default = pkgs.mkShell {
          name = "dwl-dev-shell";
          
          # Dependencies will be available in the shell environment
          buildInputs = dwlBuildInputs;

          # 🚨 CRITICAL FIX: Alias wlroots-0.17.pc to wlroots-0.19.pc to satisfy the Makefile
          shellHook = ''
            # Create a temporary directory for the pkg-config alias
            mkdir -p /tmp/pkg-config-dwl-fix
            
            # Find the actual location of the wlroots-0.17.pc file
            WLR_PC_DIR=$(pkg-config --variable pc_path wlroots_0_17 | tr ":" "\n" | head -n 1)

            # Create a symlink to trick the Makefile into finding 'wlroots-0.19.pc'
            ln -sf "$WLR_PC_DIR/wlroots.pc" /tmp/pkg-config-dwl-fix/wlroots-0.19.pc
            
            # Add the temporary directory to the PKG_CONFIG_PATH
            export PKG_CONFIG_PATH="/tmp/pkg-config-dwl-fix:$PKG_CONFIG_PATH"
            
            echo "Entering dwl development shell (NixOS 25.05 package set)."
            echo "wlroots-0.19.pc fix applied via PKG_CONFIG_PATH."
            echo "You can now run 'make' and 'sudo make install' (if you have permissions)."
          '';
        };
      }
    );
}
