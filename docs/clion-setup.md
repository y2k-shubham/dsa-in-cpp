# CLion setup and troubleshooting

Audience: humans and GenAI agents setting up this repo in CLion (macOS, Apple Silicon assumed) or fixing Run/Debug errors.

## How the build is organised

- Every `.c` / `.cpp` file is a standalone program with its own `main()`.
- `CMakeLists.txt` globs all sources (`file(GLOB_RECURSE ... CONFIGURE_DEPENDS)`) and creates **one executable target per file**. Targets are `EXCLUDE_FROM_ALL`.
- Target name = file basename as a C identifier (e.g. `leetcode-1438-foo.cpp` -> `leetcode_1438_foo`). If two files share a basename, the later one gets a 6-char path-hash suffix.
- Binaries go to `<build-dir>/bin/`.
- `.cmake-shims/bits/stdc++.h` provides `<bits/stdc++.h>`, which AppleClang does not ship.
- Language standards: C++20, C11.

**Never** add files to `CMakeLists.txt` by hand and never recreate a single target that lists all files. Duplicate `main()` symbols make that target unlinkable. This was the original cause of "gutter Run/Debug fails" (fixed in PR #1099).

## First-time setup

1. Install Xcode Command Line Tools: `xcode-select --install`. Verify with `clang++ --version`.
2. Open the repo root as a project in CLion (File -> Open -> select the folder containing `CMakeLists.txt`).
3. Settings -> Build, Execution, Deployment -> Toolchains: use **Bundled CMake**, **Bundled LLDB** and the system `clang`/`clang++` (`/usr/bin`). Generator: Ninja (bundled).
4. Settings -> Build, Execution, Deployment -> CMake: one profile, build type **Debug** (needed for `-g`, so breakpoints work).
5. Reload CMake (File -> Reload CMake Project). Expect about 1500 targets and roughly 2 s of configure time.
6. Open any solution file, click the green gutter icon next to `main`, then Run or Debug.

Do not use **Build All**. It tries to build every file.

## Verify from the shell (no GUI needed)

Use CLion's bundled tools so results match the IDE. Adjust the app path if CLion lives elsewhere.

```bash
CL=~/Applications/CLion.app/Contents/bin
CM=$CL/cmake/mac/aarch64/bin/cmake
NJ=$CL/ninja/mac/aarch64/ninja
B=/tmp/dsa-build    # any scratch dir; keep it out of the repo

$CM -S . -B $B -G Ninja -DCMAKE_MAKE_PROGRAM=$NJ -DCMAKE_BUILD_TYPE=Debug
$NJ -C $B -t targets all | grep <part-of-file-name>   # find a target name
$NJ -C $B <target>                                    # build one file
$B/bin/<target>                                       # run it
lldb -b -o 'breakpoint set -n main' -o run -o 'bt 1' -o kill $B/bin/<target>
```

If `lldb` stops at `main` and prints a file:line, debugging works.

## Troubleshooting

| Symptom | Cause | Fix |
|---|---|---|
| `duplicate symbol '_main'` on Run | An old single-target `CMakeLists.txt` is in use | Restore the glob-based `CMakeLists.txt` from `main`, then Reload CMake Project |
| Gutter run icon builds the wrong thing or an old `dsa_in_cpp` config appears | Stale run configuration or `cmake-build-debug` cache | Delete the old run configuration, then Tools -> CMake -> Reset Cache and Reload Project |
| `'bits/stdc++.h' file not found` | Shim missing from the include path | Ensure `.cmake-shims/bits/stdc++.h` exists and `include_directories(${CMAKE_SOURCE_DIR}/.cmake-shims)` is in `CMakeLists.txt` |
| Every target fails with `duplicate symbol '_main'` right after creating a file in CLion, and `git diff CMakeLists.txt` shows the new file appended inside `add_executable(...)` | CLion's New File dialog had **Add to targets** checked, so it edited `CMakeLists.txt` and added the file to every per-file target | `git checkout -- CMakeLists.txt`, then Reload CMake Project. Uncheck **Add to targets** when creating files (CLion remembers it), or use New -> File in Project view |
| New file has no run icon | CMake not reloaded (glob runs at configure) | Reload CMake Project, or build once so `CONFIGURE_DEPENDS` re-globs |
| Only one file fails to compile | Old or incomplete solution (a few predate C++20 or use non-portable code) | Fix that file. Other targets are independent |
| Breakpoints never hit | Build type is not Debug, or the stale binary is running | Set the profile to Debug, then rebuild the single target |
| `cmake`/`clang` not found in shell | Not on PATH | Use the CLion-bundled CMake and Ninja shown above and `/usr/bin/clang++` |
| CMake configure fails with compiler errors | Command Line Tools missing or broken | `xcode-select --install`, or `sudo xcode-select -r` |

## Notes for agents

- Do not edit `.idea/` or `cmake-build-*/` (both git-ignored).
- Do not add `add_executable(...)` entries per file. The glob does it.
- When adding a new problem, create only the `.cpp` file. No CMake change is needed.
- If `CMakeLists.txt` shows up modified after a file was created in CLion, revert it (`git checkout -- CMakeLists.txt`). CLion's "Add to targets" option edits it and breaks every target.
- To check a change to `CMakeLists.txt`, configure into a scratch dir outside the repo (see "Verify from the shell"). Confirm the configure succeeds and one real target builds and hits a breakpoint in lldb.
- On macOS `timeout` does not exist. Use `perl -e 'alarm 30; exec @ARGV' <cmd>` to bound a command.
