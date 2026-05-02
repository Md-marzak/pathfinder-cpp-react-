/**
 * WASM Module Integration Example
 * 
 * This file demonstrates how to use the compiled C++ pathfinder
 * module from JavaScript/React
 */

/**
 * Example 1: Basic usage
 */
async function basicExample() {
  // Import the WASM module
  const PathfinderModule = await import('./cpp/wasm/pathfinder.js')
  const Module = await PathfinderModule.default

  // Initialize with grid dimensions
  Module.initPathfinder(40, 30)

  // Create a simple grid (0 = walkable, 1 = obstacle)
  const grid = new Array(40 * 30).fill(0)
  
  // Add obstacles
  for (let i = 100; i < 200; i++) {
    grid[i] = 1
  }

  // Set grid data
  Module.setGridData(grid)

  // Find path from (5, 5) to (35, 25)
  const pathArray = Module.getPath(5, 5, 35, 25)
  
  // Convert to coordinate pairs
  const path = []
  for (let i = 0; i < pathArray.length; i += 2) {
    path.push({ x: pathArray[i], y: pathArray[i + 1] })
  }

  console.log('Path found:', path)
  return path
}

/**
 * Example 2: Multiple pathfinding queries
 */
async function multipleQueriesExample() {
  const PathfinderModule = await import('./cpp/wasm/pathfinder.js')
  const Module = await PathfinderModule.default

  // Initialize grid
  Module.initPathfinder(20, 20)
  
  // Create empty grid
  const grid = new Array(20 * 20).fill(0)
  Module.setGridData(grid)

  // Find multiple paths
  const paths = [
    Module.getPath(0, 0, 19, 19),
    Module.getPath(19, 0, 0, 19),
    Module.getPath(5, 5, 15, 15)
  ]

  console.log('Multiple paths:', paths)
  return paths
}

/**
 * Example 3: React Hook for WASM Module
 */
// Copy this into your React component:
/*
const wasmModule = useRef(null)

useEffect(() => {
  const loadWASM = async () => {
    try {
      const module = await import('../cpp/wasm/pathfinder.js')
      wasmModule.current = await module.default
      
      // Initialize
      wasmModule.current.initPathfinder(40, 30)
    } catch (err) {
      console.error('Failed to load WASM:', err)
    }
  }
  
  loadWASM()
}, [])

const findPath = (startX, startY, endX, endY, gridData) => {
  if (!wasmModule.current) return []
  
  wasmModule.current.initPathfinder(40, 30)
  wasmModule.current.setGridData(gridData.flat())
  
  const result = wasmModule.current.getPath(startX, startY, endX, endY)
  
  // Convert array to path
  const path = []
  for (let i = 0; i < result.length; i += 2) {
    path.push({ x: result[i], y: result[i + 1] })
  }
  
  return path
}
*/

export { basicExample, multipleQueriesExample }
