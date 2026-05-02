@echo off
REM Build script for WebAssembly using Emscripten (Windows)

set OUTPUT_DIR=wasm
if not exist %OUTPUT_DIR% mkdir %OUTPUT_DIR%

echo Building WebAssembly module...

emcc ^
    -O2 ^
    -std=c++17 ^
    src\bindings.cpp ^
    src\astar.cpp ^
    src\dijkstra.cpp ^
    src\bfs.cpp ^
    -o %OUTPUT_DIR%\pathfinder.js ^
    --bind ^
    -s WASM=1 ^
    -s ALLOW_MEMORY_GROWTH=1 ^
    -s NO_EXIT_RUNTIME=1 ^
    -s EXPORT_NAME="PathfinderModule"

if %ERRORLEVEL% equ 0 (
    echo WebAssembly build successful!
    echo Output: %OUTPUT_DIR%\pathfinder.js and %OUTPUT_DIR%\pathfinder.wasm
) else (
    echo WebAssembly build failed!
    exit /b 1
)
