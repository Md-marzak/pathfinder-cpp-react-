#include "dijkstra.h"
#include <queue>
#include <algorithm>
#include <chrono>

Dijkstra::Dijkstra(int w, int h) : width(w), height(h), nodesExplored(0) {
    grid.resize(height, std::vector<int>(width, 0));
}

Dijkstra::~Dijkstra() {
}

bool Dijkstra::isWalkable(int x, int y) {
    return isInBounds(x, y) && grid[y][x] == 0;
}

bool Dijkstra::isInBounds(int x, int y) {
    return x >= 0 && x < width && y >= 0 && y < height;
}

void Dijkstra::setGrid(int* gridData) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            grid[y][x] = gridData[y * width + x];
        }
    }
}

PathResult Dijkstra::findPath(int startX, int startY, int endX, int endY) {
    auto startTime = std::chrono::high_resolution_clock::now();
    nodesExplored = 0;
    
    PathResult result;
    
    if (!isWalkable(startX, startY) || !isWalkable(endX, endY)) {
        auto endTime = std::chrono::high_resolution_clock::now();
        result.computeTime = std::chrono::duration<float, std::milli>(endTime - startTime).count();
        return result;
    }
    
    std::vector<std::vector<Node*>> nodeMap(height, std::vector<Node*>(width, nullptr));
    std::vector<std::vector<bool>> visited(height, std::vector<bool>(width, false));
    
    auto cmp = [](Node* a, Node* b) { return a->cost > b->cost; };
    std::priority_queue<Node*, std::vector<Node*>, decltype(cmp)> openList(cmp);
    
    Node* startNode = new Node(startX, startY, 0.0f);
    nodeMap[startY][startX] = startNode;
    openList.push(startNode);
    
    while (!openList.empty()) {
        Node* current = openList.top();
        openList.pop();
        
        if (visited[current->y][current->x]) {
            continue;
        }
        
        visited[current->y][current->x] = true;
        nodesExplored++;
        // Record exploration order (x first, then y)
        result.exploredOrder.push_back(current->x);
        result.exploredOrder.push_back(current->y);
        
        if (current->x == endX && current->y == endY) {
            // ✅ FIX: Collect path as pairs, then reverse the pairs — NOT a flat reverse
            // A flat std::reverse on [x0,y0,x1,y1,...] would swap x and y within each pair!
            std::vector<std::pair<int,int>> pairs;
            Node* n = current;
            while (n) {
                pairs.push_back({n->x, n->y});
                n = n->parent;
            }
            std::reverse(pairs.begin(), pairs.end());
            for (auto& p : pairs) {
                result.path.push_back(p.first);   // x
                result.path.push_back(p.second);  // y
            }
            result.pathFound = true;
            
            // Cleanup memory
            for (int y = 0; y < height; y++) {
                for (int x = 0; x < width; x++) {
                    if (nodeMap[y][x] != nullptr) delete nodeMap[y][x];
                }
            }
            
            auto endTime = std::chrono::high_resolution_clock::now();
            result.computeTime = std::chrono::duration<float, std::milli>(endTime - startTime).count();
            result.nodesExplored = nodesExplored;
            return result;
        }
        
        // Check all 4 neighbors
        for (int i = 0; i < NUM_DIRECTIONS; i++) {
            int newX = current->x + DIRECTIONS[i][0];
            int newY = current->y + DIRECTIONS[i][1];
            
            if (!isWalkable(newX, newY) || visited[newY][newX]) {
                continue;
            }
            
            float newCost = current->cost + 1.0f;
            
            Node* neighbor = nodeMap[newY][newX];
            
            if (neighbor == nullptr) {
                neighbor = new Node(newX, newY, newCost);
                neighbor->parent = current;
                nodeMap[newY][newX] = neighbor;
                openList.push(neighbor);
            } else if (newCost < neighbor->cost) {
                neighbor->cost = newCost;
                neighbor->parent = current;
                openList.push(neighbor);
            }
        }
    }
    
    // ✅ FIX: No path found — cleanup memory and return empty result
    // The old code was incorrectly adding a fake straight-line path from start to end
    // even when no valid path existed through the obstacles!
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (nodeMap[y][x] != nullptr) delete nodeMap[y][x];
        }
    }
    
    // result.pathFound stays false, result.path stays empty — correct behaviour
    auto endTime = std::chrono::high_resolution_clock::now();
    result.computeTime = std::chrono::duration<float, std::milli>(endTime - startTime).count();
    result.nodesExplored = nodesExplored;
    return result;
}