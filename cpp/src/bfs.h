#ifndef BFS_H 
#define BFS_H 
#include "common.h" 
#include <vector> 
/** * Breadth-First Search (BFS) Algorithm * 
 * * Explores nodes level by level from the start node. 
 * * Guarantees shortest path for unweighted grids. 
 * * Simple and reliable for maze solving. */ 
class BFS { 
    private: struct Node 
    { int x, y; 
        Node* parent; 
        Node(int x, int y) : x(x), y(y), parent(nullptr) {} };

        std::vector<std::vector<int>> grid;
         int width, height;
          int nodesExplored;
           bool isWalkable(int x, int y); 
           bool isInBounds(int x, int y); 
           
           public: 
           BFS(int w, int h); 
           ~BFS(); 
           void setGrid(int* gridData);
            PathResult findPath(int startX, int startY, int endX, int endY); };
            
            
            #endif