# C++ exercise guide

Each exercise is a separate CMake project. Run the commands below **inside the exercise folder**.

## Setup (Windows)

Install [CMake](https://cmake.org/download/) and [MSYS2](https://www.msys2.org/). In the **MSYS2 UCRT64** terminal, install the compiler and build tool:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-make
```

Add CMake to PATH during installation. For permanent compiler access in Git Bash, PowerShell, and VS Code: open **Edit environment variables for your account → Path → Edit → New**, add `C:\msys64\ucrt64\bin`, and save. Fully restart your terminals and VS Code; no per-session `export` is needed. Adjust the MSYS2 path if installed elsewhere.

Verify in Bash: `command -v g++` and `command -v mingw32-make` should both print paths.

## Build and test

Configure once in PowerShell:

```powershell
cmake -S . -B build -G "MinGW Makefiles" `
  -DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe `
  -DCMAKE_MAKE_PROGRAM=C:/msys64/ucrt64/bin/mingw32-make.exe `
  -DEXERCISM_RUN_ALL_TESTS=OFF
```

After saving changes, build and run the enabled tests:

```powershell
cmake --build build --parallel 2
```

The exercise's default build target runs the tests and prints their results.

### Incremental testing

With `OFF`, tests above `#if defined(EXERCISM_RUN_ALL_TESTS)` are enabled; tests between that directive and its matching `#endif` are excluded. Move the directive below the next test, save, and rebuild.

To enable all guarded tests:

```powershell
cmake -S . -B build -DEXERCISM_RUN_ALL_TESTS=ON
cmake --build build --parallel 2
```

Use the same configure command with `OFF` to return to incremental testing. Reconfiguration is only needed when changing the option.

## VS Code

1. Open the exercise folder and install Microsoft's **C/C++** and **CMake Tools** extensions.
2. Run **CMake: Select a Kit** and select the UCRT64 GCC compiler.
3. Set `"EXERCISM_RUN_ALL_TESTS": "OFF"` inside `cmake.configureSettings` in your workspace settings for incremental testing.
4. Run **CMake: Configure**, then **CMake: Build** with the `all` target.

If your test extension shows **Run** links in the test file, you can use them to run compiled tests. Tests excluded by `#if` cannot run. Keep VS Code and terminal builds pointed at the same exercise and build folder.

## Submit

From the exercise folder, submit your implementation files (replace the example filenames):

```powershell
exercism submit exercise.cpp exercise.h
```

The folder name must match the Exercism slug, such as `gigasecond`, without a numeric prefix. After renaming a folder, update any VS Code paths and run **CMake: Delete Cache and Reconfigure**.

## Common issues

- **CMake not found:** check `cmake --version` and PATH. In VS Code, set `cmake.cmakePath` to your installed executable if needed.
- **Missing runtime DLL / error `-1073741515`:** ensure `C:\msys64\ucrt64\bin` is on PATH. For the current PowerShell session: `$env:PATH = "C:\msys64\ucrt64\bin;$env:PATH"`.
- **Missing `test/catch.hpp` or `test/tests-main.cpp`:** restore the bundled test support files from the exercise download.
- **Boost not found:** if required by the exercise, run `pacman -S --needed mingw-w64-ucrt-x86_64-boost` in MSYS2 UCRT64. Reconfigure with `-DCMAKE_PREFIX_PATH=C:/msys64/ucrt64` if needed.
- **Old paths, compiler, or generator cached:** run **CMake: Delete Cache and Reconfigure**, then build again.
- **`ctest` finds no tests:** these projects normally run tests through the build target. `ctest` requires `enable_testing()` and `add_test()` in `CMakeLists.txt`.

See the exercise's `HELP.md` and [Exercism's C++ testing documentation](https://exercism.org/docs/tracks/cpp/tests) for more detail.
