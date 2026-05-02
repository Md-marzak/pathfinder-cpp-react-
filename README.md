# 🗺️ WASM Pathfinder

A complete example of combining **React** frontend with **C++** backend compiled to **WebAssembly** using Emscripten. This project implements **three classic pathfinding algorithms** (A*, Dijkstra, BFS) that run entirely in the browser with C++ performance.

## 🎯 Features

- **Three Algorithms**: A* | Dijkstra | BFS implemented in C++
- **Interactive Grid**: Click to set start point, end point, and place obstacles
- **WebAssembly**: C++ code compiled to WASM for near-native performance
- **React + Vite**: Modern frontend with hot module replacement
- **Responsive UI**: Beautiful, gradient-based interface with algorithm selection
- **Real-time Visualization**: Canvas-based grid with path rendering
- **Performance Metrics**: Displays nodes explored and computation time

## 📋 Project Structure

```
wasm-pathfinder/
├── cpp/                          # C++ source code
│   ├── src/
│   │   ├── common.h              # Shared structures & constants
│   │   ├── astar.h/cpp           # A* Algorithm (optimal + heuristic)
│   │   ├── dijkstra.h/cpp        # Dijkstra's Algorithm (optimal, weighted)
│   │   ├── bfs.h/cpp             # Breadth-First Search (simple, unweighted)
│   │   └── bindings.cpp          # Emscripten bindings
│   ├── wasm/                     # Compiled WASM output (generated)
│   │   ├── pathfinder.js
│   │   └── pathfinder.wasm
│   ├── CMakeLists.txt            # CMake build configuration
│   ├── build.sh                  # Unix/Linux build script
│   ├── build.bat                 # Windows build script
│   └── README.md                 # C++ module documentation
├── src/
│   ├── components/
│   │   ├── Canvas.jsx            # Grid visualization
│   │   ├── Canvas.css
│   │   ├── Controls.jsx          # Control panel with algorithm selector
│   │   └── Controls.css
│   ├── App.jsx                   # Main component with pathfinding logic
│   ├── App.css
│   ├── main.jsx                  # Entry point
│   └── index.css
├── public/                       # Static assets
├── index.html
├── package.json
├── vite.config.js
├── ARCHITECTURE.md               # Technical architecture details
├── QUICKSTART.md                 # Quick setup guide
└── README.md                     # This file
```

## 🚀 Getting Started

### Prerequisites

1. **Node.js** (v14+) and **npm**
2. **Emscripten SDK** (for building WASM)
3. **Git**

### Installing Emscripten

#### On Windows (using PowerShell):

```powershell
# Clone the Emscripten repository
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk

# Download and install the latest SDK tools
.\emsdk install latest

# Activate the latest SDK tools
.\emsdk activate latest

# Set up environment variables
.\emsdk_env.bat
```

#### On macOS/Linux:

```bash
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
./emsdk install latest
./emsdk activate latest
source ./emsdk_env.sh
```

### Installation

1. **Clone or navigate to the project**:

```bash
cd wasm-pathfinder
```

2. **Install npm dependencies**:

```bash
npm install
```

3. **Build the WebAssembly module** (requires Emscripten):

```bash
cd cpp

# On Windows:
.\build.bat

# On macOS/Linux:
chmod +x build.sh
./build.sh
```

This will generate:
- `cpp/wasm/pathfinder.js` - JavaScript loader for WASM
- `cpp/wasm/pathfinder.wasm` - WebAssembly binary

4. **Copy WASM files to public directory**:

```bash
# From cpp/ directory
cp wasm/pathfinder.* ../public/

# Or on Windows PowerShell:
Copy-Item wasm/pathfinder.* -Destination ../public/
```

### Running the Application

Development mode with hot reload:

```bash
npm run dev
```

The application will open at `http://localhost:3000`

### Building for Production

```bash
npm run build
```

Output will be in the `dist/` directory.

## 💻 How It Works

### React ↔ WebAssembly Communication

#### 1. **Loading the WASM Module**

```javascript
// In App.jsx
const module = await import('../cpp/wasm/pathfinder.js')
const wasmModule = await module.default
```

#### 2. **Initializing the Grid**

```javascript
// Initialize grid with dimensions
wasmModule.initPathfinder(GRID_WIDTH, GRID_HEIGHT)

// Set grid data (0 = walkable, 1 = obstacle)
const flatGrid = grid.flat() // Convert 2D to 1D array
wasmModule.setGridData(flatGrid)
```

#### 3. **Finding a Path**

```javascript
// Call C++ function through WASM
const pathArray = wasmModule.getPath(startX, startY, endX, endY)

// Convert returned array to coordinate pairs
const path = []
for (let i = 0; i < pathArray.length; i += 2) {
  path.push({ x: pathArray[i], y: pathArray[i + 1] })
}
```

### C++ Module Overview

The C++ module implements **three pathfinding algorithms**, each with different characteristics:

#### **A* Search** (`astar.h/cpp`) ⭐ Recommended
- **Time Complexity:** O(b^d) - where b = branching factor, d = depth
- **Heuristic:** Manhattan distance
- **Best For:** Optimal paths with good performance
- **Characteristics:**
  - Combines actual cost (g) and estimated cost (h)
  - Priority queue based on f = g + h
  - Explores fewer nodes than Dijkstra
- **JavaScript API:**
  ```javascript
  wasmModule.initAStar(width, height)
  wasmModule.setGridForAStar(flatGridArray)
  const result = wasmModule.findPathAStar(startX, startY, endX, endY)
  // result.path, result.found, result.nodesExplored, result.computeTime
  ```

#### **Dijkstra's Algorithm** (`dijkstra.h/cpp`) 🔬 Thorough
- **Time Complexity:** O((V + E) log V) - where V = vertices, E = edges
- **Heuristic:** None (uniform cost search)
- **Best For:** Weighted grids, guaranteed shortest path
- **Characteristics:**
  - No heuristic function
  - Explores nodes by distance from start
  - More thorough but slower than A*
- **JavaScript API:**
  ```javascript
  wasmModule.initDijkstra(width, height)
  wasmModule.setGridForDijkstra(flatGridArray)
  const result = wasmModule.findPathDijkstra(startX, startY, endX, endY)
  ```

#### **Breadth-First Search (BFS)** (`bfs.h/cpp`) 🎯 Simple
- **Time Complexity:** O(V + E)
- **Heuristic:** None
- **Best For:** Unweighted grids, simplicity
- **Characteristics:**
  - Uses simple queue (FIFO)
  - Level-by-level exploration
  - Simplest and most elegant
- **JavaScript API:**
  ```javascript
  wasmModule.initBFS(width, height)
  wasmModule.setGridForBFS(flatGridArray)
  const result = wasmModule.findPathBFS(startX, startY, endX, endY)
  ```

#### **Emscripten Bindings** (`bindings.cpp`):
- Exposes all C++ functions to JavaScript
- Handles type conversions (arrays, parameters)
- Returns structured results with statistics
- Manages memory allocation/deallocation

#### **Shared Structures** (`common.h`):
```cpp
struct PathResult {
  std::vector<int> path;      // Coordinates: [x0, y0, x1, y1, ...]
  int nodesExplored;          // Performance metric
  float computeTime;          // Milliseconds
  bool pathFound;             // Path exists?
};
```

## 🔄 How Algorithms Compare

| Feature | A* | Dijkstra | BFS |
|---------|-----|----------|-----|
| **Optimal** | ✅ | ✅ | ✅ |
| **Uses Heuristic** | ✅ | ❌ | ❌ |
| **Handles Weights** | ✅ | ✅ | ❌ |
| **Speed** | ⚡⚡⚡ | ⚡⚡ | ⚡ |
| **Nodes Explored** | 🟢 Few | 🟡 More | 🔴 Many |
| **Memory Usage** | 🟢 Low | 🟡 Medium | 🔴 High |
| **Best Case** | Simple grids | Weighted grids | Unweighted |

## 💻 React ↔ WebAssembly Communication

#### 1. **Loading the WASM Module**

```javascript
// In App.jsx
const module = await import('../cpp/wasm/pathfinder.js')
const wasmModule = await module.default
```

#### 2. **Choosing an Algorithm**

```javascript
const algorithm = 'astar'  // or 'dijkstra' or 'bfs'

// Initialize with chosen algorithm
if (algorithm === 'astar') {
  wasmModule.initAStar(GRID_WIDTH, GRID_HEIGHT)
} else if (algorithm === 'dijkstra') {
  wasmModule.initDijkstra(GRID_WIDTH, GRID_HEIGHT)
} else {
  wasmModule.initBFS(GRID_WIDTH, GRID_HEIGHT)
}
```

#### 3. **Finding a Path**

```javascript
// Set grid data (0 = walkable, 1 = obstacle)
const flatGrid = grid.flat() // Convert 2D to 1D array
wasmModule.setGridForAStar(flatGrid)

// Call the pathfinding function
const result = wasmModule.findPathAStar(startX, startY, endX, endY)

// Access results with statistics
if (result.found) {
  console.log(`Path found! Nodes explored: ${result.nodesExplored}`)
  console.log(`Compute time: ${result.computeTime.toFixed(2)}ms`)
  
  // Convert flat array to coordinate pairs
  const path = []
  for (let i = 0; i < result.path.length; i += 2) {
    path.push({ x: result.path[i], y: result.path[i + 1] })
  }
}
```

## 🎮 User Interaction

| Action | Control |
|--------|---------|
| **Place Obstacle** | Left Click |
| **Set Start** | Ctrl+Click |
| **Set End** | Shift+Click |
| **Select Algorithm** | Radio buttons in sidebar |
| **Find Path** | "Find Path" Button |
| **Clear Path** | "Clear Path" Button |
| **Reset Grid** | "Reset Grid" Button |

## 🔧 Configuration & Customization

### Grid Size

Edit grid dimensions in [src/App.jsx](src/App.jsx):

```javascript
const GRID_WIDTH = 40
const GRID_HEIGHT = 30
const CELL_SIZE = 20
```

### Choosing the Right Algorithm

In [src/App.jsx](src/App.jsx), the app stores the selected algorithm in state:

```javascript
const [algorithm, setAlgorithm] = useState('astar')  // 'astar' | 'dijkstra' | 'bfs'
```

The UI provides radio buttons to switch algorithms. Choose based on:

- **A* (Default):** Best for most cases - fast and optimal
- **Dijkstra:** When you need absolute consistency or have weighted costs
- **BFS:** Educational purposes or when simplicity is important

### Advanced: Modify Heuristic Function

To change the heuristic used by A*, edit [cpp/src/astar.cpp](cpp/src/astar.cpp):

```cpp
float AStar::heuristic(int x1, int y1, int x2, int y2) {
    // Current: Manhattan distance
    return std::abs(x1 - x2) + std::abs(y1 - y2);
    
    // Alternative: Euclidean distance
    // int dx = x1 - x2;
    // int dy = y1 - y2;
    // return std::sqrt(dx * dx + dy * dy);
    
    // Alternative: Chebyshev distance
    // return std::max(std::abs(x1 - x2), std::abs(y1 - y2));
}
```

After modifying, rebuild: `cd cpp && ./build.bat` (Windows) or `./build.sh` (Unix)

## 📦 Build Troubleshooting

### WASM Module Not Found

If you see: `"WASM module not built. Using demo mode."`

1. Verify Emscripten is installed:
```bash
emcc --version
```

2. Rebuild WASM:
```bash
cd cpp
./build.bat  # Windows
# or
./build.sh   # macOS/Linux
```

3. Verify output files:
```bash
ls cpp/wasm/
```

### Memory Issues During Build

If compilation fails with memory errors:

```bash
# Windows - increase memory limit
set NODE_OPTIONS=--max-old-space-size=4096
set EMCC_CACHE_LOCK_TIMEOUT=120

# macOS/Linux
export NODE_OPTIONS="--max-old-space-size=4096"
export EMCC_CACHE_LOCK_TIMEOUT=120
```

## 📝 Development Tips

### Adding New Features

1. **New Algorithm**: Modify `cpp/src/pathfinder.cpp`
2. **New API**: Add function to `cpp/src/bindings.cpp` with EMSCRIPTEN_BINDINGS
3. **Rebuild**: Run build script in `cpp/` directory
4. **Test**: Changes reflect in React app after rebuild

### Debugging

Enable debug symbols during WASM build:

```bash
# In cpp/build.bat or build.sh, change -O2 to -g
emcc -g ... # Generates source maps
```

### Performance Profiling

Use Chrome DevTools:
1. Open DevTools (F12)
2. Performance tab → Record
3. Click "Find Path"
4. Stop recording and analyze timeline

## 🌐 Browser Support

- ✅ Chrome 74+
- ✅ Firefox 79+
- ✅ Safari 14.1+
- ✅ Edge 79+

WebAssembly requires modern browsers with support for the WebAssembly JavaScript API.

## 📚 Learning Resources

- [Emscripten Documentation](https://emscripten.org/docs/index.html)
- [WebAssembly Concepts](https://webassembly.org/concepts/)
- [A* Algorithm Explanation](https://en.wikipedia.org/wiki/A*_search_algorithm)
- [React + Vite Setup](https://vitejs.dev/guide/)

## 🤝 Contributing

Feel free to extend this project:
- Add Dijkstra or Breadth-First Search algorithms
- Implement diagonal movement
- Add cost-weighted terrain
- Create pathfinding benchmarks
- Improve UI/UX

## 📄 License

MIT License - Feel free to use for personal and commercial projects

## 🙏 Acknowledgments

Based on the excellent [PathFinding.js](https://github.com/qiao/PathFinding.js/) project, rewritten with C++ + WebAssembly for better performance.

---

**Happy Pathfinding!** 🎯
