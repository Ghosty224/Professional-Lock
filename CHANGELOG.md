# Changelog

## v1.0.1 · Continuous HUD & Profile Event Filter

- Arm the recognised HUD setting hook before score/condition correction, including if the saved setting is Off.
- Keep a validated HUD override active through character switches and loading transitions.
- Keep suppression active if a later diagnostic sample is unavailable; the polling cadence only controls diagnostics.
- Enable `FilterProfileEvents=1` in the shipped INI. A free-roam test with the filter enabled stopped the intermittent portrait; mission compatibility remains unverified.
- Keep Alt + F7 diagnostics, Alt + F8 session toggling and the independent Professional lock.
- Fix the Windows builder's log-file locking issue by showing compiler output directly.
- All existing native identities and build guards remain unchanged.

## v1.0.0 · Professional lock

- Keep the Criminal Profile popup and its sound cue quiet even when the saved UI toggle is On.
- Preserve the player's HUD preference and skip the override when the option is already Off.
- Check the current HUD status with Alt + F7. The three-step calibration is no longer required.
  
- Added a three-step comparison to identify the Criminal Profile setting.
- Replaced the script pause experiment with an optional profile event filter.

- Tested pausing the temperament script and added diagnostic logging. The script was unavailable on the tested setup.

- Added automatic profile correction for Jason and Lucia, individual character options and ViceHook logging.

