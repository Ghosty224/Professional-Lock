# Professional Lock

Use the x64 Native Tools Command Prompt for Visual Studio from this folder and run `Build.cmd`. The import library is a link-time input. Players supply ViceHook.dll at runtime. The original 1.3.0 distributed build used Zig 0.13.0 via `build.sh`. For 1.3.1, run the root `Build-Update.cmd` (it discovers the Visual Studio x64 tools) or use the x64 Native Tools Command Prompt and run `Build.cmd`. The corrected launcher prints output directly.

To run the offline mock tests from this directory, use `g++ -std=c++17 -Wall -Wextra -Werror -Itests tests/test.cpp -o test && ./test`. The tests use a mock host and skip the game. Do not add the tests folder to the plug-in's include path.

## Credits

- [ViceHook](https://github.com/0x000NULL/vicehook) by Ethan Aldrich. SDK subset and import library from the supplied ViceHook template. See SDK/LICENSE and SDK/NOTICE.md.
- [Kerosene research](https://kerosene.gg/research/player/criminal-profile/) by ACDevkit and contributors including lixiangwuxian and Gamen0ut for the character keys, conditions, score bands and native behaviour.
- [VISE](https://github.com/letilav0/VISE) by letilav0 and contributors. The 0.6.0 trainer and native table in the supplied archive were used to check the target score, hashes and argument types. Its name for the suppression call is a research identification. That call is optional and has no success result.
- Numeric identifiers and signatures were cross-checked against the [GTA VI NativeDB](https://github.com/modpapi/scripthook-vi) included in ViceHook. The subset is labelled in profile.hpp. See SDK/LICENSE-nativedb for CC BY 4.0.

## Continuous Auto HUD in 1.3.1

On build 1794606036 the first of 11 candidate getters followed the Criminal
Profile notification toggle in the Off, On, Off experiment. No other query
changed. The NativeDB in ViceHook 253970c lists this as a zero-argument
boolean at 0x044BE950. The VISE profile calls it _GET_IS_GAME_SETTING_ENABLED.
That name alone does not identify which setting it represents.

On the first valid gameplay frame, Auto HUD installs the verified getter
hook whether the saved preference is On or Off. It arms the override before
profile corrections, and keeps the override armed across character switches
and loading. The 30-frame poll is diagnostic only. The lock itself still
waits for stable gameplay. The action filter implementation is unchanged;
the shipped 1.3.1 INI enables it by default. A missing key still falls back
to Off. Explicitly set FilterProfileEvents=0 if scripted gameplay is affected.
An invalid diagnostic reading after a verified Off readback does not disarm
the hook. Explicit opt-out and supported unload disable the override.
The hook runs the original first and zeroes only the expected boolean
result; metadata and unexpected return values pass through. It never
edits the stored UI option. A notification path that bypasses this getter
may still be visible. Offline mock tests passed. A Windows build was subsequently tested in
free roam by the project owner, who confirmed the intermittent portrait
stopped appearing with the event filter enabled. Full mission compatibility
has not been verified.

The handler layout and identity check follow ViceHook 253970c core.h and
core.cpp (MIT, SDK/LICENSE), https://github.com/0x000NULL/vicehook/tree/253970c.
The optional hookInstall, memRead and getGameImage exports are resolved from
ViceHook.dll. The separately configurable story event filter uses the same API on
the previous version's single void handler. The supplied ViceHook database
and VISE profile agree on both handler locations. ViceHook owns both hooks
and their cleanup on supported unload. No external hooking library is bundled.
