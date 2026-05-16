# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project overview

Skyvengers is an airplane racing game (1 player + 4 AI opponents, 3-lap races) built as a **plugin** on top of the **Tasy Engine** (ECStasy), a custom C++ ECS framework developed alongside this game. The game compiles to `game_plugin.dll`, which the Tasy engine loads at runtime.

## Build

Configure (first time or after CMake changes):
```
cmake -S . -B cbuild/msvc-x64
```

Build:
```
cmake --build cbuild/msvc-x64 --config Debug
```

Or for Release:
```
cmake --build cbuild/msvc-x64 --config Release
```

The build automatically installs `game_plugin.dll` and the `assets/` folder to wherever the Tasy engine runtime expects them (via `POST_BUILD` install steps). There are no automated tests or linters.

ASAN is disabled by default (`ENABLE_ASAN OFF`). To enable it: edit `CMakeLists.txt` and change the `FORCE` value to `ON`, or pass `-DENABLE_ASAN=ON` at configure time (MSVC only).

The engine dependency (`ecstasy`) is fetched via FetchContent from the `ML_emergency_fix` branch of `github.com/Proyecto3-FDI-UCM/2526-Grupo04-ECStasy.git`. CMake also runs `git pull` on it at configure time.

## Architecture

### Plugin entry points (`src/game_export.cpp`)

The DLL exports four C functions that the engine calls:
- `init_game` → calls `game_manager::init()`
- `update_game` → calls `game_manager::update(delta_time)` each frame
- `fixed_update_game` → calls `game_manager::fixed_update(fixed_delta_time)` each physics tick
- `end_game` → calls `game_manager::exit()`

### State machine (`src/game_manager.*`)

`game_manager` is a singleton that owns all game states and drives the active one each frame. State transitions are **deferred**: `queue_state()` schedules a transition that takes effect at the end of the current update (via `exit_states()` → `init_states()` → `update_state()`). States:

| Enum | Class | Scene loaded |
|---|---|---|
| `MENU` | `state_main_menu` | `assets/ui/main_menu.lua` |
| `LEVEL_SELECTION` | `state_level_selection` | `assets/ui/selection_level.lua` |
| `GAME` | `state_game_loop` | `assets/ellipsoid.lua` or `assets/complex.lua` |
| `PAUSE` | `state_pause` | *(stub)* |
| `RESULTS` | `state_results` | `assets/ui/results_ui_menu.lua` |

Each state implements `game_state` (init / update / fixed_update / exit / set_enabled).

### Systems (live only during `state_game_loop`)

`state_game_loop` owns and drives these systems:
- **`camera_system`** — third-person follow camera (runs in `fixed_update`)
- **`plane_movement_system`** — player input (WASD) and enemy AI waypoint following (kinematic); `fixed_update` only
- **`collision_system`** — bounce response on wall contact; finish-line lap counting; triggers RESULTS when laps complete
- **`lap_system`** — reads `waypoint_tag` entities to build an ordered waypoint list, tracks each racer's progress, updates ranking in `ui_manager`

### ECS conventions (Tasy Engine API)

Components are plain structs in `src/components/game_components.hpp`. Engine access pattern:

```cpp
auto& engine = tasy::engine::get_engine();

// Iterate entities with multiple components
for (auto [ent, pos, ori] : engine.iter<tasy::position&, tasy::orientation&>()) { ... }

// Leading component (first one) selects entities; rest are additional
for (auto [ent, ptag, pos] : engine.iter_leading<sky::player_tag, tasy::position&>()) { ... }

// Single-entity component access
auto& comp = engine.find_component<sky::race_progress>(entity);
bool has = engine.has_component<sky::player_tag>(entity);
```

New components must be registered in `game_manager::register_components()` via `engine.register_component_with_scripting<T>(...)` to be usable in Lua scenes.

### Lua scene format

Scenes return a Lua table of entity definitions. Each entry can have:
- `prefab = "path/to/prefab.lua"` — merges base component table from the prefab
- `components = { ... }` — map of component names to constructor calls

Example:
```lua
local level = {}
table.insert(level, {
    prefab = "assets/prefabs/plane_base.lua",
    components = {
        position = Position.new(Vec3.MakeVec3(0, 10, 0)),
        tag_player = TagPlayer.new(),
        movement_descriptor = MovementDescriptor.new(40, 1, 10, 1, 15)
    }
})
return level
```

Level files use `engine.load_level_n_unload_prior(path)` (destroys all existing entities, then loads). UI overlays use `engine.instantiate(path)` (additive, no unload).

### Assets layout

```
assets/
  ellipsoid.lua        ← Race level 1
  complex.lua          ← Race level 2
  prefabs/
    plane_base.lua     ← Shared airplane prefab (kinematic rigidbody, mesh, audio, particles)
  ui/
    main_menu.lua      ← Main menu scene
    selection_level.lua
    results_ui_menu.lua
    laps.lua           ← In-game HUD: lap counter entity
    ranking.lua        ← In-game HUD: position entity
    time.lua           ← In-game HUD: timer entity
  3D/
  img/
  font/
```

### In-game HUD (`src/visual/ui_manager.*`)

`ui_manager` instantiates `laps.lua`, `ranking.lua`, and `time.lua` additively, then finds the entities tagged with `ui_laps_tag`, `ui_ranking_tag`, and `ui_time_tag`. It exposes `set_lap()`, `set_ranking()`, and `set_time()` which write directly to the `tasy::uitext` component on those entities.

### Constants

`sky::PLAYER_COUNT = 5` (1 player + 4 enemies). All racers carry `race_progress` (waypoint index, lap, rank, progress float). Waypoints in Lua are 1-indexed; `lap_system` sorts them by `waypoint_tag.index` at init.

### Figma designs

Board: `https://www.figma.com/board/hmxv3ZvOsZbhJvwzhoC2N0/Tasy_Engine?node-id=30-2292`

### HUD Lua scenes (single-entity format)

Each of `laps.lua`, `ranking.lua`, `time.lua` defines **exactly one entity** — a `UITextDescriptorRectPanelBundle` plus one `tag_ui_*` tag. No extra entities. `ui_manager`'s destructor erases those 3 entities via `engine.erase_entity()`.

## Runtime & output layout

### How to run the game

The plugin is a DLL — it does not run standalone. The engine host loads it.

Hosts in `bin/msvc-x64/` (populated by CMake `POST_BUILD` install):
- `tasy_engine.exe` — main host (use this)
- `sdl_main_loop.exe`, `ogre_main_loop.exe` — alternate hosts

```
cd bin\msvc-x64
.\tasy_engine.exe
```

Debug build output is `game_plugin_d.dll`; Release is `game_plugin.dll`. Both land in `bin/msvc-x64/` via the post-build install step.

### `bin/msvc-x64/` contents

Third-party runtime DLLs: Ogre (`OgreMain_d.dll`, `OgreBites_d.dll`, `OgreOverlay_d.dll`, `OgreRTShaderSystem_d.dll`, `OgreVolume_d.dll`, `Plugin_ParticleFX_d.dll`, renderers), PhysX (`PhysX_64.dll`, `PhysXCommon_64.dll`, `PhysXFoundation_64.dll`), SDL (`SDL3_d.dll`), FMOD (`fmod.dll`, `fmodstudio.dll`). Config files: `plugins.cfg`, `resources.cfg`. Base assets: `tasy_engine_base_assets/`, `assets/`.

### Build scripts

| Script | What it does |
|--------|-------------|
| `skyvengers.bat` | Configure then open `cbuild/msvc-x64/skyvengers.sln` in Visual Studio |
| `build_x64.bat` | Configure + build (Debug) via `script/configure.bat` + `script/build.bat` |
| `script/configure.bat` | Runs `cmake -S . -B cbuild/msvc-x64` |
| `script/build.bat` | Runs `cmake --build --preset msvc-x64` |

CMake presets are in `CMakePresets.json`. Build dir is always `cbuild/msvc-x64`.

`.gitignore` excludes `cbuild/`, `bin/`, `lib/`, `*.dll`, `*.exe`, `*.lib`, `*.obj`.

## Engine dependency details

`ecstasy` is fetched into `cbuild/msvc-x64/_deps/ecstasy-src` on every configure. CMake then runs `git switch ML_emergency_fix && git pull` — so **any edits to `_deps/ecstasy-src` are overwritten on next configure**. Engine bug fixes must go upstream into the ECStasy repo (`ML_emergency_fix` branch = memory-leak emergency fix branch).

Engine sub-libraries under `_deps/ecstasy-src/src/`:

| Dir | Wraps |
|-----|-------|
| `tasy_audio` | FMOD |
| `tasy_physics` | PhysX |
| `tasy_rendering` | Ogre3D |
| `tasy_scripting` | Lua + sol3 |
| `tasy_ecs` | custom ECS |
| `tasy_engine` | host / glue |
| `tasy_input` | SDL input |
| `tasy_utility` | misc helpers |
| `tasy_component` | component base |

Other FetchContent deps: `ogre`, `sdl`, `physx`, `fmod`, `lua-vanilla`, `sol3`.

## Memory leak tooling

### Detection: MSVC CRT Debug Heap

`game_export.cpp` and `game_manager.cpp` contain **commented-out** CRT leak-detection scaffolding:
- `_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF)` in `init_game`
- `DEBUG_NEW` macro (`new(_NORMAL_BLOCK, __FILE__, __LINE__)`) in `game_manager.cpp`
- `_CrtSetBreakAlloc(N)` stub for breaking on allocation N

To activate: uncomment those blocks, add `_CrtSetReportMode`/`_CrtSetReportFile` to redirect the report to stderr (so it can be captured without a debugger), and include `crtdbg.h` last in each plugin `.cpp`. See `memory_leak_tracker.md` for the iterative fix plan.

### Why not ASAN for leaks

MSVC `/fsanitize=address` (**ASAN**) does **not** include LeakSanitizer. It catches heap-buffer-overflow and use-after-free, not leaks. Use the CRT Debug Heap (`_CrtDumpMemoryLeaks`) for leak detection. ASAN remains useful as a complementary tool for the other classes of memory bugs.

The plugin DLL and the engine EXE may use **separate CRT heaps**. Leak reports from the plugin's CRT only cover allocations made by plugin code.

### Known static-analysis suspects (confirm with a runtime report before fixing)

- `state_game_loop.hpp` — `chrono` and `ui_mngr` are raw owning pointers, uninitialized (no `= nullptr`), no destructor, deleted in `exit()` without being nulled. Risk: double-free or delete-of-garbage if `exit()` runs without a prior `init()`. Fix: `std::unique_ptr`, same as sibling `*_sys` members.
- `lap_system.cpp:96` — `auto gm = game_manager::get_game_manager()` copies the singleton by value (including its two `std::queue`s) on every fixed tick. Should be `auto& gm = ...`.
- Engine level transitions — `load_level_n_unload_prior` destroys all ECS entities on every state switch (Menu↔Level↔Results). If entity destruction does not release the corresponding Ogre scene nodes / PhysX actors / FMOD channels, those resources leak on every transition. Engine-side; fix goes in ECStasy repo.

### Iterative fix skill

`/fix-memory-leaks` (`.claude/skills/fix-memory-leaks/SKILL.md`) — runs one iteration of the SETUP→DETECT→FIX→VERIFY loop. Persistent state in `memory_leak_tracker.md` (repo root).
