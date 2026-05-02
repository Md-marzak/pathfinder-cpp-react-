import React, { useRef, useEffect } from 'react'
import './Canvas.css'

function Canvas({ grid, startPos, endPos, path, cellSize, onCellClick, visited }) {
  const canvasRef = useRef(null)

  useEffect(() => {
    if (!canvasRef.current || grid.length === 0) return

    const canvas = canvasRef.current
    const ctx = canvas.getContext('2d')

    // Set canvas size
    canvas.width = grid[0].length * cellSize
    canvas.height = grid.length * cellSize

    // Clear canvas
    ctx.fillStyle = '#ffffff'
    ctx.fillRect(0, 0, canvas.width, canvas.height)

    // Draw grid
    ctx.strokeStyle = '#e0e0e0'
    ctx.lineWidth = 0.5
    for (let y = 0; y < grid.length; y++) {
      for (let x = 0; x < grid[0].length; x++) {
        const px = x * cellSize
        const py = y * cellSize

        // Draw cell
        if (grid[y][x] === 1) {
          // Obstacle
          ctx.fillStyle = '#2c3e50'
          ctx.fillRect(px, py, cellSize, cellSize)
        }

        // Grid lines
        ctx.strokeRect(px, py, cellSize, cellSize)
      }
    }

    // Draw visited exploration nodes (animation)
    if (visited && visited.length > 0) {
      ctx.fillStyle = 'rgba(102, 126, 234, 0.35)'
      for (const n of visited) {
        ctx.fillRect(n.x * cellSize + 1, n.y * cellSize + 1, cellSize - 2, cellSize - 2)
      }
    }

    // Draw path
    if (path.length > 0) {
      ctx.strokeStyle = '#3498db'
      ctx.lineWidth = 2
      ctx.beginPath()
      ctx.moveTo(path[0].x * cellSize + cellSize / 2, path[0].y * cellSize + cellSize / 2)

      for (let i = 1; i < path.length; i++) {
        ctx.lineTo(path[i].x * cellSize + cellSize / 2, path[i].y * cellSize + cellSize / 2)
      }
      ctx.stroke()

      // Draw path nodes (every node)
      ctx.fillStyle = '#3498db'
      for (let i = 0; i < path.length; i++) {
        const node = path[i]
        ctx.fillRect(node.x * cellSize + 6, node.y * cellSize + 6, cellSize - 12, cellSize - 12)
      }
    }

    // Draw start position
    ctx.fillStyle = '#e74c3c'
    ctx.beginPath()
    ctx.arc(
      startPos.x * cellSize + cellSize / 2,
      startPos.y * cellSize + cellSize / 2,
      cellSize / 2.5,
      0,
      Math.PI * 2
    )
    ctx.fill()

    // Draw end position
    ctx.fillStyle = '#2ecc71'
    ctx.beginPath()
    ctx.arc(
      endPos.x * cellSize + cellSize / 2,
      endPos.y * cellSize + cellSize / 2,
      cellSize / 2.5,
      0,
      Math.PI * 2
    )
    ctx.fill()
  }, [grid, startPos, endPos, path, cellSize, visited])

  const handleCanvasClick = (e) => {
    if (!canvasRef.current) return

    const rect = canvasRef.current.getBoundingClientRect()
    const x = Math.floor((e.clientX - rect.left) / cellSize)
    const y = Math.floor((e.clientY - rect.top) / cellSize)

    // Ensure within bounds
    if (x < 0 || x >= grid[0].length || y < 0 || y >= grid.length) return

    if (e.shiftKey) {
      onCellClick(x, y, 'end')
    } else if (e.ctrlKey || e.metaKey) {
      onCellClick(x, y, 'start')
    } else {
      onCellClick(x, y, 'obstacle')
    }
  }

  return (
    <div className="canvas-wrapper">
      <canvas
        ref={canvasRef}
        className="canvas"
        onClick={handleCanvasClick}
        title="Left: Toggle obstacle | Ctrl+Click: Set start | Shift+Click: Set end"
      />
    </div>
  )
}

export default Canvas
