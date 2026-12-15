# OpenGL Brake Assembly

A5 submission branch. The project is arranged in the required submission layout.

- `code/source/`: C++ sources, assets, CMake and build.md.
- `code/release/`: executable, synchronized assets and install.md; populated directly by CMake and delivered in the A5B ZIP.
- `media/`: user manual and AI declaration; references draft and final demo still need completion.
- `submission/package.py`: generates individual Fénix archives without development-only material.

Build from repository root with `cmake -S code/source -B build -DCMAKE_BUILD_TYPE=Release -DBRAKE_ASSEMBLY_USE_SPDLOG=OFF` and `cmake --build build --config Release`. See [build guide](code/source/build.md) for dependencies.

Run `python submission/package.py --output dist --release-dir code/release` for Windows archives. Use `--final-media` only after all A5D files are ready. LaTeX sources and compiled PDFs are in `media/`. See the [submission notes](submission/README.md).

![Demo](docs/screenshots/demo.gif)
