![Professional Lock — five profile emblems with a gold lock](assets/banner.jpg)

# Professional Lock for GTA VI

Keep Jason and Lucia at **Professional** in GTA VI story mode. Professional Lock keeps their profile score and condition at the target values and suppresses the associated HUD portrait and notification cue.

**[Latest release](https://github.com/Ghosty224/Professional-Lock/releases)** · [Install](#installation) · [Configuration](#configuration) · [Changelog](CHANGELOG.md)

## v1.0.1 — Continuous HUD & event filtering

The continuous HUD guard stays active through character switches and loading transitions. It arms before profile correction and no longer disarms because a later status probe is temporarily unavailable.

The shipped INI now enables the profile-event filter automatically. In an initial free-roam test, turning this filter on stopped the intermittent bottom-right Criminal Profile portrait from appearing. It filters profile actions, not the entire HUD.

> Event filtering is enabled by default in this release at the request of the project owner. Full mission compatibility is not yet verified. If a mission or scripted sequence acts unexpectedly, set `FilterProfileEvents=0` and restart; the score lock and HUD guard remain enabled. The filter requires both characters to be enabled.

## Requirements

| Component | Tested setup |
| --- | --- |
| Game | GTA VI Recompiled (VODKA), story mode |
| Game build | Xbox Series 1.0.2.1 on Windows x64 |
| Loader | [ViceHook 0.13.0](https://github.com/0x000NULL/vicehook/releases) |

ViceHook loads the ASI directly. No VISE script or additional trainer is required. Unsupported game builds leave the mod inactive.

## Installation

> Back up your story saves before installing. Profile changes can persist in saves.

1. Close the game. Download the Windows x64 release ZIP from [Releases](https://github.com/Ghosty224/Professional-Lock/releases).
2. Copy the two files in its `mods` folder into your game’s mods directory alongside `ViceHook.dll`.
3. Replace any previous Professional Lock ASI. Keep only one copy in the mods directory.
4. Use the new INI to enable all defaults, or merge your existing settings and explicitly set `FilterProfileEvents=1`.
5. Start story mode.

If you downloaded the source archive instead, extract it and run `Build-Update.cmd` with Visual Studio x64 C++ build tools installed. Use the resulting ASI and INI in the `mods` folder.

## Configuration

Edit [ProfessionalLock.ini](mods/ProfessionalLock.ini) with the game closed.

| Option | Shipped default | Effect |
| --- | :---: | --- |
| `Enabled` | 1 | Enable Professional Lock. |
| `Jason` | 1 | Lock Jason at Professional. |
| `Lucia` | 1 | Lock Lucia at Professional. |
| `SuppressEvents` | 1 | Ask the game to suppress profile changes where supported. |
| `AutoHideCriminalProfile` | 1 | Override the recognised profile HUD setting during play; requires both leads. |
| `FilterProfileEvents` | 1 | Filter profile actions to prevent the intermittent portrait; requires both leads. Mission compatibility is not fully tested. |

The distributed INI enables the filter; a missing filter key retains the plugin's conservative fallback (off). Use `0` to opt out explicitly. No key press is needed when `FilterProfileEvents=1`.

## HUD notifications

![Criminal Profile toggle under HUD Notifications](assets/criminal-profile.webp)

Auto HUD makes the observed Criminal Profile notification query read Off while the mod runs. It does not edit the saved UI preference. The profile event filter complements this override when a profile action would otherwise trigger the portrait directly. Other HUD elements are not intentionally modified.

## Hotkeys and troubleshooting

- **Alt + F7:** log HUD state, query/override counters and event-filter counters to `ViceHook.log`.
- **Alt + F8:** toggle the profile-event filter for the current session. The INI controls the default on the next launch.
- If the popup still appears, verify both character options and the filter are enabled, try setting **Settings → UI → HUD Notifications → Criminal Profile** to Off, and send the `[ProLock]` log lines after pressing Alt + F7.
- If scripted gameplay behaves unexpectedly, disable the filter and restart. The rank lock remains independent.
- If the mod is inactive, check the game build and ViceHook version in your log.

## Removal

Close the game. Remove `ProfessionalLock.asi` and `ProfessionalLock.ini` from the mods folder. Use a backed-up save if you want to restore prior profile values.

## Development

[Build instructions, offline tests and credits](Source/BUILD.md) · [Release history](CHANGELOG.md)

This is an unofficial single-player mod and is not affiliated with Rockstar Games or Take-Two Interactive.
