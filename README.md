# Palette editor for MK1
A plugin for Mortal Kombat 1 which allows you to create, edit, load and save your own palettes.

> [!IMPORTANT]
> This plugin requires [MK1Hook](https://github.com/ermaccer/MK1Hook/) (or [my fork](https://github.com/GhostyPool/MK1Hook/) of it) to function.

## Installation
Place the .ehp file next to MK1Hook.asi in the **Win64 (Mortal Kombat 1\MK12\Binaries\Win64)** folder.

You can find your game's directory in Steam by right-clicking the game->Manage->Browse local files.

## Usage
The palette editor can be accessed from the **Plugins** tab in MK1Hook. From there, you may start customizing your own palette.

> [!TIP]
> The palette editor supports loading palettes at startup automatically.
> To do this, save a palette preset and **keep its original filename**. Place this palette inside the **Palettes (Mortal Kombat 1\MK12\Binaries\Win64\Palettes)** folder, and the game will auto-apply it on startup.


## Credits
- [ermaccer](https://github.com/ermaccer): portions of the code including the CIniReader, PatternSolver and others, used with explicit permission from the author.
- [ModUtils](https://github.com/CookiePLMonster/ModUtils) by [CookiePLMonster](https://github.com/CookiePLMonster).
- [MinHook](https://github.com/TsudaKageyu/minhook).
- [ImGui](https://github.com/ocornut/imgui).

## License
This project is licensed under the PolyForm Noncommercial License 1.0.0.