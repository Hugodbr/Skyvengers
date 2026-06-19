# Skyvengers

A flight racing game built on the ECStasy engine.

**Engine** · ECStasy &nbsp;|&nbsp; **Rendering** · Ogre3D &nbsp;|&nbsp; **Physics** · PhysX &nbsp;|&nbsp; **Input** · SDL3 &nbsp;|&nbsp; **Scripting** · Lua (sol3)

---

## Prerequisites

- [Visual Studio 2022](https://visualstudio.microsoft.com/) with the **Desktop development with C++** workload
- [CMake 4.x](https://cmake.org/download/) stable (not a release candidate)
- [Git](https://git-scm.com/)
- [Python 3](https://www.python.org/) (required by PhysX)

---

## How to compile

Clone the repository:

```bat
git clone https://github.com/Proyecto3-FDI-UCM/2526-Grupo04-Skyvengers.git
```

Then build:

### Option A — Visual Studio (recommended)

```bat
skyvengers.bat
```

Pulls the engine submodule, builds it in both Debug and Release, configures the game, and opens the Visual Studio solution.

### Option B — Command line

**Debug:**
```bat
build_debug_x64.bat
```

**Release:**
```bat
build_release_x64.bat
```

### Option C — CMake directly

```bat
cmake --preset msvc-x64
cmake --build --preset msvc-x64
```

Requires the engine to already be built inside `deps/ecstasy/`. See the bat files for the engine build commands.

All options pull the engine submodule and build it on first run automatically. Subsequent runs skip the engine step.

---

## Where are the binary files generated

| Configuration | Path |
|---|---|
| Debug | `bin/x64/Debug/` |
| Release | `bin/x64/Release/` |

After building, the engine runtime (exe, DLLs, assets) is copied into the configuration folder alongside `game_plugin.dll` (`game_plugin_d.dll` for Debug).

To run the game:
- Debug: `bin/x64/Debug/tasy_engine_d.exe`
- Release: `bin/x64/Release/tasy_engine.exe`

---

## Engine submodule

The ECStasy engine lives at `deps/ecstasy/` and tracks the [`main`](https://github.com/Proyecto3-FDI-UCM/2526-Grupo04-ECStasy) branch.

### Initialize after cloning

If you cloned without `--recurse-submodules`, initialize the submodule manually:

```bat
git submodule update --init --recursive
```

### Update the engine to the latest commit on its branch

```bat
git submodule update --remote deps/ecstasy
```

Then commit the updated pointer so everyone gets the same version:

```bat
git add deps/ecstasy
git commit -m "chore: bump ecstasy submodule"
```

### Pull engine changes someone else already bumped

A regular `git pull` updates the pointer in the parent repo but leaves the submodule checkout behind. Run this after pulling:

```bat
git submodule update --recursive
```

Or pull and sync in one command:

```bat
git pull --recurse-submodules
```

---

## Project structure

```
deps/
  ecstasy/          # ECStasy engine (git submodule)

src/
  game_export.cpp   # DLL entry point
  game_manager.cpp  # Top-level game manager
  components/       # Game-specific ECS components
  game_state/       # State machine (main menu, game loop, results, level selection)
  systems/          # ECS systems (movement, collision, camera, lap tracking)
  visual/           # UI manager
assets/             # Game assets (3D meshes, textures, audio, Lua prefabs)
```
