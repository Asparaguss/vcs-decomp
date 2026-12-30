#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
test ! -e src && test ! -e build || exit 1
tar -xzf source.tar.gz
python3 -m zipfile -e assets.zip src/assets
cmake -S src -B build -G Ninja -DHEADLESS=ON -DHEADLESS_CROSS=ON -DUSE_FFMPEG=OFF -DUSE_DISCORD=OFF -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS_RELEASE="-O2 -DNDEBUG -DGLEW_NO_GLU" -DCMAKE_C_FLAGS_RELEASE="-O2 -DNDEBUG -DGLEW_NO_GLU" -DUSE_SYSTEM_ZSTD=OFF -DUSE_SYSTEM_LIBZIP=OFF
cmake --build build --target PPSSPPHeadless --parallel 3
