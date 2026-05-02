# WASM Pathfinder - Quick Start Guide

## One-Time Setup

### 1. Install Emscripten (requires ~500MB)

**Windows (PowerShell Admin):**
```powershell
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
.\emsdk install latest
.\emsdk activate latest
.\emsdk_env.bat
```

**macOS/Linux:**
```bash
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
./emsdk install latest
./emsdk activate latest
source ./emsdk_env.sh
```

### 2. Install Project Dependencies
```bash
cd wasm-pathfinder
npm install
```

## Every Time You Want to Build

### Build WebAssembly Module
```bash
cd cpp
# Windows:
.\build.bat
# macOS/Linux:
./build.sh
```

Output files:
- `cpp/wasm/pathfinder.js`
- `cpp/wasm/pathfinder.wasm`

### Copy to Public Directory (Optional)
```bash
cp cpp/wasm/pathfinder.* public/
```

**Note:** The app will try to load from `cpp/wasm/` first, then `public/`.

## Run Development Server
```bash
# From wasm-pathfinder directory
npm run dev
```

Opens at: http://localhost:3000

## Make Production Build
```bash
npm run build
npm run preview
```

## Troubleshooting

**"emcc not found"**
- Ensure Emscripten emsdk is activated in your terminal
- On Windows: Run `emsdk_env.bat` before building
- On Unix: Source `emsdk_env.sh` before building

**"Module not found" error in app**
- Verify `cpp/wasm/pathfinder.js` exists
- Check browser console (F12) for specific errors
- The app has a fallback demo mode if WASM unavailable

**Build hangs or crashes**
- Increase Node.js memory: `set NODE_OPTIONS=--max-old-space-size=4096`
- Clear cache: `rm -rf cpp/wasm` and rebuild

## Project Structure Quick Reference

```
wasm-pathfinder/
├── cpp/                    ← C++ A* algorithm
│   ├── src/               ← Algorithm implementation
│   ├── build.bat/sh       ← Build scripts
│   └── wasm/              ← Generated WASM files
├── src/                    ← React frontend
│   ├── components/        ← UI components
│   └── App.jsx            ← Main logic
└── package.json           ← npm dependencies
```

## Useful npm Commands

```bash
npm run dev          # Development server
npm run build        # Production build
npm run preview      # Preview production build
npm run build:wasm   # Build WASM only (custom script)
```

## Next Steps

1. ✅ Install Emscripten
2. ✅ Build WASM module
3. ✅ Run `npm run dev`
4. ✅ Play with the pathfinder!

Happy coding! 🚀
