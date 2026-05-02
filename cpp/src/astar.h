#ifndef ASTAR_H
#define ASTAR_H

#include "common.h"
#include <vector>

/**
 * A* Pathfinding Algorithm
 * 
 * Combines the actual cost (g) and estimated cost (h) to find an optimal path.
 * Fast and optimal when heuristic is admissible.
 */
class AStar {
private:
    struct Node {
        int x, y;
        float g, h, f;  // g = cost from start, h = heuristic, f = g + h
        Node* parent;
        
        Node(int x, int y) : x(x), y(y), g(0), h(0), f(0), parent(nullptr) {}
    };

    std::vector<std::vector<int>> grid;
    int width, height;
    int nodesExplored;
    
    float heuristic(int x1, int y1, int x2, int y2);
    bool isWalkable(int x, int y);
    bool isInBounds(int x, int y);
    
public:
    AStar(int w, int h);
    ~AStar();
    
    void setGrid(int* gridData);
    PathResult findPath(int startX, int startY, int endX, int endY);
};

#endif
