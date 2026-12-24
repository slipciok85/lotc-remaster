#!/bin/sh
# Builds both packages into dist/. Needs SDL2=.../x86_64-w64-mingw32 for the Windows one; SDL2_STATIC=<prefix of a static SDL2> makes the Linux one self-contained.
set -e
cd "$(dirname "$0")/.."; python3 tools/pack-plus.py "${PLUS_DIR:-assets/plus}"; rm -rf dist; mkdir -p dist/licenses
cp third_party/*-OFL.txt third_party/Real-ESRGAN-LICENSE.txt dist/licenses/; cp third_party/minimp3-LICENSE.txt dist/licenses/; sed -n '1,60p' third_party/pl_mpeg.h > dist/licenses/pl_mpeg.txt; printf 'SDL2: zlib licence, https://www.libsdl.org\nstb: public domain, https://github.com/nothings/stb\n' > dist/licenses/other.txt
if [ -n "$SDL2" ]; then tools/build-windows.sh; d=dist/LotC-Remaster-Windows; mkdir -p $d; cp build-win/lotc-remaster.exe assets/menu.dat assets/hd.dat assets/plus.dat README.md $d/; cp -r dist/licenses $d/; (cd dist && zip -qr LotC-Remaster-Windows.zip LotC-Remaster-Windows); fi
B=build-pkg; if [ -n "$SDL2_STATIC" ]; then P="-DPORTABLE=ON -DCMAKE_PREFIX_PATH=$SDL2_STATIC -DSDL2_DIR=$SDL2_STATIC/lib/cmake/SDL2"; fi; cmake -S . -B $B -DCMAKE_BUILD_TYPE=Release $P > /dev/null; cmake --build $B -j2 > /dev/null; d=dist/LotC-Remaster-Linux; mkdir -p $d; cp $B/lotc-remaster assets/menu.dat assets/hd.dat assets/plus.dat README.md $d/; strip $d/lotc-remaster; python3 -c "import sys,re;p=sys.argv[1];b=open(p,'rb').read();b=re.sub(rb'/home/[a-z]+/dl/',lambda m:b'/'+b'x'*(len(m[0])-2)+b'/',b);open(p,'wb').write(b)" $d/lotc-remaster; cp -r dist/licenses $d/; tar -C dist -czf dist/LotC-Remaster-Linux.tar.gz LotC-Remaster-Linux
rm -rf dist/licenses; ls -la dist
