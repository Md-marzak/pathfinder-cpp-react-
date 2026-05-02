import React, { useState, useEffect, useRef } from 'react'
import Canvas from './components/Canvas'
import Controls from './components/Controls'
import { Grid, AStarFinder, DijkstraFinder, BFSFinder } from './wasmWrapper'
import './App.css'

const GRID_WIDTH = 40
const GRID_HEIGHT = 30
const CELL_SIZE = 20

function App() {
  const [grid, setGrid] = useState([])
  const [startPos, setStartPos] = useState({ x: 5, y: 5 })
  const [endPos, setEndPos] = useState({ x: 35, y: 25 })
  const [path, setPath] = useState([])
  const [isLoading, setIsLoading] = useState(true)
  const [error, setError] = useState(null)
  const [algorithm, setAlgorithm] = useState('astar')
  const [pathStats, setPathStats] = useState(null)
  const [visitedNodes, setVisitedNodes] = useState([])
  const wasmModule = useRef(null)

  // Initialize WASM module
  useEffect(() => {
    const initWASM = async () => {
      try {
        setIsLoading(true)

        // Load Emscripten-generated script from public/pathfinder.js
        await new Promise((resolve, reject) => {
          // If Module already present (hot reload), use it
          if (window.PathfinderModule || window.Module) {
            wasmModule.current = window.PathfinderModule || window.Module
            resolve()
            return
          }

          // Ensure Module exists and capture onRuntimeInitialized
          window.Module = window.Module || {}
          window.Module.onRuntimeInitialized = function () {
            wasmModule.current = window.Module
            resolve()
          }

          const script = document.createElement('script')
          script.src = '/pathfinder.js'
          script.async = true
          script.onload = () => {
            // Some builds immediately call onRuntimeInitialized; otherwise wait
            if (wasmModule.current) resolve()
          }
          script.onerror = (e) => reject(e)
          document.body.appendChild(script)
        })

        // Initialize grid
        const newGrid = Array(GRID_HEIGHT)
          .fill(0)
          .map(() => Array(GRID_WIDTH).fill(0))

        // Add some obstacles
        addObstacles(newGrid)
        setGrid(newGrid)
        setError(null)
      } catch (err) {
        console.error('Failed to load WASM module:', err)
        // Fallback: use a mock implementation for demo
        const newGrid = Array(GRID_HEIGHT)
          .fill(0)
          .map(() => Array(GRID_WIDTH).fill(0))
        addObstacles(newGrid)
        setGrid(newGrid)
        setError('WASM module not built or failed to load. Using demo mode. Build with: cd cpp && npm run build:wasm')
      } finally {
        setIsLoading(false)
      }
    }

    initWASM()
  }, [])

  const addObstacles = (gridData) => {
    // Add some rectangular obstacles
    for (let x = 10; x < 20; x++) {
      for (let y = 8; y < 15; y++) {
        gridData[y][x] = 1
      }
    }
    
    for (let x = 25; x < 32; x++) {
      for (let y = 12; y < 20; y++) {
        gridData[y][x] = 1
      }
    }

    for (let y = 15; y < 18; y++) {
      for (let x = 5; x < 25; x++) {
        if (!(x >= 10 && x < 20)) {
          gridData[y][x] = 1
        }
      }
    }
  }

  const handleFindPath = async () => {
    if (!grid.length) return

    try {
      let pathResult = []
      let stats = {
        algorithm: algorithm.toUpperCase(),
        pathFound: false,
        nodesExplored: 0,
        computeTime: 0
      }

      if (wasmModule.current) {
        // Use PathFinding-like wrapper which delegates to WASM
        const wasmGrid = new Grid(GRID_WIDTH, GRID_HEIGHT, grid)

        let result = {}
        if (algorithm === 'astar') {
          const finder = new AStarFinder()
          result = finder.findPath(startPos.x, startPos.y, endPos.x, endPos.y, wasmGrid)
        } else if (algorithm === 'dijkstra') {
          const finder = new DijkstraFinder()
          result = finder.findPath(startPos.x, startPos.y, endPos.x, endPos.y, wasmGrid)
        } else if (algorithm === 'bfs') {
          const finder = new BFSFinder()
          result = finder.findPath(startPos.x, startPos.y, endPos.x, endPos.y, wasmGrid)
        }
        
        // extract visited nodes (exploration order) and final path
        console.log('WASM result raw:', result)
        
        // Use pathCoords and visitedCoords if available (object arrays), otherwise fall back to flattened conversion
        let visitedCoords = []
        let pathCoords = []
        
        if (result.pathCoords && Array.isArray(result.pathCoords) && result.pathCoords.length > 0) {
          // Use object array directly
          pathCoords = Array.from(result.pathCoords)
          console.log('Using pathCoords objects from WASM:', pathCoords)
        } else {
          // Fall back to flattened array conversion with auto-swap detection
          let pathResult = Array.from(result.path || [])
          let pathSwapped = false
          for (let i = 0; i < pathResult.length; i += 2) {
            const a = pathResult[i]
            const b = pathResult[i + 1]
            if (a >= GRID_WIDTH || b >= GRID_HEIGHT) {
              pathSwapped = true
              break
            }
          }
          if (pathSwapped) {
            console.warn('Detected swapped path coordinate pairs from WASM result — fixing (y,x) -> (x,y)')
            const fixed = []
            for (let i = 0; i < pathResult.length; i += 2) {
              const a = pathResult[i]
              const b = pathResult[i + 1]
              fixed.push(b, a)
            }
            pathResult = fixed
          }
          for (let i = 0; i < pathResult.length; i += 2) {
            pathCoords.push({ x: pathResult[i], y: pathResult[i + 1] })
          }
        }
        
        if (result.visitedCoords && Array.isArray(result.visitedCoords) && result.visitedCoords.length > 0) {
          // Use object array directly
          visitedCoords = Array.from(result.visitedCoords)
          console.log('Using visitedCoords objects from WASM:', visitedCoords.length, 'nodes')
        } else {
          // Fall back to flattened array conversion
          let visitedFlat = Array.from(result.visited || [])
          let swapped = false
          for (let i = 0; i < visitedFlat.length; i += 2) {
            const a = visitedFlat[i]
            const b = visitedFlat[i + 1]
            if (a >= GRID_WIDTH || b >= GRID_HEIGHT) {
              swapped = true
              break
            }
          }
          if (swapped) {
            console.warn('Detected swapped coordinate pairs from WASM result — fixing (y,x) -> (x,y)')
            const fixed = []
            for (let i = 0; i < visitedFlat.length; i += 2) {
              const a = visitedFlat[i]
              const b = visitedFlat[i + 1]
              fixed.push(b, a)
            }
            visitedFlat = fixed
          }
          for (let i = 0; i < visitedFlat.length; i += 2) {
            visitedCoords.push({ x: visitedFlat[i], y: visitedFlat[i + 1] })
          }
        }
        stats.pathFound = result.found
        stats.nodesExplored = result.nodesExplored || 0
        stats.computeTime = result.computeTime || 0

        // Animate exploration before showing final path
        setVisitedNodes([])
        const animDelay = Math.max(4, Math.floor(400 / Math.max(1, visitedCoords.length)))
        visitedCoords.forEach((node, idx) => {
          setTimeout(() => {
            setVisitedNodes(prev => {
              const next = prev.concat([node])
              return next
            })
          }, idx * animDelay)
        })

        // After animation finishes, set final path
        if (visitedCoords.length > 0) {
          setTimeout(() => {
            console.log('Final path coords:', pathCoords)
            if (pathCoords.length > 0) {
              const last = pathCoords[pathCoords.length - 1]
              console.log('Final path last node (should equal end):', last, 'expected end', endPos)
            }
            setPath(pathCoords)
            setVisitedNodes([])
          }, visitedCoords.length * animDelay + 120)
        } else {
          // No exploration recorded, just set path immediately
          console.log('Final path coords (no visited):', pathCoords)
          if (pathCoords.length > 0) {
            const last = pathCoords[pathCoords.length - 1]
            console.log('Final path last node (should equal end):', last, 'expected end', endPos)
          }
          setPath(pathCoords)
        }
      } else {
        // Fallback: simple path calculation (for demo)
        const pathResultFlat = calculateSimplePath(startPos, endPos, grid)
        stats.pathFound = pathResultFlat.length > 0
      }

      // if WASM path used, path already set after animation; set stats
      setPathStats(stats)
    } catch (err) {
      console.error('Error finding path:', err)
      // Fallback
      const fallbackPath = calculateSimplePath(startPos, endPos, grid)
      const path = []
      for (let i = 0; i < fallbackPath.length; i += 2) {
        path.push({ x: fallbackPath[i], y: fallbackPath[i + 1] })
      }
      setPath(path)
    }
  }

  const calculateSimplePath = (start, end, gridData) => {
    // Simple pathfinding fallback in JavaScript
    const result = []
    let x = start.x
    let y = start.y

    result.push(x, y)

    while (x !== end.x || y !== end.y) {
      const dx = Math.sign(end.x - x)
      const dy = Math.sign(end.y - y)

      // Try to move towards goal
      if (dx !== 0 && (gridData[y]?.[x + dx] ?? 1) === 0) {
        x += dx
      } else if (dy !== 0 && (gridData[y + dy]?.[x] ?? 1) === 0) {
        y += dy
      } else if (dx !== 0 && dy !== 0) {
        if (Math.random() > 0.5) {
          if ((gridData[y]?.[x + dx] ?? 1) === 0) x += dx
          else if ((gridData[y + dy]?.[x] ?? 1) === 0) y += dy
        } else {
          if ((gridData[y + dy]?.[x] ?? 1) === 0) y += dy
          else if ((gridData[y]?.[x + dx] ?? 1) === 0) x += dx
        }
      } else {
        break
      }

      result.push(x, y)

      if (result.length > 500) break // Safety limit
    }

    return result
  }

  // Fallback A* implementation in JavaScript that returns both path and visited order
  const computeAStarFallback = (start, end, gridData) => {
    const w = gridData[0].length
    const h = gridData.length
    const inBounds = (x, y) => x >= 0 && x < w && y >= 0 && y < h
    const isWalkable = (x, y) => inBounds(x, y) && gridData[y][x] === 0

    const key = (x, y) => `${x},${y}`

    const open = new Map()
    const closed = new Set()
    const visitedOrder = []

    const hx = (x1, y1, x2, y2) => Math.abs(x1 - x2) + Math.abs(y1 - y2)

    // use min-heap by array (simple) -> store as array and pick min each time (ok for small grids)
    open.set(key(start.x, start.y), { x: start.x, y: start.y, g: 0, f: hx(start.x, start.y, end.x, end.y), parent: null })

    const dirs = [[0,1],[1,0],[0,-1],[-1,0]]

    let found = false
    const startTime = performance.now()

    while (open.size > 0) {
      // pick node with lowest f
      let currentKey = null
      let currentNode = null
      for (const [k, v] of open.entries()) {
        if (!currentNode || v.f < currentNode.f) {
          currentNode = v
          currentKey = k
        }
      }

      open.delete(currentKey)
      closed.add(currentKey)
      visitedOrder.push(currentNode.x, currentNode.y)

      if (currentNode.x === end.x && currentNode.y === end.y) {
        // reconstruct
        const path = []
        let n = currentNode
        while (n) {
          path.push(n.x, n.y)
          n = n.parent
        }
        path.reverse()
        const endTime = performance.now()
        return { path, visited: visitedOrder, nodesExplored: visitedOrder.length/2, computeTime: endTime - startTime, found: true }
      }

      for (const d of dirs) {
        const nx = currentNode.x + d[0]
        const ny = currentNode.y + d[1]
        const k = key(nx, ny)
        if (!isWalkable(nx, ny) || closed.has(k)) continue

        const tentativeG = currentNode.g + 1
        const existing = open.get(k)
        if (!existing || tentativeG < existing.g) {
          const node = { x: nx, y: ny, g: tentativeG, f: tentativeG + hx(nx, ny, end.x, end.y), parent: currentNode }
          open.set(k, node)
        }
      }
    }

    const endTime = performance.now()
    return { path: [], visited: visitedOrder, nodesExplored: visitedOrder.length/2, computeTime: endTime - startTime, found: false }
  }

  const handleClear = () => {
    setPath([])
    setPathStats(null)
  }

  const handleReset = () => {
    const newGrid = Array(GRID_HEIGHT)
      .fill(0)
      .map(() => Array(GRID_WIDTH).fill(0))
    addObstacles(newGrid)
    setGrid(newGrid)
    setPath([])
    setPathStats(null)
  }

  const handleGridClick = (x, y, button) => {
    if (button === 'start') {
      setStartPos({ x, y })
      setPath([])
      setPathStats(null)
    } else if (button === 'end') {
      setEndPos({ x, y })
      setPath([])
      setPathStats(null)
    } else if (button === 'obstacle') {
      const newGrid = grid.map(row => [...row])
      newGrid[y][x] = newGrid[y][x] === 0 ? 1 : 0
      setGrid(newGrid)
      setPath([])
      setPathStats(null)
    }
  }

  const handleAlgorithmChange = (algo) => {
    setAlgorithm(algo)
    setPath([])
    setPathStats(null)
  }

  return (
    <div className="app">
      <div className="container">
        <header className="header">
          <h1>🗺️ WASM Pathfinder</h1>
          <p>Multiple algorithms: A* | Dijkstra | BFS</p>
        </header>

        {error && <div className="error-banner">{error}</div>}

        <div className="content">
          <aside className="sidebar">
            <Controls
              onFindPath={handleFindPath}
              onClear={handleClear}
              onReset={handleReset}
              startPos={startPos}
              endPos={endPos}
              isLoading={isLoading}
              algorithm={algorithm}
              onAlgorithmChange={handleAlgorithmChange}
              pathStats={pathStats}
            />
          </aside>

          <main className="main">
            {grid.length > 0 && (
              <Canvas
                grid={grid}
                startPos={startPos}
                endPos={endPos}
                path={path}
                visited={visitedNodes}
                cellSize={CELL_SIZE}
                onCellClick={handleGridClick}
              />
            )}
          </main>
        </div>

        <footer className="footer">
          <p>Left click to add obstacles | Ctrl+Click: Start (red) | Shift+Click: End (green)</p>
        </footer>
      </div>
    </div>
  )
}

export default App
