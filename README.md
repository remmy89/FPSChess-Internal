# Unreal Internal Base

A DirectX 11 internal cheat for FPS Chess, featuring a modern ImGui menu and a comprehensive feature set.

## Features

### Visuals
- **ESP**: Box, Lines, and Name ESP for players/actors.
- **Visibility Check**: Different colors for visible and occluded targets.
- **Stream Proof**: Uses `SetWindowDisplayAffinity` to hide the overlay from capture software like OBS or Discord.

### Aimbot
- **Smooth Aimbot**: Customizable smoothing for natural-looking aim.
- **FOV**: Adjustable Field of View for the aimbot.
- **Visibility Check**: Ensures the aimbot only targets visible enemies.
- **Custom Keybind**: Set your preferred key for aimbot activation.

### Miscellaneous
- **FOV Changer**: Modify your in-game field of view.
- **Movement**: Speed Hack, Noclip, Infinite Jump.
- **Combat**: God Mode, Rapid Fire, One Hit Kill, No Cooldown, Remove Spread, Remove Arrow Drop, Penetration.
- **Utility**: Disable AI, Disable VFX, Invisibility, Block Shoot/Move/Abilities.
- **Config System**: Save and load your settings automatically (stored in `C:\Config`).

## Getting Started

### Prerequisites
- **Visual Studio 2022**: With C++ desktop development workload installed.
- **DirectX SDK (June 2010)**: Required for some legacy headers/libraries if not using modern Windows SDK alternatives.
- **C++23 Standard**: The project is configured to use the latest C++ features.

### Building
1. Clone the repository.
2. Open `UnrealSDKBase.sln` in Visual Studio 2022.
3. Set the configuration to **Release | x64**.
4. Build the solution (Ctrl+Shift+B).
5. The resulting DLL (`FPSChess_Internal.dll`) will be located in the `UnrealSDKBase/Build/` directory.

## Usage
1. Launch the target game.
2. Use a DLL injector of your choice to inject the compiled DLL into the game process.
3. Press **INSERT** to toggle the ImGui menu.

## Credits
- [GLX-ILLUSION](https://github.com/GLX-ILLUSION/Unreal-Internal-Base) - Internal Base Source.
- [UnknownCheats](https://www.unknowncheats.me/forum/general-graphics/693336-directx11-imgui-menu.html) - DirectX 11 ImGui Menu Source.
- [Kiero](https://github.com/Rebzzel/kiero) - Universal graphical hook for D3D9-D3D12.
- [ImGui](https://github.com/ocornut/imgui) - Bloat-free Graphical User interface for C++.
- [MinHook](https://github.com/TsudaKageyu/minhook) - The Minimalistic x86/x64 API Hooking Library.

## Disclaimer
This project is for educational purposes only. Using cheats in online games can lead to bans. Use at your own risk.
