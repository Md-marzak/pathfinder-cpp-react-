#include "astar.h"
#include <queue>
#include <cmath>
#include <algorithm>
#include <chrono>

AStar::AStar(int w, int h) : width(w), height(h), nodesExplored(0) {
    grid.resize(height, std::vector<int>(width, 0));
}

AStar::~AStar() {
}

float AStar::heuristic(int x1, int y1, int x2, int y2) {
    // Manhattan distance heuristic
    return std::abs(x1 - x2) + std::abs(y1 - y2);
}

bool AStar::isWalkable(int x, int y) {
    return isInBounds(x, y) && grid[y][x] == 0;
}

bool AStar::isInBounds(int x, int y) {
    return x >= 0 && x < width && y >= 0 && y < height;
}

void AStar::setGrid(int* gridData) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            grid[y][x] = gridData[y * width + x];
        }
    }
}

PathResult AStar::findPath(int startX, int startY, int endX, int endY) {
    auto startTime = std::chrono::high_resolution_clock::now();
    nodesExplored = 0;
    
    PathResult result;
    
    if (!isWalkable(startX, startY) || !isWalkable(endX, endY)) {
        auto endTime = std::chrono::high_resolution_clock::now();
        result.computeTime = std::chrono::duration<float, std::milli>(endTime - startTime).count();
        return result;
    }
    
    std::vector<std::vector<Node*>> openSet(height, std::vector<Node*>(width, nullptr));
    std::vector<std::vector<bool>> closedSet(height, std::vector<bool>(width, false));
    
    auto cmp = [](Node* a, Node* b) { return a->f > b->f; };
    std::priority_queue<Node*, std::vector<Node*>, decltype(cmp)> openList(cmp);
    
    Node* startNode = new Node(startX, startY);
    startNode->g = 0;
    startNode->h = heuristic(startX, startY, endX, endY);
    startNode->f = startNode->h;
    
    openSet[startY][startX] = startNode;
    openList.push(startNode);
    
    while (!openList.empty()) {
        Node* current = openList.top();
        openList.pop();

        // Skip already closed nodes (stale entries in the priority queue)
        if (closedSet[current->y][current->x]) {
            continue;
        }
        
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
                    if (openSet[y][x] != nullptr) delete openSet[y][x];
                }
            }
            
            auto endTime = std::chrono::high_resolution_clock::now();
            result.computeTime = std::chrono::duration<float, std::milli>(endTime - startTime).count();
            result.nodesExplored = nodesExplored;
            return result;
        }
        
        closedSet[current->y][current->x] = true;
        
        // Check all 4 neighbors
        for (int i = 0; i < NUM_DIRECTIONS; i++) {
            int newX = current->x + DIRECTIONS[i][0];
            int newY = current->y + DIRECTIONS[i][1];
            
            if (!isWalkable(newX, newY) || closedSet[newY][newX]) {
                continue;
            }
            
            float newG = current->g + 1.0f;
            
            Node* neighbor = openSet[newY][newX];
            
            if (neighbor == nullptr) {
                neighbor = new Node(newX, newY);
                neighbor->g = newG;
                neighbor->h = heuristic(newX, newY, endX, endY);
                neighbor->f = neighbor->g + neighbor->h;
                neighbor->parent = current;
                openSet[newY][newX] = neighbor;
                openList.push(neighbor);
            } else if (newG < neighbor->g) {
                neighbor->g = newG;
                neighbor->f = neighbor->g + neighbor->h;
                neighbor->parent = current;
                // Re-push with updated cost; stale entry is skipped via closedSet check above
                openList.push(neighbor);
            }
        }
    }
    
    // No path found — cleanup memory
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (openSet[y][x] != nullptr) delete openSet[y][x];
        }
    }
    
    auto endTime = std::chrono::high_resolution_clock::now();
    result.computeTime = std::chrono::duration<float, std::milli>(endTime - startTime).count();
    result.nodesExplored = nodesExplored;
    return result;
}