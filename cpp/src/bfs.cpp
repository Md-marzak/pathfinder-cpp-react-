#include "bfs.h"
#include <queue>
#include <algorithm>
#include <chrono>

BFS::BFS(int w, int h) : width(w), height(h), nodesExplored(0) {
    grid.resize(height, std::vector<int>(width, 0));
}

BFS::~BFS() {
}

bool BFS::isWalkable(int x, int y) {
    return isInBounds(x, y) && grid[y][x] == 0;
}

bool BFS::isInBounds(int x, int y) {
    return x >= 0 && x < width && y >= 0 && y < height;
}

void BFS::setGrid(int* gridData) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            grid[y][x] = gridData[y * width + x];
        }
    }
}

PathResult BFS::findPath(int startX, int startY, int endX, int endY) {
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
    
    std::queue<Node*> queue;
    
    Node* startNode = new Node(startX, startY);
    nodeMap[startY][startX] = startNode;
    queue.push(startNode);
    visited[startY][startX] = true;
    
    while (!queue.empty()) {
        Node* current = queue.front();
        queue.pop();
        nodesExplored++;
        
        // ✅ FIX: Record exploration order (was missing in original BFS)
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
            
            Node* neighbor = new Node(newX, newY);
            neighbor->parent = current;
            nodeMap[newY][newX] = neighbor;
            queue.push(neighbor);
            visited[newY][newX] = true;
        }
    }
    
    // No path found — cleanup memory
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