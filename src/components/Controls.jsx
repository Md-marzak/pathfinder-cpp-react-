import React from 'react'
import './Controls.css'

function Controls({ 
  onFindPath, 
  onClear, 
  onReset, 
  startPos, 
  endPos, 
  isLoading,
  algorithm,
  onAlgorithmChange,
  pathStats
}) {
  return (
    <div className="controls">
      <div className="control-group">
        <h3>🎮 Controls</h3>
        
        <div className="info-box">
          <div className="info-item">
            <div className="color-indicator start"></div>
            <div>
              <strong>Start</strong>
              <p className="coords">{startPos.x}, {startPos.y}</p>
            </div>
            <small>Ctrl+Click</small>
          </div>

          <div className="info-item">
            <div className="color-indicator end"></div>
            <div>
              <strong>End</strong>
              <p className="coords">{endPos.x}, {endPos.y}</p>
            </div>
            <small>Shift+Click</small>
          </div>

          <div className="info-item">
            <div className="color-indicator obstacle"></div>
            <div>
              <strong>Obstacle</strong>
            </div>
            <small>Left Click</small>
          </div>
        </div>
      </div>

      <div className="control-group">
        <h3>🧮 Algorithm</h3>
        
        <div className="algorithm-selector">
          <label className={`algo-option ${algorithm === 'astar' ? 'active' : ''}`}>
            <input 
              type="radio" 
              value="astar" 
              checked={algorithm === 'astar'}
              onChange={(e) => onAlgorithmChange(e.target.value)}
            />
            <span>A*</span>
            <small>Optimal & Fast</small>
          </label>

          <label className={`algo-option ${algorithm === 'dijkstra' ? 'active' : ''}`}>
            <input 
              type="radio" 
              value="dijkstra" 
              checked={algorithm === 'dijkstra'}
              onChange={(e) => onAlgorithmChange(e.target.value)}
            />
            <span>Dijkstra</span>
            <small>Optimal</small>
          </label>

          <label className={`algo-option ${algorithm === 'bfs' ? 'active' : ''}`}>
            <input 
              type="radio" 
              value="bfs" 
              checked={algorithm === 'bfs'}
              onChange={(e) => onAlgorithmChange(e.target.value)}
            />
            <span>BFS</span>
            <small>Simple</small>
          </label>
        </div>
      </div>

      <div className="control-group">
        <h3>⚙️ Actions</h3>
        
        <button 
          className="btn btn-primary" 
          onClick={onFindPath}
          disabled={isLoading}
        >
          🔍 Find Path
        </button>

        <button 
          className="btn btn-secondary" 
          onClick={onClear}
        >
          🗑️ Clear Path
        </button>

        <button 
          className="btn btn-danger" 
          onClick={onReset}
        >
          🔄 Reset Grid
        </button>
      </div>

      {pathStats && (
        <div className="control-group stats">
          <h3>📊 Results</h3>
          <div className="stats-box">
            <div className="stat-item">
              <span className="label">Algorithm:</span>
              <span className="value">{pathStats.algorithm}</span>
            </div>
            <div className="stat-item">
              <span className="label">Path Found:</span>
              <span className="value">{pathStats.pathFound ? '✅ Yes' : '❌ No'}</span>
            </div>
            <div className="stat-item">
              <span className="label">Nodes Explored:</span>
              <span className="value">{pathStats.nodesExplored}</span>
            </div>
            {/* <div className="stat-item">
              <span className="label">Time:</span>
              <span className="value">{pathStats.computeTime.toFixed(2)} ms</span>
            </div> */}
          </div>
        </div>
      )}

      <div className="control-group">
        <h3>ℹ️ Info</h3>
        <div className="info-text">
          <p><strong>Pathfinding Library</strong></p>
          <p>Three classic graph search algorithms implemented in C++ and compiled to WebAssembly.</p>
        </div>
      </div>
    </div>
  )
}

export default Controls
