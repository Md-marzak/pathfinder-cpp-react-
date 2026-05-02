#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "common.h"
#include <vector>

/**
 * Dijkstra's Algorithm
 * 
 * Explores nodes in order of distance from start.
 * Guarantees shortest path but explores more nodes than A*.
 * No heuristic function needed.
 */
class Dijkstra {
private:
    struct Node {
        int x, y;
        float cost;  // Cost from start
        Node* parent;
        
        Node(int x, int y, float cost = 0.0f) : x(x), y(y), cost(cost), parent(nullptr) {}
        
        bool operator>(const Node& other) const {
            return cost > other.cost;
        }
    };

    std::vector<std::vector<int>> grid;
    int width, height;
    int nodesExplored;
    
    bool isWalkable(int x, int y);
    bool isInBounds(int x, int y);
    
public:
    Dijkstra(int w, int h);
    ~Dijkstra();
    
    void setGrid(int* gridData);
    PathResult findPath(int startX, int startY, int endX, int endY);
};

#endif
