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
