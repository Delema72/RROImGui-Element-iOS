#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
revision=5dfc8546954ce3b3198132ab13fddb89ee92cdd7
mkdir -p vendor build/dobby
if [ ! -d vendor/dobby/.git ]; then
  git clone https://github.com/jmpews/Dobby.git vendor/dobby
fi
git -C vendor/dobby checkout --detach "$revision"
git -C vendor/dobby submodule update --init --recursive
for arch in arm64 arm64e; do
  cmake -S vendor/dobby -B "build/dobby-$arch" \
    -DCMAKE_POLICY_VERSION_MINIMUM=3.5 \
    -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_SYSTEM_PROCESSOR="$arch" \
    -DCMAKE_OSX_ARCHITECTURES="$arch" -DCMAKE_OSX_SYSROOT=iphoneos \
    -DCMAKE_OSX_DEPLOYMENT_TARGET=15.0 -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_TRY_COMPILE_TARGET_TYPE=STATIC_LIBRARY \
    -DDOBBY_DEBUG=ON -DDOBBY_BUILD_EXAMPLE=OFF -DDOBBY_BUILD_TEST=OFF
  cmake --build "build/dobby-$arch" --target dobby_static --parallel 2
done
xcrun lipo -create build/dobby-arm64/libdobby.a build/dobby-arm64e/libdobby.a -output build/dobby/libdobby.a
xcrun lipo -info build/dobby/libdobby.a
