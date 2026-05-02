#include "pathfinder.h"
#include <iostream>

Pathfinder::Pathfinder(int w, int h) : width(w), height(h) {
    grid.resize(height, std::vector<int>(width, 0));
}

Pathfinder::~Pathfinder() {
}

float Pathfinder::heuristic(int x1, int y1, int x2, int y2) {
    // Manhattan distance heuristic
    return std::abs(x1 - x2) + std::abs(y1 - y2);
}

bool Pathfinder::isWalkable(int x, int y) {
    return isInBounds(x, y) && grid[y][x] == 0;
}

bool Pathfinder::isInBounds(int x, int y) {
    return x >= 0 && x < width && y >= 0 && y < height;
}

void Pathfinder::setGrid(int* gridData) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            grid[y][x] = gridData[y * width + x];
        }
    }
}

std::vector<int> Pathfinder::findPath(int startX, int startY, int endX, int endY) {
    std::vector<int> path;
    
    if (!isWalkable(startX, startY) || !isWalkable(endX, endY)) {
        return path; // Return empty path if start or end is not walkable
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
    
    int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    
    while (!openList.empty()) {
        Node* current = openList.top();
        openList.pop();
        
        if (current->x == endX && current->y == endY) {
            // Path found, reconstruct it
            while (current) {
                path.push_back(current->x);
                path.push_back(current->y);
                current = current->parent;
            }
            std::reverse(path.begin(), path.end());
            
            // Cleanup memory
            for (int y = 0; y < height; y++) {
                for (int x = 0; x < width; x++) {
                    if (openSet[y][x] != nullptr) delete openSet[y][x];
                }
            }
            return path;
        }
        
        closedSet[current->y][current->x] = true;
        
        // Check all 4 neighbors
        for (int i = 0; i < 4; i++) {
            int newX = current->x + directions[i][0];
            int newY = current->y + directions[i][1];
            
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
            }
        }
    }
    
    // No path found, cleanup memory
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (openSet[y][x] != nullptr) delete openSet[y][x];
        }
    }
    
    return path; // Return empty path
}

void Pathfinder::printGrid() {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            std::cout << grid[y][x] << " ";
        }
        std::cout << std::endl;
    }
}
