#include <emscripten/bind.h>
#include "common.h"
#include "astar.h"
#include "dijkstra.h"
#include "bfs.h"

using namespace emscripten;

// Single algorithm instance (user selects which one to use)
AStar* astarSolver = nullptr;
Dijkstra* dijkstraSolver = nullptr;
BFS* bfsSolver = nullptr;

int currentGridWidth = 0;
int currentGridHeight = 0;
int* currentGridData = nullptr;

// ==================== A* Functions ====================

void initAStar(int width, int height) {
    if (astarSolver != nullptr) {
        delete astarSolver;
    }
    astarSolver = new AStar(width, height);
    currentGridWidth = width;
    currentGridHeight = height;
}

void setGridForAStar(emscripten::val gridData) {
    if (astarSolver == nullptr) return;
    
    unsigned int len = gridData["length"].as<unsigned int>();
    int* buffer = new int[len];
    
    for (unsigned int i = 0; i < len; i++) {
        buffer[i] = gridData[i].as<int>();
    }
    
    astarSolver->setGrid(buffer);
    delete[] buffer;
}

emscripten::val findPathAStar(int startX, int startY, int endX, int endY) {
    if (astarSolver == nullptr) {
        return emscripten::val::array();
    }
    
    PathResult result = astarSolver->findPath(startX, startY, endX, endY);
    
    emscripten::val resultObj = emscripten::val::object();
    
    // Convert path to JS array
    emscripten::val pathArray = emscripten::val::array();
    for (size_t i = 0; i < result.path.size(); i++) {
        pathArray.set(i, result.path[i]);
    }

    // Also provide path as array of {x,y} objects for clarity
    emscripten::val pathCoords = emscripten::val::array();
    for (size_t i = 0; i + 1 < result.path.size(); i += 2) {
        emscripten::val coord = emscripten::val::object();
        coord.set("x", result.path[i]);
        coord.set("y", result.path[i + 1]);
        pathCoords.set(i/2, coord);
    }

    // Convert explored order to JS array
    emscripten::val visitedArray = emscripten::val::array();
    for (size_t i = 0; i < result.exploredOrder.size(); i++) {
        visitedArray.set(i, result.exploredOrder[i]);
    }

    // Also provide visited as array of {x,y} objects
    emscripten::val visitedCoords = emscripten::val::array();
    for (size_t i = 0; i + 1 < result.exploredOrder.size(); i += 2) {
        emscripten::val coord = emscripten::val::object();
        coord.set("x", result.exploredOrder[i]);
        coord.set("y", result.exploredOrder[i + 1]);
        visitedCoords.set(i/2, coord);
    }
    
    resultObj.set("path", pathArray);
    resultObj.set("pathCoords", pathCoords);
    resultObj.set("visited", visitedArray);
    resultObj.set("visitedCoords", visitedCoords);
    resultObj.set("found", result.pathFound);
    resultObj.set("nodesExplored", result.nodesExplored);
    resultObj.set("computeTime", result.computeTime);
    resultObj.set("algorithm", "A*");
    
    return resultObj;
}

// ==================== Dijkstra Functions ====================

void initDijkstra(int width, int height) {
    if (dijkstraSolver != nullptr) {
        delete dijkstraSolver;
    }
    dijkstraSolver = new Dijkstra(width, height);
    currentGridWidth = width;
    currentGridHeight = height;
}

void setGridForDijkstra(emscripten::val gridData) {
    if (dijkstraSolver == nullptr) return;
    
    unsigned int len = gridData["length"].as<unsigned int>();
    int* buffer = new int[len];
    
    for (unsigned int i = 0; i < len; i++) {
        buffer[i] = gridData[i].as<int>();
    }
    
    dijkstraSolver->setGrid(buffer);
    delete[] buffer;
}

emscripten::val findPathDijkstra(int startX, int startY, int endX, int endY) {
    if (dijkstraSolver == nullptr) {
        return emscripten::val::array();
    }
    
    PathResult result = dijkstraSolver->findPath(startX, startY, endX, endY);
    
    emscripten::val resultObj = emscripten::val::object();
    
    // Convert path to JS array
    emscripten::val pathArray = emscripten::val::array();
    for (size_t i = 0; i < result.path.size(); i++) {
        pathArray.set(i, result.path[i]);
    }

    // Also provide path as array of {x,y} objects for clarity
    emscripten::val pathCoords = emscripten::val::array();
    for (size_t i = 0; i + 1 < result.path.size(); i += 2) {
        emscripten::val coord = emscripten::val::object();
        coord.set("x", result.path[i]);
        coord.set("y", result.path[i + 1]);
        pathCoords.set(i/2, coord);
    }

    // Convert explored order to JS array
    emscripten::val visitedArray = emscripten::val::array();
    for (size_t i = 0; i < result.exploredOrder.size(); i++) {
        visitedArray.set(i, result.exploredOrder[i]);
    }

    // Also provide visited as array of {x,y} objects
    emscripten::val visitedCoords = emscripten::val::array();
    for (size_t i = 0; i + 1 < result.exploredOrder.size(); i += 2) {
        emscripten::val coord = emscripten::val::object();
        coord.set("x", result.exploredOrder[i]);
        coord.set("y", result.exploredOrder[i + 1]);
        visitedCoords.set(i/2, coord);
    }
    
    resultObj.set("path", pathArray);
    resultObj.set("pathCoords", pathCoords);
    resultObj.set("visited", visitedArray);
    resultObj.set("visitedCoords", visitedCoords);
    resultObj.set("found", result.pathFound);
    resultObj.set("nodesExplored", result.nodesExplored);
    resultObj.set("computeTime", result.computeTime);
    resultObj.set("algorithm", "Dijkstra");
    
    return resultObj;
}

// ==================== BFS Functions ====================

void initBFS(int width, int height) {
    if (bfsSolver != nullptr) {
        delete bfsSolver;
    }
    bfsSolver = new BFS(width, height);
    currentGridWidth = width;
    currentGridHeight = height;
}

void setGridForBFS(emscripten::val gridData) {
    if (bfsSolver == nullptr) return;
    
    unsigned int len = gridData["length"].as<unsigned int>();
    int* buffer = new int[len];
    
    for (unsigned int i = 0; i < len; i++) {
        buffer[i] = gridData[i].as<int>();
    }
    
    bfsSolver->setGrid(buffer);
    delete[] buffer;
}

emscripten::val findPathBFS(int startX, int startY, int endX, int endY) {
    if (bfsSolver == nullptr) {
        return emscripten::val::array();
    }
    
    PathResult result = bfsSolver->findPath(startX, startY, endX, endY);
    
    emscripten::val resultObj = emscripten::val::object();
    
    // Convert path to JS array
    emscripten::val pathArray = emscripten::val::array();
    for (size_t i = 0; i < result.path.size(); i++) {
        pathArray.set(i, result.path[i]);
    }

    // Also provide path as array of {x,y} objects for clarity
    emscripten::val pathCoords = emscripten::val::array();
    for (size_t i = 0; i + 1 < result.path.size(); i += 2) {
        emscripten::val coord = emscripten::val::object();
        coord.set("x", result.path[i]);
        coord.set("y", result.path[i + 1]);
        pathCoords.set(i/2, coord);
    }

    // Convert explored order to JS array
    emscripten::val visitedArray = emscripten::val::array();
    for (size_t i = 0; i < result.exploredOrder.size(); i++) {
        visitedArray.set(i, result.exploredOrder[i]);
    }

    // Also provide visited as array of {x,y} objects
    emscripten::val visitedCoords = emscripten::val::array();
    for (size_t i = 0; i + 1 < result.exploredOrder.size(); i += 2) {
        emscripten::val coord = emscripten::val::object();
        coord.set("x", result.exploredOrder[i]);
        coord.set("y", result.exploredOrder[i + 1]);
        visitedCoords.set(i/2, coord);
    }
    
    resultObj.set("path", pathArray);
    resultObj.set("pathCoords", pathCoords);
    resultObj.set("visited", visitedArray);
    resultObj.set("visitedCoords", visitedCoords);
    resultObj.set("found", result.pathFound);
    resultObj.set("nodesExplored", result.nodesExplored);
    resultObj.set("computeTime", result.computeTime);
    resultObj.set("algorithm", "BFS");
    
    return resultObj;
}

// ==================== Emscripten Bindings ====================

EMSCRIPTEN_BINDINGS(pathfinder_module) {
    // A* bindings
    function("initAStar", &initAStar);
    function("setGridForAStar", &setGridForAStar);
    function("findPathAStar", &findPathAStar);
    
    // Dijkstra bindings
    function("initDijkstra", &initDijkstra);
    function("setGridForDijkstra", &setGridForDijkstra);
    function("findPathDijkstra", &findPathDijkstra);
    
    // BFS bindings
    function("initBFS", &initBFS);
    function("setGridForBFS", &setGridForBFS);
    function("findPathBFS", &findPathBFS);
}
