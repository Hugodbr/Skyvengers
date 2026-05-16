---
name: fix-memory-leaks
description: Iteratively detect, fix and verify memory leaks in the Skyvengers game plugin (Tasy Engine / Ogre3D / PhysX / SDL / FMOD). Each invocation runs ONE iteration of the leak-hunting loop. Run repeatedly until the tracker reports zero open leaks. Use when the user wants to hunt or fix memory leaks.
---

# Fix Memory Leaks — iterative workflow

This skill hunts memory leaks in the **Skyvengers game plugin** (`game_plugin.dll`).
It is designed to be invoked **repeatedly**. Each invocation performs exactly **one
iteration** and then stops with a clear "next action" for the user.

The persistent state lives in **`memory_leak_tracker.md`** in the repository root.
That file is the single source of truth — always read it first, always update it last.

## Tooling decision (read once)

- **Detector: MSVC CRT Debug Heap** (`crtdbg.h`, `_CrtSetDbgFlag`, `_CrtDumpMemoryLeaks`).
  Chosen because it ships with MSVC, needs no extra dependency, reports leak size +
  allocation number, and (with the `DEBUG_NEW` map) the `file:line` of plugin `new`s.
- **Do NOT rely on `/fsanitize=address` for leaks.** MSVC's AddressSanitizer has **no
  LeakSanitizer** — it finds overflows / use-after-free, not leaks. ASAN stays a
  separate, optional tool for the *other* memory bugs the CRT heap cannot see.
- Builds must be **Debug** (`--config Debug`). The CRT debug heap is inert in Release.

## Phase state machine

Read `phase:` from the top of `memory_leak_tracker.md` and run the matching phase.
If `memory_leak_tracker.md` does not exist, treat phase as `SETUP`.

```
SETUP  ->  DETECT  ->  FIX  ->  VERIFY  ->  (FIX | DETECT | DONE)
```

- After `VERIFY`, if open leaks remain in the tracker -> next run is `FIX`.
- After `VERIFY`, if all known leaks are resolved -> next run is `DETECT` (re-scan to
  confirm nothing new). If `DETECT` finds nothing -> `DONE`.

Do exactly one phase per invocation. End every invocation by (1) writing the updated
tracker and (2) printing the concrete command/action the user must perform next.

---

## PHASE: SETUP — instrument the build for leak detection

Goal: make the plugin emit a leak report at process exit. Done once.

1. **Create `src/leak_detection.hpp`** with this exact content:

   ```cpp
   #pragma once
   // ===========================================================================
   // leak_detection.hpp - MSVC CRT Debug Heap instrumentation for the plugin.
   // INCLUDE THIS LAST in every plugin .cpp (after every other #include) so the
   // `new` remap below does not poison engine / STL headers.
   // Compiles to nothing in Release builds.
   // ===========================================================================
   #ifdef _DEBUG
     #define _CRTDBG_MAP_ALLOC
     #include <cstdlib>
     #include <crtdbg.h>
     #define DEBUG_NEW new(_NORMAL_BLOCK, __FILE__, __LINE__)
     #define new DEBUG_NEW
   #endif
   ```

2. **Add `src/leak_detection.hpp`** to the `FILE_SET game_plugin_headers` list in
   `CMakeLists.txt` (next to `game_manager.hpp`).

3. **Include it last** in each plugin `.cpp` under `src/` (game_export, game_manager,
   the systems, the states, ui_manager, move_all_system). It must be the final
   `#include` in the file. Skip any `.cpp` that uses placement `new` (none currently do).

4. **Enable the detector in `src/game_export.cpp`.** In `init_game`, before
   `game_manager::init()`, restore the leak-check flags and redirect the report to
   `stderr` so it can be captured to a file without a debugger:

   ```cpp
   #ifdef _DEBUG
       _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
       _CrtSetReportMode(_CRT_WARN,  _CRTDBG_MODE_FILE);
       _CrtSetReportFile(_CRT_WARN,  _CRTDBG_FILE_STDERR);
       _CrtSetReportMode(_CRT_ERROR, _CRTDBG_MODE_FILE);
       _CrtSetReportFile(_CRT_ERROR, _CRTDBG_FILE_STDERR);
   #endif
   ```

   `_CRTDBG_LEAK_CHECK_DF` makes the plugin's CRT dump all still-allocated blocks
   automatically when the DLL's CRT detaches at process exit. Leave the commented
   `_CrtSetBreakAlloc` line in place — `FIX` phase uses it.

5. Build Debug to confirm it compiles:
   `cmake --build cbuild/msvc-x64 --config Debug`
   If the `#define new` remap breaks a translation unit, remove the include from that
   one `.cpp` and note it in the tracker — that TU loses `file:line` but still works.

6. Create `memory_leak_tracker.md` (see template at the end of this file), set
   `phase: DETECT`, and tell the user setup is done.

---

## PHASE: DETECT — run the game and collect a leak report

Goal: produce a fresh leak report and turn it into tracker entries.

1. Build Debug: `cmake --build cbuild/msvc-x64 --config Debug`.

2. Ask the user to run the game and capture the report. Two runs to expose
   *per-iteration* growth (the worst kind of leak):

   - **Short run** — launch, sit in the main menu, close the window:
     ```
     cd bin\msvc-x64
     .\tasy_engine.exe 2> leaks_short.txt
     ```
   - **Long run** — launch, Menu -> Level Selection -> pick a level -> race a full
     3-lap race (or press Enter to force Results) -> Results -> back to Menu ->
     repeat the race **3 times** -> close the window:
     ```
     cd bin\msvc-x64
     .\tasy_engine.exe 2> leaks_long.txt
     ```
   The window must be closed normally so `end_game` runs and the CRT dumps.

3. Read `bin/msvc-x64/leaks_short.txt` and `bin/msvc-x64/leaks_long.txt`. The dump
   looks like:
   ```
   Detected memory leaks!
   Dumping objects ->
   path\to\file.cpp(123) : {6982} normal block at 0x..., 40 bytes long.
   {6985} normal block at 0x..., 16 bytes long.
   Object dump complete.
   ```

4. For every distinct leak, add a row to the tracker's **Open leaks** table:
   - `id` — L1, L2, ...
   - `size / count` — bytes, and how many blocks.
   - `origin` — `file.cpp(line)` if shown, else the allocation number `{NNNN}`.
   - `class` — `plugin` (origin under `src/`), `engine` (origin in Tasy/Ogre/PhysX/
     SDL/FMOD code or a bare allocation number), or `per-iteration` if the block count
     in `leaks_long.txt` is clearly larger than in `leaks_short.txt`.
   - `priority` — `per-iteration` leaks first (they scale with playtime), then large
     one-time `plugin` leaks, then small `plugin` leaks, then `engine` leaks last.

5. Engine-class leaks: also copy them into the tracker's **Engine backlog** section.
   The engine is a FetchContent dependency on branch `ML_emergency_fix`; edits to the
   local `_deps` copy are overwritten on reconfigure. Fixing those means patching the
   ECStasy repo upstream — out of scope for this plugin loop unless the user asks.

6. If both reports say `No memory leaks detected` (or no `Detected memory leaks!`
   line): set `phase: DONE` and report success. Otherwise set `phase: FIX`.

---

## PHASE: FIX — fix exactly one leak

Goal: fix the single highest-priority open leak. One leak per invocation.

1. Pick the top open leak from the tracker (highest priority, not yet `resolved`).
   Mark it `in-progress`.

2. Locate the root cause:
   - If the tracker row has `file:line`, open it and inspect the owning object.
   - If it only has an allocation number `{NNNN}`: put that number into
     `_CrtSetBreakAlloc(NNNN);` in `init_game`, rebuild Debug, tell the user to run
     the game **under the Visual Studio debugger** (open `cbuild/msvc-x64/skyvengers.sln`,
     set `tasy_engine` as startup, F5). Execution breaks at the leaking allocation;
     read the call stack to find the owner, then continue this phase next invocation.
     (Allocation numbers can shift between runs — re-detect if the break never hits.)

3. Apply the fix. Common patterns in this codebase:
   - **Raw owning pointer, no matching `delete`** -> convert to `std::unique_ptr`, or
     ensure every `new` has exactly one `delete` on every path (including exceptions
     and early returns).
   - **Owning pointer deleted but not nulled / no destructor** -> initialize to
     `nullptr`, null after `delete`, give the class a destructor — or just use
     `std::unique_ptr`. Prevents double-free and delete-of-garbage.
   - **`init()` allocates, `exit()` frees, but `exit()` can run without `init()` or
     twice** -> guard with null checks or RAII.
   - **ECS entity created but never `erase_entity`'d** before the next
     `load_level_n_unload_prior` — usually fine (that call destroys all entities), but
     a leak if the engine does not release the entity's Ogre/PhysX/FMOD backend
     resources on destruction. If so, the fix is engine-side -> Engine backlog.
   - **Engine resource created via an explicit factory** (sound / mesh / actor) with
     no matching release call -> add the release in the owning `exit()`/destructor.

4. Keep the fix surgical — change only what the leak requires. Match surrounding
   code style. Build Debug and confirm it compiles.

5. Update the tracker: move the leak to `pending-verify`, write a one-line note on
   the fix and the file changed. Set `phase: VERIFY`.

---

## PHASE: VERIFY — confirm the leak is gone

Goal: prove the fixed leak no longer appears, and nothing regressed.

1. Build Debug: `cmake --build cbuild/msvc-x64 --config Debug`.

2. Ask the user to repeat the **long run** from DETECT step 2 (3 races), capturing to
   `bin/msvc-x64/leaks_verify.txt`.

3. Read `leaks_verify.txt` and compare against the previous report:
   - The fixed leak's `file:line` / allocation no longer appears, **or** for a
     per-iteration leak its block count no longer grows with race count -> mark the
     leak `resolved` with the verifying report date.
   - If it still appears -> mark it `reopened`, append what was observed, set
     `phase: FIX` to retry with the new information.
   - If a *new* leak appeared that was not there before -> add it as a new open row
     (the fix introduced a regression — prioritize it).

4. Remove the temporary `_CrtSetBreakAlloc(NNNN);` line if one was added in FIX.

5. Decide next phase and write it to the tracker:
   - Open leaks remain -> `phase: FIX`.
   - No open leaks remain -> `phase: DETECT` (one final confirming scan).

6. Suggest the user commit the fix (do not commit automatically). A good message:
   `fix: plug memory leak in <area> (<id>)`.

---

## PHASE: DONE

All tracked leaks resolved and a clean DETECT scan confirmed it. Summarize in the
tracker's **Resolved** section: which leaks, which files, total bytes recovered.
Suggest reverting the SETUP instrumentation only if the team wants a clean tree —
otherwise leaving it in (Debug-only, behind `#ifdef _DEBUG`) is harmless and useful.

---

## Static-analysis suspects (seeded — confirm at runtime before fixing)

These were found by reading the code, not yet by a leak report. Treat as leads for
FIX phase; still confirm each with a real report row.

- **`src/game_state/state_game_loop.hpp` (`chrono`, `ui_mngr`)** — raw owning
  pointers, uninitialized, no destructor, deleted in `exit()` without being nulled.
  If `exit()` ever runs without a prior `init()` or runs twice -> double-free /
  delete-of-garbage. Fix: `std::unique_ptr`, like the sibling `*_sys` members.
- **`src/systems/lap_system.cpp` `update_ranking()`** — `auto gm =
  game_manager::get_game_manager();` copies the singleton **by value** every fixed
  tick (copies two `std::queue`s). Not a heap leak but churns allocations and is a
  latent bug. Fix: `auto& gm = ...`.
- **`src/game_manager.cpp` `init_camera()`** — `camera_ent` is created, then the
  first `load_level_n_unload_prior` (menu load) destroys all entities including it.
  Dangling handle, not a leak. Note only.
- **Engine level transitions** — every `load_level_n_unload_prior` destroys all ECS
  entities. Each entity may own Ogre SceneNodes/meshes, PhysX actors, FMOD channels.
  If entity destruction does not release those, every Menu<->Level<->Results
  transition leaks. Prime suspect for "we detected memory leaks" — confirm with the
  short-vs-long run delta; fix is engine-side (Engine backlog).

---

## Tracker template (`memory_leak_tracker.md`, repo root)

Create this on first SETUP run if it does not exist:

```markdown
# Memory Leak Tracker — Skyvengers

phase: SETUP

_Updated by the `/fix-memory-leaks` skill. `phase:` above drives the next iteration._

## Open leaks
| id | size / count | origin | class | priority | status | notes |
|----|--------------|--------|-------|----------|--------|-------|

## Pending verify
| id | fix summary | file changed | verify report |
|----|-------------|--------------|----------------|

## Resolved
| id | size recovered | fix | verified on |
|----|----------------|-----|-------------|

## Engine backlog (ECStasy / Ogre / PhysX / SDL / FMOD — upstream fix)
| id | origin | notes |
|----|--------|-------|

## Iteration log
- (date) SETUP: instrumentation added.
```
