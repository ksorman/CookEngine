# CookEngine

## About CookEngine
CookEngine is just me lab or joy for learning Vulkan

## Build

Install CMake 3.22 or newer, Clang, Ninja, and the Vulkan SDK with the Slang compiler. Run the build commands in an x64 Visual Studio developer shell.

```powershell
cmake -S . -B build -G Ninja -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_BUILD_TYPE=Debug
cmake --build build --target Demo
```

On the first configuration, CMake downloads the third-party source archives from GitHub, checks their SHA-256 hashes, and extracts them under `build/_deps`. Later configurations reuse the populated dependencies in that build directory.

To update a library, change its commit and the SHA-256 of the corresponding archive in [Dependencies.cmake](engine/cmake/Dependencies.cmake).

Run `Demo.exe` from `build/demo` so it can resolve `../engine/shaders` and `../engine/assets`. Slang compiles the shaders to SPIR-V at startup. Rerun CMake configuration after editing the shaders or assets to refresh the copies in the build directory.

## Docs
-[RenderDoc issue](./engine/docs/RenderDoc_Issue.md)
