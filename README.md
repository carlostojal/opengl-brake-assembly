# OpenGL Brake Assembly

A5 submission branch. The project is arranged in the required submission layout.

- `code/source/`: C++ sources, assets, CMake and build.md.
- `code/release/`: executable, synchronized assets and install.md; populated directly by CMake and delivered in the A5B ZIP.
- `media/`: user manual, references and AI declaration.

Build from repository root with `cmake -S code/source -B build -DCMAKE_BUILD_TYPE=Release -DBRAKE_ASSEMBLY_USE_SPDLOG=OFF` and `cmake --build build --config Release`. See [build guide](code/source/build.md) for dependencies.

The A5 GitHub Actions workflow generates the A5A and A5B ZIPs. To regenerate the PDFs, run `tectonic user.tex`, `tectonic ai_declaration.tex` and `tectonic references.tex` from `media/`.

![Demo](docs/screenshots/demo.gif)
