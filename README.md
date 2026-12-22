![Five Criminal Profile icons over Vice City with a gold lock on the yellow Professional face](assets/banner.jpg)

# Professional Lock for GTA VI

Keep Jason and Lucia at **Professional** in story mode. Auto HUD hides the Criminal Profile icon and silences its sound cue while you play. Your other HUD notifications and saved display settings stay as you left them.

**[Download v1.3.0 for Windows x64](https://github.com/Ghosty224/Professional-Lock/releases/download/v1.3.0/ProfessionalLock-v1.3.0-Windows-x64.zip)** · [Install](#installation) · [Configure](#configuration) · [Changelog](CHANGELOG.md)

## Requirements

| Component | Tested setup |
| --- | --- |
| Game | GTA VI Recompiled (VODKA), story mode |
| Game build | Xbox Series 1.0.2.1 on Windows x64 |
| Loader | [ViceHook 0.13.0](https://github.com/0x000NULL/vicehook/releases) |

ViceHook loads the ASI directly. No VISE scripts, trainer or extra launcher required. The plugin stays inactive on a different game build.

## Installation

> **Back up your story save first.** Saves and autosaves can keep changes to your Criminal Profile, including removal of Irredeemable status.

1. Close the game and download **ProfessionalLock-v1.3.0-Windows-x64.zip** from [Releases](https://github.com/Ghosty224/Professional-Lock/releases). The source archives are for building the mod.
2. Open the ZIP's `mods` folder. Copy **ProfessionalLock.asi** and **ProfessionalLock.ini** into the folder that contains `ViceHook.dll`, usually `vodka\mods`.
3. Start story mode. Both characters are enabled by default. No key press or calibration is needed.

Upgrading from an earlier version? Replace both files and reapply any custom INI options. Keep just one copy of the plugin.

## How Auto HUD works

The game can still show **On** under **Settings → UI → HUD Notifications → Criminal Profile**. Auto HUD makes the game scripts read **Off** while the plugin runs. If you already turned the setting off, the plugin leaves it alone.

![The Criminal Profile toggle under HUD Notifications in the game's UI settings](assets/criminal-profile.webp)

*The highlighted setting controls the profile icon and its sound. The screenshot shows the saved preference.*

## Configuration

Edit [ProfessionalLock.ini](mods/ProfessionalLock.ini) with the game closed. Use `1` to enable an option and `0` to disable it.

| Option | Default | Effect |
| --- | :---: | --- |
| `Enabled` | 1 | Runs the plugin. |
| `Jason` | 1 | Keeps Jason at Professional. |
| `Lucia` | 1 | Keeps Lucia at Professional. |
| `AutoHideCriminalProfile` | 1 | Hides the icon and silences the cue. Requires both characters enabled. |
| `SuppressEvents` | 1 | Asks the game to suppress profile changes where supported. |
| `FilterProfileEvents` | 0 | Experimental. Skips profile events and can interfere with missions. Leave off for normal play. |

To keep the Professional lock and control notifications yourself, set `AutoHideCriminalProfile=0`. The game will follow your saved UI setting.

## Troubleshooting

- **No change in game?** Check `ViceHook.log` for `[ProLock]` and the two lines confirming Jason and Lucia are Professional. If neither appears, check your build and make sure the ASI is beside `ViceHook.dll`.
- **Still seeing the icon or hearing the cue?** Press **Alt + F7** in free roam for status. If the override is unavailable, set Criminal Profile to **Off** in the menu shown above. When reporting a problem, include your versions and the relevant `[ProLock]` lines.
- **Mission behaving strangely?** **Alt + F8** toggles the experimental event filter for the current session. Close the game and restart with `FilterProfileEvents=0` to return to the default.

## Removal

Close the game and delete `ProfessionalLock.asi` and `ProfessionalLock.ini`. The game resumes using its saved HUD preference. Load your backup if you want your previous profile values back.

## Development

[Build instructions, offline tests and credits](Source/BUILD.md) · [Release history](CHANGELOG.md)

Unofficial single-player mod. This project is independent of Rockstar Games and Take-Two Interactive.
