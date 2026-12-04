# OpenGL Brake Assembly

## Dependencies and build

- CMake 3.20+
- C++17 compiler
- OpenGL 4.1
- GLEW
- GLFW 3
- GLM
- Assimp
- spdlog (bundled in `thirdparty`, header-only)

```sh
cmake -S . -B build
cmake --build build
```

## Demo

![Bolt animation, disk rotation, braking and camera orbit](docs/screenshots/demo.gif)

## Modes

| Engineering (`1`, default) | Realistic (`2`) |
| --- | --- |
| Gooch shading, orthographic camera | Blinn–Phong shading, perspective camera |
| ![Engineering mode](docs/screenshots/engineering.png) | ![Realistic mode](docs/screenshots/realistic.png) |

## Controls

- **Right-button drag:** orbit the camera.
- **Scroll over the disk:** apply angular impulse. Opposite scroll slows or reverses rotation.
- **Scroll elsewhere:** zoom.
- **Click a bolt:** toggle screwing in or out, with rotation and travel linked by thread pitch.
- **Hold the left button on the caliper:** apply braking pressure. Release anywhere to stop braking.
- **Esc:** close.

![Close-up of circular disk grooves reflecting the light](docs/screenshots/disk-shader-closeup.png)

Developed in the context of the Computer Graphics for Games 2026/27 course at Instituto Superior Técnico.
