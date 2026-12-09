# Changelog

## 0.2.1 — 2026-12-09

- **The app no longer closes when a level ends or is left.** Rooms with doors, cages and other objects that save
  their state crashed the game on the way out (issue 22; fixed since 0.2.0).
- **Radley's Hideout can be finished.** After the first boss falls the player walks to his spot and the escape scene
  goes on (it waited forever), also when a door is in the way. Radley Madish no longer freezes when his rocket
  hits him while he takes off, or when a ceiling stops him.
- **Android's back button or gesture (Esc on Windows) no longer closes the app in the middle of a level**: it opens
  and closes the pause menu, goes back in the menus, and only closes the app from the game picker.
- Very large sprites (Sarge, the flying Radley) load at half size on devices with 6 GB of memory or less, or whose
  graphics chip cannot hold them.
- The developer keys (Tab, `[`, `]`, dragging the camera) only work in test runs.
- Closing the app while a game is being imported no longer leaves broken data behind: the import is written to a
  work folder and replaces the old data only when it is complete. A cut first import just asks to import again;
  a cut re-import keeps the previous data.
- Ground pound falls at its full speed, the time bonus counts down, and the circle that closes at the end of a level
  closes gradually (import the game again to get the circle; everything else works without it).
- The app has its icon on Windows and Android.

## 0.2.0 — 2026-11-27

First release with downloads. **Only Papa Louie 2 is playable**; Papa Louie 3 and Papa Louie show as
"Coming soon" in the game picker. The downloads hold no game data: import your own `PapaLouie2.swf` in the app.

### Papa Louie 2

- All of the game code is translated (100 % of the functions `tools/progress.py` counts).
- Every world, from Leaf Landing to Radley's Hideout: Lettuce Lane, Fort Onion, Mount Monterey, Cheddar Hills, The
  Saucelands, X Zone and the rest, with their enemies, objects, moving platforms, switches, doors and blimps.
- Bosses: Sarge, the 9-B boss and Radley Madish with their intro screens.
- Every customer's weapon and bullet, rescues and the new-customer screen, checkpoints, the parade and the ending.
- Level-complete and score screens, game over, the pause menu with the BADDIES, BADGES, CONTROLS and HELP tabs.
- Challenges and badges: tallies, rewards, hidden badges and the drop-down announcements.
- The Flipline logo animation before the title screen.

### The port

- Game picker as the first screen, with a cover for each imported game.
- Options menu: frame-rate limit, smooth movement (interpolation), widescreen, language, touch-button size and
  transparency, FPS info.
- Widescreen: shows more of the level at the sides instead of black bars (optional).
- Menus in English and Spanish, with accented letters the original fonts lack.
- The importer draws morph shapes, aligns sprite sheets to whole pixels, repairs see-through tile edges and no
  longer leaves thin grey lines where white shapes meet (import the game again to get it).
- The map's help bubbles show below the top menu bar instead of hiding behind it.
- One `VERSION` file for Windows, Android and the picker; test runs save to their own slots.
- Project renamed to **Louie Attack Decomp**. Saves and settings from the earlier names move over by themselves.

### Downloads

- Windows: `LouieAttackDecomp-0.2.0-windows-x64.zip` (`louieattack.exe`, `SDL3.dll`, `pl_import.exe`). Windows 10
  or 11, 64-bit; no Visual C++ Redistributable needed.
- Android: `LouieAttackDecomp-0.2.0-android-arm64.apk`. Android 8.0 or newer on a 64-bit ARM phone. It is signed
  with a development key, so Android asks to allow installs from this source. It installs as a separate app from
  builds made before the rename (new app id `io.github.skibidiboiler.louieattack`).
