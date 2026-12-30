# Frame Gap Projections (scaffold)

Android Geode mod project scaffold targeting Geometry Dash **2.2091**.

## What is included

- `mod.json`: Geode v4.2.0 metadata and Android GD target.
- `src/FrameGapOverlay.*`: Cocos2d draw-node overlay skeleton:
  - blue/green corridor edges for Frame Gaps;
  - red boundary segments for collision projections;
  - orange inner-lane segments for passable-gap visualization.
- `CMakeLists.txt`: standard Geode SDK project setup.
- `.github/workflows/build.yml`: builds Android32 and Android64 on every push and uploads each `.geode` as a separate Actions artifact.

## Build locally

Install the Geode CLI, CMake, a C++ toolchain, and Android NDK. Install the Android SDK binaries:

```sh
geode sdk install
geode sdk install-binaries -p android32
geode sdk install-binaries -p android64
```

Set `ANDROID_NDK_ROOT` to your NDK directory, then build either target:

```sh
geode build -p android32
geode build -p android64
```

The output is normally placed in `build-android32/` or `build-android64/`. Copy the matching `.geode` into the Geode mods directory on the device.

## GitHub Actions

1. Create an empty GitHub repository.
2. Upload/push the contents of this folder to its root.
3. Open **Actions** after the workflow completes.
4. Open the workflow run and download `FrameGapProjections-Android32` or `FrameGapProjections-Android64`.

## Important implementation status

This is a **buildable rendering scaffold**, not a finished hitbox detector. It intentionally does not guess undocumented GD 2.2091 addresses, offsets, or hook signatures. The overlay starts hidden and is not attached to gameplay yet.

To make the visualizations accurate, a follow-up implementation must:
1. verify a supported PlayLayer lifecycle hook against the exact Geode SDK/bindings for GD 2.2091;
2. obtain actual collision shapes and frame-sampled player positions from safe, documented runtime objects;
3. transform world coordinates into the overlay's screen coordinate space;
4. calculate the player's reachable interval for each frame and project obstacle boundaries;
5. attach and toggle the overlay from an in-game setting.

## Assumptions

- `gd.android: 2.2091` is the platform version field; Geode's manifest schema does not split Android into `android32` and `android64`. Those are separate build targets in CMake/Geode CLI and CI.
- `geode: v4.2.0` is the requested Geode v4 SDK baseline. The GitHub action is pinned to the `given` SDK mode so it follows this manifest requirement.
- `TurnaGD` is a placeholder developer label; change it in `mod.json`.
- The blue/green and red/orange colors are inspired by the supplied screenshots; exact opacity and thickness are starting values.
- The current source draws supplied coordinates only. It does not claim to calculate accurate collision gaps until a verified 2.2091 data source is connected.

## References

- Geode create/build docs: https://docs.geode-sdk.org/
- Geode build action: https://github.com/geode-sdk/build-geode-mod
