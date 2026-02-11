# Minimal OpenGL Rainbow

A minimal implementation of a rainbow effect.

Physically, a rainbow appears in a cone centered on the anti-solar axis with a half-angle between 40° and 42°. In this scene, a cuboid is used to define a localized area of mist; the rainbow becomes visible where this cone intersects the mist volume.

This effect can be efficiently implemented with a simple shader (see [shaders/rainbow.frag](shaders/rainbow.frag)):
- **Angular Mapping**: Calculate the angle between the viewing vector and the solar vector.
- **Spectrum**: The [40°, 42°] range is mapped to HSL colors (Red at 42° to Purple at 40°).
- **Masking**: Transparency drops rapidly for any angle outside this specific interval.

<img src="docs/assets/screenshot.jpg" width="80%">


## Controls
- **W/A/S/D**: Movement
- **Space/Shift**: Up/Down
- **Mouse**: Look / Zoom (Scroll)
- **ESC**: Exit

## Build
```sh
git submodule update --init --recursive --depth 1
cmake -S . -B build
cmake --build build
```

## References
- [What They (Probably) Don't Teach You About Rainbows At School - Veritasium](https://www.youtube.com/watch?v=24GfgNtnjXc)