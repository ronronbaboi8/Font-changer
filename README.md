
# Font Changer (Geode)

> **⚠️ WARNING: This is a test mod! If something doesn't look right or work properly, I'm working hard to fix it. Please be patient and look forward to future updates and fixes!**

A starter Geode project for the Font Changer mod.

## Current implementation

- Adds a small `Aa` shortcut to the Geometry Dash main lobby.
- Leaves the game's existing lobby buttons in place.
- Opens a Font Changer information/settings entry point.
- Reads saved font, color mode, and animation preferences with defaults.

## Build for Android 64-bit

Install the Geode SDK and Android NDK, set `GEODE_SDK` and `ANDROID_NDK_ROOT`, then run:

```sh
geode sdk install-binaries -p android64
geode build -p android64
```

The output `.geode` package should be in `build-android64`.

## Important status

This is the initial source scaffold, not a finished font replacement implementation. The lobby shortcut is coded; the interactive selectors, font asset loading, and text-rendering hooks still need to be implemented and tested against the exact Geometry Dash / Geode SDK version before release.
