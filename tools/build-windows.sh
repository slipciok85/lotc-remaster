#!/bin/sh
# Cross-compiles a single static lotc-remaster.exe. SDL2 = path of the SDL2 MinGW development package (x86_64-w64-mingw32).
set -e
: "${SDL2:?set SDL2 to .../SDL2-x.y.z/x86_64-w64-mingw32}"
cd "$(dirname "$0")/.."; mkdir -p build-win
# A changed header changes the layout of shared structures: everything is compiled again then.
if [ -n "$(find src third_party \( -name "*.h" -o -name "*.inl" \) -newer build-win/.headers 2>/dev/null)" ] || [ ! -e build-win/.headers ]; then rm -f build-win/*.o; touch build-win/.headers; fi
for f in src/*.cpp; do o=build-win/$(basename "$f" .cpp).o; [ "$o" -nt "$f" ] || x86_64-w64-mingw32-g++-posix -std=c++17 -O2 -w -I"$SDL2/include" -I"$SDL2/include/SDL2" -c "$f" -o "$o"; done
x86_64-w64-mingw32-g++-posix -static -mwindows -s build-win/*.o -o build-win/lotc-remaster.exe -L"$SDL2/lib" -lmingw32 -lSDL2main -lSDL2 -lopengl32 -lm -ldinput8 -ldxguid -ldxerr8 -luser32 -lgdi32 -lwinmm -limm32 -lole32 -loleaut32 -lshell32 -lsetupapi -lversion -luuid
