# Network Packet Routing Simulator (Dijkstra-only)

A C++17/SFML simulator of link-state (OSPF-style) routing: build a router
topology, run Dijkstra between any two routers, watch a packet animate along
the computed path, and fail/restore links to see routing tables recalculate
live.

## Build
```
cmake -S . -B build
cmake --build build
```
Requires SFML 3.x. The project uses SFML 3 CMake targets (`SFML::Graphics`, `SFML::Window`, `SFML::System`).

## Run
```
./build/NPRS
```
The bundled font is copied beside the executable during the build, so the app
can be run directly from the build directory.

## Test
```
ctest --test-dir build --output-on-failure
```

The GUI keeps topology controls on the left, the live weighted graph in the center, and Dijkstra route analysis on the right. Add Router provides a weight field for every selected adjacent router, while Add Link lets you set a link weight before choosing its two endpoints.

See `docs/UserManual.md` for the demonstration workflow and controls, and `docs/Architecture.md` for the layer breakdown.
