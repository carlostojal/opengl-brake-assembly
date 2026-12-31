# Build guide — OpenGL Brake Assembly

Requires CMake 3.20+, a C++17 compiler, a driver supporting OpenGL 4.1 core, GLEW, GLFW 3, GLM and Assimp. PNG decoding is provided by `StbImageTextureLoader`, an implementation of `ITextureLoader`, using the stb submodule at `thirdparty/stb`. From a Git checkout, run `git submodule update --init --recursive` at the repository root before configuring. Source archives bundle `stb_image.h` and its `LICENSE` under `code/source/thirdparty/stb`, so they also build without Git. The default submission build uses the standard logger and does not require spdlog. spdlog is optional: from the repository root run `git submodule update --init thirdparty/spdlog`, then configure with `-DBRAKE_ASSEMBLY_USE_SPDLOG=ON`.

## Windows (64-bit)

Install Visual Studio 2022 Build Tools with Desktop development with C++, CMake, and vcpkg. From this source directory, in PowerShell (set VCPKG_ROOT to your vcpkg installation):

```powershell
& "$env:VCPKG_ROOT/vcpkg.exe" install glew glfw3 glm assimp --triplet x64-windows-static
cmake -S . -B ../../build -A x64 -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake" -DVCPKG_TARGET_TRIPLET=x64-windows-static -DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded -DBRAKE_ASSEMBLY_USE_SPDLOG=OFF
cmake --build ../../build --config Release
```

CMake writes `brake_assembly.exe` and synchronizes `assets/` directly into `code/release`, alongside `install.md`. Run or package that directory. The standard static Windows build needs no extra application DLLs.

## macOS (optional developer build)

Install the Xcode command line tools and Homebrew, then:

```sh
brew install cmake glew glfw glm assimp
cmake -S . -B ../../build -DCMAKE_BUILD_TYPE=Release -DBRAKE_ASSEMBLY_USE_SPDLOG=OFF
cmake --build ../../build
cd ../release
./brake_assembly
```

CMake writes the native macOS executable and assets directly into `code/release`. Homebrew libraries must remain installed unless separately bundled. The Windows build is the intended distributable. Run the application from its executable directory: asset paths are relative to the terminal working directory.

All meshes, shaders and textures are included. No extra asset download is needed. The operating system's OpenGL graphics driver is required.

The repository-root `build/` directory contains only CMake cache, object files and
other temporary build data. It is not part of the deliverable. All configurations
write their executable to `code/release` without a Debug/Release subdirectory.
The generated `code/release/assets` directory is replaced from `code/source/assets`
on every build, including builds with no C++ changes; edit assets in the source directory.
