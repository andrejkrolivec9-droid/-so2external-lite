# So2External Lite — LDPlayer

External ESP + Aimbot for Standoff 2 in LDPlayer. RPM/WPM, no injection.

## Build
Push to `main` → Actions → Artifacts → `so2external-windows`.

## Run
1. Start LDPlayer, launch So2, enter a match.
2. Run `so2external.exe` as Administrator.
3. Toggle ESP / Aimbot in the menu.

## Patterns
`patterns.txt` holds signatures for your So2 build. If you see
`pattern not found`, extract new signatures with x64dbg (attach to
`dnplayer.exe`, `mod libil2cpp.so`, find the tables).

## Risk
Bans are possible. Use a throwaway account.
