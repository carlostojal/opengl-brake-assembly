# Build guide — OpenGL Brake Assembly

Requires CMake 3.20+, a C++17 compiler, a driver supporting OpenGL 4.1 core, GLEW, GLFW 3, GLM and Assimp. PNG decoding uses the stb submodule at `thirdparty/stb`, alongside `thirdparty/spdlog`. From a Git checkout, run `git submodule update --init --recursive` at the repository root before configuring. Source archives bundle `stb_image.h` and its `LICENSE` under `code/source/thirdparty/stb`, so they also build without Git. The default submission build uses the standard logger (no spdlog installation required). To use spdlog optionally, install its CMake package and enable BRAKE_ASSEMBLY_USE_SPDLOG.

## Windows (64-bit)

Install Visual Studio 2022 Build Tools with Desktop development with C++, CMake, and vcpkg. From this source directory, in PowerShell (set VCPKG_ROOT to your vcpkg installation):

```powershell
& "$env:VCPKG_ROOT/vcpkg.exe" install glew glfw3 glm assimp --triplet x64-windows-static
cmake -S . -B build -A x64 -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" -DVCPKG_TARGET_TRIPLET=x64-windows-static -DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded -DBRAKE_ASSEMBLY_USE_SPDLOG=OFF
cmake --build build --config Release
```

Copy build/Release/brake_assembly.exe and build/Release/assets to an empty code/release directory. Include code/release/install.md from the repository.

## macOS (optional developer build)

Install the Xcode command line tools and Homebrew, then:

```sh
brew install cmake glew glfw glm assimp
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBRAKE_ASSEMBLY_USE_SPDLOG=OFF
cmake --build build
cd build
./brake_assembly
```

For a local macOS release, copy the executable and assets directory together; Homebrew libraries must remain installed unless separately bundled. The Windows build is the intended distributable. Run the application from its executable directory: asset paths are relative.

All meshes, shaders and textures are included. No extra asset download is needed. The operating system's OpenGL graphics driver is required.
