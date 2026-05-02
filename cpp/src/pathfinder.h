#ifndef PATHFINDER_H
#define PATHFINDER_H

#include <vector>
#include <queue>
#include <cmath>
#include <algorithm>

struct Node {
    int x, y;
    float g, h, f; // g = cost from start, h = heuristic, f = g + h
    Node* parent;
    
    Node(int x, int y) : x(x), y(y), g(0), h(0), f(0), parent(nullptr) {}
};

class Pathfinder {
private:
    std::vector<std::vector<int>> grid;
    int width, height;
    
    float heuristic(int x1, int y1, int x2, int y2);
    bool isWalkable(int x, int y);
    bool isInBounds(int x, int y);
    
public:
    Pathfinder(int w, int h);
    ~Pathfinder();
    
    void setGrid(int* gridData);
    std::vector<int> findPath(int startX, int startY, int endX, int endY);
    void printGrid();
};

#endif
