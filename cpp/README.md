# C++ WebAssembly Pathfinding Module

This directory contains the C++ source code for pathfinding algorithms compiled to WebAssembly using Emscripten.

## File Structure

```
src/
├── common.h              # Shared structures and constants
├── astar.h / astar.cpp   # A* Algorithm (optimal + heuristic)
├── dijkstra.h / dijkstra.cpp  # Dijkstra's Algorithm (optimal + no heuristic)
├── bfs.h / bfs.cpp       # Breadth-First Search (simple level-by-level)
└── bindings.cpp          # Emscripten bindings to expose to JavaScript
```

## Building the WebAssembly Module

### Prerequisites
- Emscripten SDK installed and activated
- CMake 3.10+
- Python 3.6+

### Windows
```bash
.\build.bat
```

### macOS/Linux
```bash
./build.sh
```

### Output
- `wasm/pathfinder.js` - JavaScript wrapper (~5-10KB)
- `wasm/pathfinder.wasm` - WebAssembly binary (~20-50KB)

## Algorithms Overview

### A* Search (`astar.cpp`)
- **Complexity:** O(b^d) where b = branching factor, d = depth
- **Heuristic:** Manhattan distance
- **Best for:** Optimal path finding with good performance
- **Characteristics:**
  - Uses both actual cost (g) and estimated cost (h)
  - Priority queue based on f = g + h
  - Explores fewer nodes than Dijkstra

### Dijkstra's Algorithm (`dijkstra.cpp`)
- **Complexity:** O((V + E) log V) where V = vertices, E = edges
- **Heuristic:** None (uniform cost search)
- **Best for:** Weighted grids, guaranteed shortest path
- **Characteristics:**
  - No heuristic function
  - Explores nodes by distance from start
  - More thorough but slower than A*

### Breadth-First Search (`bfs.cpp`)
- **Complexity:** O(V + E)
- **Heuristic:** None
- **Best for:** Unweighted grids, simplicity
- **Characteristics:**
  - Uses simple queue (FIFO)
  - Level-by-level exploration
  - Simplest and most elegant algorithm

## Memory Management

All algorithms properly clean up allocated memory:
- Node structures are deleted after path reconstruction
- No memory leaks in normal operation
- Handles edge cases (no path exists, start/end unreachable)

## Adding Statistics

Each algorithm returns a `PathResult` structure containing:
- `path` - Vector of coordinates (x, y, x, y, ...)
- `pathFound` - Boolean indicating path existence
- `nodesExplored` - Count of nodes evaluated
- `computeTime` - Time in milliseconds

## Grid Format

- **Input:** 1D array of integers (0 = walkable, 1 = obstacle)
- **Orientation:** Row-major (y first, then x)
- **Conversion:**
  ```cpp
  grid[y * width + x]  // converts (x, y) to 1D index
  ```

## JavaScript Bindings

Functions exposed to JavaScript via Emscripten:

```javascript
// A*
Module.initAStar(width, height)
Module.setGridForAStar(gridArray)
Module.findPathAStar(startX, startY, endX, endY)  // returns {path, found, nodesExplored, computeTime}

// Dijkstra
Module.initDijkstra(width, height)
Module.setGridForDijkstra(gridArray)
Module.findPathDijkstra(startX, startY, endX, endY)

// BFS
Module.initBFS(width, height)
Module.setGridForBFS(gridArray)
Module.findPathBFS(startX, startY, endX, endY)
```

## Performance Tips

1. **Reuse module instances** - Don't reinitialize unless grid dimensions change
2. **Batch multiple queries** - Set grid once, call pathfinding multiple times
3. **Monitor nodesExplored** - Large values indicate dense obstacles or long paths
4. **Choose algorithm wisely:**
   - **A*:** Default choice for most cases
   - **Dijkstra:** When you need guaranteed optimal path with weights
   - **BFS:** When simplicity matters more than performance

## Debugging

### Enable logging
Add `#include <iostream>` and use `std::cout` in C++ code.

### Check compilation
```bash
emcc --version              # Verify Emscripten is installed
cmake --version             # Verify CMake
```

### Memory analysis
Modern browsers have DevTools with memory inspection:
- Open DevTools (F12)
- Memory tab → Take snapshot
- Check WASM memory usage

## Future Improvements

- [ ] Jump Point Search (JPS) optimization
- [ ] Bidirectional pathfinding
- [ ] Theta* for any-angle paths
- [ ] Parallel search with Web Workers
- [ ] Custom cost functions per algorithm
- [ ] A* variants (IDA*, RRA*, etc.)

---

For more information, see [README.md](../README.md) in the parent directory.
