# Takedown UE3

The `td` branch builds the native Win32 engine SDK for Takedown. The
game's source and content are separate. The engine uses package version
536, licensee version 43, and cooked version 60.

## Build

Install Visual Studio 2022 Build Tools with the x86 Windows SDK and
LLVM's `clang-cl`. Run `Setup.cmd` to initialize the pinned sources and
general dependencies. Supply the licensed PhysX 2.8.0 FC7 Win32
redistributable directory with `UE3_TD_PHYSX_REDISTRIBUTABLE`.

From a Windows command prompt at the repository root:

```bat
call Toolchains\Win32Env.cmd
cmake -S . -B out\td-sdk -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=clang-cl -DCMAKE_C_COMPILER_TARGET=i686-pc-windows-msvc -DCMAKE_CXX_COMPILER=clang-cl -DCMAKE_CXX_COMPILER_TARGET=i686-pc-windows-msvc "-DUE3_TD_PHYSX_REDISTRIBUTABLE=C:\path\to\PhysX\bin"
cmake --build out\td-sdk --target UE3Win32RuntimeSDK
```

The game links through UnrealBuildTool's `TdGame Win32 Release` target
using the SDK's `UE3Runtime.json`. Keep the game paths and generated
packages outside this engine checkout.
