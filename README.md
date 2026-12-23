# AeroTrack

A C++17 civilian radar visualization and synthetic aircraft tracking simulator using SFML 2.x and Eigen 3. Includes noisy observations, constant-velocity Kalman filtering, track history, projected positions and adjustable playback and range. Aircraft identities are assumed known; the sweep is visual rather than a sensor model. Not intended for operational aviation.

## Build
Install CMake, SFML 2.x and Eigen 3. On macOS: `brew install cmake sfml@2 eigen`. Configure with `cmake -S . -B build -DCMAKE_PREFIX_PATH=$(brew --prefix sfml@2)` on macOS, or `cmake -S . -B build` on Linux. Then `cmake --build build`, `ctest --test-dir build --output-on-failure`, and `./build/aerotrack`.

Controls: Space pauses; Up/Down changes playback speed; +/- adjusts range; Escape exits. CI builds and tests on Linux.

## Browser demo
The web frontend uses the same C++ tracker compiled to WebAssembly with Emscripten. Enable GitHub Pages with GitHub Actions as the source, then run the WebAssembly demo workflow.
