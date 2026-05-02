// Minimal PathFinding.js-like wrapper around the Emscripten Module
// Exposes Grid and Finder classes that delegate to the WASM functions

export class Grid {
  constructor(width, height, matrix = null) {
    this.width = width
    this.height = height
    if (matrix && matrix.length === height && matrix[0].length === width) {
      this.matrix = matrix
    } else {
      this.matrix = Array(height).fill(0).map(() => Array(width).fill(0))
    }
  }

  getWidth() { return this.width }
  getHeight() { return this.height }

  isWalkableAt(x, y) {
    return this.inBounds(x, y) && this.matrix[y][x] === 0
  }

  setWalkableAt(x, y, walkable) {
    if (!this.inBounds(x, y)) return
    this.matrix[y][x] = walkable ? 0 : 1
  }

  inBounds(x, y) { return x >= 0 && x < this.width && y >= 0 && y < this.height }

  // Flatten row-major to match C++ setGrid expectation
  toFlatArray() {
    const flat = new Array(this.width * this.height)
    for (let y = 0; y < this.height; y++) {
      for (let x = 0; x < this.width; x++) {
        flat[y * this.width + x] = this.matrix[y][x]
      }
    }
    return flat
  }
}

class BaseFinder {
  constructor(name) { this.name = name }

  // grid: instance of Grid
  findPath(startX, startY, endX, endY, grid) {
    if (typeof window.Module === 'undefined') {
      throw new Error('WASM Module not loaded')
    }

    const flat = grid.toFlatArray()

    if (this.name === 'astar') {
      window.Module.initAStar(grid.getWidth(), grid.getHeight())
      window.Module.setGridForAStar(flat)
      return window.Module.findPathAStar(startX, startY, endX, endY)
    } else if (this.name === 'dijkstra') {
      window.Module.initDijkstra(grid.getWidth(), grid.getHeight())
      window.Module.setGridForDijkstra(flat)
      return window.Module.findPathDijkstra(startX, startY, endX, endY)
    } else if (this.name === 'bfs') {
      window.Module.initBFS(grid.getWidth(), grid.getHeight())
      window.Module.setGridForBFS(flat)
      return window.Module.findPathBFS(startX, startY, endX, endY)
    }
    throw new Error('Unknown finder: ' + this.name)
  }
}

export class AStarFinder extends BaseFinder { constructor() { super('astar') } }
export class DijkstraFinder extends BaseFinder { constructor() { super('dijkstra') } }
export class BFSFinder extends BaseFinder { constructor() { super('bfs') } }

export default {
  Grid,
  AStarFinder,
  DijkstraFinder,
  BFSFinder
}
