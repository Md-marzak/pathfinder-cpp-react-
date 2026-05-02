#ifndef PATHFINDING_COMMON_H
#define PATHFINDING_COMMON_H

#include <vector>

/**
 * Common structures and constants for pathfinding algorithms
 */

// Grid cell value: 0 = walkable, 1 = obstacle
typedef int GridCell;

// Directions order: up, right, down, left (conventional) to improve BFS traversal
static const int DIRECTIONS[4][2] = {
    {0, -1},  // up
    {1, 0},   // right
    {0, 1},   // down
    {-1, 0}   // left
};

static const int NUM_DIRECTIONS = 4;

/**
 * Result structure returned by pathfinding algorithms
 */
struct PathResult {
    std::vector<int> path;      // Flattened path: [x0, y0, x1, y1, ...]
    int nodesExplored;          // Number of nodes evaluated
    float computeTime;          // Computation time in milliseconds
    bool pathFound;             // Whether a path exists
    std::vector<int> exploredOrder; // Order of explored nodes (flattened x,y pairs)
    
    PathResult() : nodesExplored(0), computeTime(0.0f), pathFound(false) {}
};

#endif
