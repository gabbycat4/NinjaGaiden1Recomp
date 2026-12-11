#!/usr/bin/env bash
# Builds Ninja Gaiden Recompiled as an AppImage on this PC, for testing.
#
#   bash tools/release/make_appimage.sh
#
# Writes NinjaGaiden1Recomp-x86_64.AppImage in the project folder. It uses
# this system's SDL2 (not bundled), so it runs here and on systems as new as
# this one (e.g. the CachyOS plasma PC); the release workflow
# (.github/workflows/release.yml) builds the one to share, on an older Ubuntu
# with its own SDL2.
# Needs: cmake, ninja, gcc, SDL2 development files, curl, and your ROM as
# ninjagaiden.nes beside CMakeLists.txt (the build generates the game from it;
# it is never put in the AppImage).
set -euo pipefail
cd "$(dirname "$0")/../.."
build=build-appimage
app="$build/AppDir"
out=NinjaGaiden1Recomp-x86_64.AppImage

if [ -e "$out" ]; then
    echo "$out already exists; move it aside first." >&2
    exit 1
fi

cmake -S . -B "$build" -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build "$build" --parallel

rm -rf "$app"
mkdir -p "$app/usr/bin" "$app/usr/lib"
cp "$build/ng1recomp" "$app/usr/bin/"
strip "$app/usr/bin/ng1recomp"
cp -R "$build/assets" "$app/usr/bin/"
bash tools/release/collect_licenses.sh "$app/usr/share/doc/ng1recomp"
cp packaging/linux/AppRun "$app/AppRun"
chmod +x "$app/AppRun"
cp packaging/linux/ng1recomp.desktop packaging/linux/ng1recomp.png "$app/"
ln -s ng1recomp.png "$app/.DirIcon"
echo "local-$(git describe --tags --always --dirty)-$(date +%s)" > "$app/VERSION"
if find "$app" -iname '*.nes' | grep -q .; then
    echo "A ROM is in the package; stopping." >&2
    exit 1
fi

tool="$build/appimagetool"
if [ ! -x "$tool" ]; then
    curl -fsSL -o "$tool" https://github.com/AppImage/appimagetool/releases/download/continuous/appimagetool-x86_64.AppImage
    chmod +x "$tool"
fi
ARCH=x86_64 "$tool" --appimage-extract-and-run "$app" "$out"
echo "Built $out"
