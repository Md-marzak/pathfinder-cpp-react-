# WASM Pathfinder - Technical Architecture

## System Overview

```
┌─────────────────────────────────────────────────────┐
│                   React Application                  │
│                   (Browser / Vite)                   │
└─────────────────┬───────────────────────────────────┘
                  │
         ┌────────▼────────┐
         │  WASM Module    │
         │  (Emscripten)   │
         └────────┬────────┘
                  │
         ┌────────▼────────┐
         │   C++ Code      │
         │  (A* Algorithm) │
         └─────────────────┘
```

## C++ Architecture

### Class Hierarchy

```
Pathfinder
├── Grid Storage (2D vector)
├── Pathfinding Algorithm (A*)
├── Heuristic Functions
└── Memory Management
```

### Data Flow

1. **React sends grid to C++:**
   - 2D array → 1D array (flat)
   - JavaScript Array object → C++ vector
   - Emscripten handles conversion

2. **C++ processes pathfinding:**
   - Creates Node objects with g/h/f costs
   - Uses priority queue for open set (min-heap)
   - Tracks closed set with boolean array
   - Returns path as coordinate sequence

3. **C++ returns path to React:**
   - Vector<int> → JavaScript Array
   - Format: [x0, y0, x1, y1, x2, y2, ...]
   - React visualizes on canvas

## Memory Management

### C++ Side
```cpp
Node* startNode = new Node(startX, startY);
// ... pathfinding ...
delete startNode;  // Cleanup after use
```

### Emscripten Binding
```cpp
// Automatic memory marshalling for:
// - int* arrays
// - emscripten::val (JS values)
// - Function parameters
```

## Performance Characteristics

### Algorithm Constants
- **Heuristic:** Manhattan distance (admissible for 4-directional movement)
- **Neighbors:** 4-directional (up, down, left, right)
- **Time Complexity:** O(b^d) where b ≈ branching factor
- **Space Complexity:** O(w × h) for open/closed sets

### Typical Performance
- 40×30 grid: ~5-50ms (depending on obstacle density)
- 100×100 grid: ~50-500ms
- Direct WASM call overhead: <1ms

## Emscripten Compilation

### Build Flags Explained

```bash
emcc \
  -O2                    # Level 2 optimization
  -std=c++11             # C++11 standard
  -o output.js           # Output file
  --bind                 # Emscripten bindings
  -s WASM=1              # Target WebAssembly
  -s ALLOW_MEMORY_GROWTH # Dynamic memory growth
  -s EXPORT_NAME=Module  # Export variable name
```

### Generated Files

- `pathfinder.js` (3-10KB): JavaScript loader + wrapper
- `pathfinder.wasm` (10-50KB): Binary WebAssembly module

## React Integration Points

### Loading
```javascript
import('./cpp/wasm/pathfinder.js')
  .then(m => m.default)
  .then(Module => { /* Ready to use */ })
```

### Calling
```javascript
Module.initPathfinder(width, height)
Module.setGridData(flatArray)
const path = Module.getPath(startX, startY, endX, endY)
```

### Error Handling
- WASM not available? → Fallback to JavaScript A*
- Grid invalid? → Return empty array
- Out of bounds? → Return empty array

## Extension Points

### Adding New C++ Functions

1. **Add to `pathfinder.h`:**
```cpp
std::vector<int> findPathWithCost(int sx, int sy, int ex, int ey, int* costs);
```

2. **Implement in `pathfinder.cpp`:**
```cpp
std::vector<int> Pathfinder::findPathWithCost(...) {
  // Implementation
}
```

3. **Bind in `bindings.cpp`:**
```cpp
EMSCRIPTEN_BINDINGS(my_module) {
  function("findPathWithCost", &findPathWithCost);
}
```

4. **Rebuild WASM:**
```bash
cd cpp && ./build.bat
```

5. **Use in React:**
```javascript
const result = Module.findPathWithCost(sx, sy, ex, ey, costs)
```

### Adding Different Heuristics

```cpp
// Euclidean distance
float heuristic_euclidean(int x1, int y1, int x2, int y2) {
  int dx = x1 - x2;
  int dy = y1 - y2;
  return sqrt(dx * dx + dy * dy);
}

// Chebyshev distance
float heuristic_chebyshev(int x1, int y1, int x2, int y2) {
  return max(abs(x1 - x2), abs(y1 - y2));
}
```

## Debugging

### Browser DevTools
1. Open F12 → Sources tab
2. JavaScript breakpoints work normally
3. WASM debugging limited (raw bytecode view)

### Console Logging
```cpp
// In C++
#include <iostream>
std::cout << "Debug message" << std::endl;
```

### Performance Profiling
```javascript
console.time('pathfinding')
const path = Module.getPath(sx, sy, ex, ey)
console.timeEnd('pathfinding')
```

## Security Considerations

- WASM runs in browser sandbox
- No file system access
- No network access
- Memory isolated from DOM
- Safe from XSS if not improperly integrated

## Future Optimizations

1. **Parallel pathfinding** (Web Workers)
2. **Cached empty grid** checks
3. **Bidirectional search** for longer paths
4. **Jump Point Search** (JPS) optimization
5. **SIMD** vectorization for grid processing

---

For more details, see the main [README.md](./README.md).
