#!/bin/bash

# Build script for WebAssembly using Emscripten
OUTPUT_DIR="wasm"
mkdir -p $OUTPUT_DIR

# Compile C++ sources to WASM
emcripten=$(which emcc)
if [ -z "$emcripten" ]; then
    echo "Emscripten (emcc) not found. Please install Emscripten SDK."
    exit 1
fi

echo "Building WebAssembly module..."

emcc \
    -O2 \
    -std=c++11 \
    src/pathfinder.cpp \
    src/bindings.cpp \
    -o $OUTPUT_DIR/pathfinder.js \
    --bind \
    -s WASM=1 \
    -s ALLOW_MEMORY_GROWTH=1 \
    -s NO_EXIT_RUNTIME=1 \
    -s EXPORT_NAME="PathfinderModule"

if [ $? -eq 0 ]; then
    echo "WebAssembly build successful!"
    echo "Output: $OUTPUT_DIR/pathfinder.js and $OUTPUT_DIR/pathfinder.wasm"
else
    echo "WebAssembly build failed!"
    exit 1
fi
