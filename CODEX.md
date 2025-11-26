# Codex Guide — fltk-fedwiki-client

This repository implements a desktop "fat client" for Federated Wiki using C++ and FLTK.
See `IMPLEMENTATION_PLAN.md` for the high-level architecture and work packages.

You (Codex) are expected to:
- Keep the code building with CMake (see `CMakeLists.txt`).
- Target C++17.
- Prefer small, composable classes.
- Add tests when it makes sense (we'll introduce a test framework later).

## Project layout

- `flake.nix` / `.envrc` — Nix + direnv dev environment (provides `cmake`, `clang`, `fltk`, etc.).
- `CMakeLists.txt` — build configuration, uses `fltk-config` for flags.
- `src/main.cpp` — current minimal FLTK stub (just opens a window).
- `IMPLEMENTATION_PLAN.md` — detailed functional/architectural plan.
- `CODEX.md` — this file.

## Coding style

- C++17.
- RAII, no raw new/delete unless absolutely necessary.
- Prefer `std::string`, `std::vector`, `std::unique_ptr`, `std::optional`.
- Avoid global mutable state where possible.
- Keep headers light and implementation in `.cpp` files.

---

## Initial tasks (small, self-contained)

### Task 1 — Introduce basic app structure

Goal: Move logic out of `main.cpp` into an application class.

1. Create:
   - `src/WikiClientApp.hpp`
   - `src/WikiClientApp.cpp`
2. Implement a minimal `WikiClientApp` that:
   - Owns the main `Fl_Window`.
   - Offers a `int run(int argc, char** argv)` method that:
     - Creates the window (800x600, title "fltk-fedwiki-client").
     - Shows the window.
     - Calls `Fl::run()` and returns its result.
3. Update `src/main.cpp` so that it:
   - Only constructs a `WikiClientApp` instance and calls `run(argc, argv)`.

Keep behaviour identical to current `main.cpp` (just one empty window).

### Task 2 — Split UI and model namespaces

Goal: Establish namespaces so future code stays organized.

1. Use the top-level namespace `ffw` (for "fltk-fedwiki"), e.g.:

   ```cpp
   namespace ffw {
   class WikiClientApp { ... };
   }
````

2. Keep all new project classes inside `namespace ffw`.

No new functionality yet — just structure.

### Task 3 — Prepare for data model (no HTTP yet)

Goal: Add simple value types to represent wiki pages, without networking.

1. Create:

   * `src/WikiTypes.hpp`
2. Define inside `namespace ffw`:

   * `struct StoryItem` with fields:

     * `std::string type;`
     * `std::string text;`
   * `struct WikiPage` with fields:

     * `std::string site;`   // base URL or hostname, for now just a string
     * `std::string slug;`
     * `std::string title;`
     * `std::vector<StoryItem> story;`
3. Do **not** add JSON parsing or HTTP yet; this will come later.

No other files should depend on these types yet — they’re just a placeholder for future work.

---

## How to validate changes

From the repo root:

```bash
cmake -S . -B build
cmake --build build
./build/fltk-fedwiki-client
```

Expected behaviour (for Tasks 1–3):

* The program builds successfully.
* Running it opens the same empty FLTK window as before.
