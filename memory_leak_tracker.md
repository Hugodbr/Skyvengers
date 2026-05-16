# Memory Leak Tracker — Skyvengers

phase: FIX

_Updated by the `/fix-memory-leaks` skill. `phase:` above drives the next iteration._

## Open leaks
| id | size / count | origin | class | priority | status | notes |
|----|--------------|--------|-------|----------|--------|-------|
| L4 | 16 bytes × 2-3 per race | bare alloc# ~852k-1142k | engine | **high (per-iteration)** | open | Extra blocks only in runs with gameplay. Suspect: FMOD Studio bank/event not released per level cycle (`unloadAll()` commented out in fmod_studio_system_deleter in `tasy_audio.hpp`). BreakAlloc unreliable (numbers shift ~800 between runs). Use VS Memory snapshots. |

## Pending verify
| id | fix summary | file changed | verify report |
|----|-------------|--------------|----------------|

## Resolved
| id | size recovered | fix | verified on |
|----|----------------|-----|-------------|

## Engine backlog (ECStasy / Ogre / PhysX / SDL / FMOD — upstream fix)
| id | origin | notes |
|----|--------|-------|
| E1 | alloc ~{3560}, {3574} — startup (pre-`init_game`) | 2 × 16 bytes. Allocated during engine startup before plugin `init_game` runs. Cannot catch via plugin `_CrtSetBreakAlloc`. Fix: set break in `_deps/ecstasy-src/src/tasy_engine/main.cpp`. Report to ECStasy team. |
| E2 | alloc ~{699xxx} cluster — 3 blocks | 3 × 16 bytes. Same window as E1. Engine startup. |
| E3 | alloc ~{701xxx} cluster — 2 blocks | 2 × 16 bytes. Same window as E1. Engine startup. |
| E4 | `tasy_audio.hpp` `fmod_studio_system_deleter` | `ptr->unloadAll()` commented out (marked `XXX: investigate`). FMOD Studio banks/events may never be explicitly unloaded. |
| E5 | `tasy_engine.cpp` `erase_entity` | No audio cleanup — relies on caller to `stop_sound` first. Game code does this correctly, but any entity with audio erased without prior `stop_sound` (e.g. crash path) leaks FMOD channel entry in `m_channels` map. |

## Static-analysis suspects (confirm with a runtime report before fixing)
- `state_game_loop.hpp` — `chrono` / `ui_mngr` raw owning pointers, uninit, no dtor, deleted-not-nulled. Convert to `std::unique_ptr`.
- `lap_system.cpp update_ranking()` — `auto gm = get_game_manager();` copies singleton by value each tick. Use `auto&`.
- `game_manager.cpp init_camera()` — `camera_ent` destroyed by first level load. Dangling handle, not a leak. Note only.
- Engine level transitions — `load_level_n_unload_prior` may not release per-entity Ogre/PhysX/FMOD resources. Prime suspect. Engine-side.

## Iteration log
- 2026-05-16 SETUP complete: `src/leak_detection.hpp` created; `#include "leak_detection.hpp"` added last to all 14 plugin `.cpp` files; CRT flags enabled in `init_game` (`_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF`, report redirected to stderr).
- 2026-05-16 DETECT complete: short=9 blocks (16B each), long=11 blocks (16B each). No file:line on any block — all engine-side. 2 per-iteration blocks (L4). All leaks classified into L1-L4. Phase→FIX.
- 2026-05-16 FIX investigation: _CrtSetBreakAlloc(3510) did not fire — startup leaks (L1-L3/E1-E3) allocated before init_game runs. Engine source confirms: erase_entity cleans physics+rendering but not audio. FMOD Studio deleter has unloadAll() commented out. Per-iteration L4 numbers shift ~800 between runs — BreakAlloc unreliable. L1-L3 moved to engine backlog. L4 remains open. Next: VS Diagnostic Tools memory snapshot to isolate L4 caller.
