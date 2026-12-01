#!/bin/bash
# Build DirectXShaderCompiler (DXC) for macOS arm64 from source and drop the
# two files the port needs into XenosRecomp's dxc-bin:
#   <dxc-bin>/bin/arm64/dxc-macos            (the dxc command-line tool)
#   <dxc-bin>/lib/arm64/libdxcompiler.dylib  (linked by XenosRecomp)
#
# The prebuilt DXC releases are Windows/Linux only, and the Vulkan SDK's
# macOS installer is an .app bundle — so building from source is the only
# route on macOS. Only the dxc + dxcompiler targets are built (not the whole
# LLVM tree's default target). ~25-40 min on a GitHub Mac runner; the CI
# workflow caches the two outputs, so this runs once per DXC version.
#
# Usage: tools/build_dxc_macos_arm64.sh [dxc-version] [dxc-bin-dir]
#   dxc-version defaults to v1.9.2609. (v1.7.2403, the old default in
#   dxc-bin/build-macos.sh, has no such tag; v1.8.2405 sets CMP0051 OLD,
#   which CMake 4.x no longer supports — v1.9.2609 dropped that block.)
set -euo pipefail

VERSION="${1:-v1.9.2609}"
DXC_BIN_DIR="${2:-$(dirname "$0")/../app/thirdparty/reblue-XenosRecomp/thirdparty/dxc-bin}"
DXC_BIN_DIR="$(cd "$DXC_BIN_DIR" && pwd)"

if [ -x "$DXC_BIN_DIR/bin/arm64/dxc-macos" ] && [ -f "$DXC_BIN_DIR/lib/arm64/libdxcompiler.dylib" ]; then
  echo "DXC already present in $DXC_BIN_DIR — skipping build."
  "$DXC_BIN_DIR/bin/arm64/dxc-macos" --version | head -n 2
  exit 0
fi

WORK="$(mktemp -d)"
trap 'rm -rf "$WORK"' EXIT
echo "Building DirectXShaderCompiler $VERSION (arm64) in $WORK ..."

git clone --depth 1 -b "$VERSION" https://github.com/microsoft/DirectXShaderCompiler.git "$WORK/DirectXShaderCompiler"
cd "$WORK/DirectXShaderCompiler"
git submodule update --init

cmake -B "$WORK/build" -GNinja \
  -C./cmake/caches/PredefinedParams.cmake \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=arm64 \
  -DCMAKE_POLICY_VERSION_MINIMUM=3.5 \
  -DSPIRV_BUILD_TESTS=OFF
ninja -C "$WORK/build" dxc dxcompiler

mkdir -p "$DXC_BIN_DIR/bin/arm64" "$DXC_BIN_DIR/lib/arm64"
cp "$WORK/build/bin/dxc" "$DXC_BIN_DIR/bin/arm64/dxc-macos"
cp "$WORK/build/lib/libdxcompiler.dylib" "$DXC_BIN_DIR/lib/arm64/libdxcompiler.dylib"
chmod +x "$DXC_BIN_DIR/bin/arm64/dxc-macos"

# Make the dylib portable (same fix as dxc-bin/build-macos.sh).
install_name_tool -change "@rpath/zlib.net/v1.3.1/lib/libz.1.3.1.dylib" "/usr/lib/libz.1.dylib" "$DXC_BIN_DIR/bin/arm64/dxc-macos" || true
install_name_tool -change "@rpath/zlib.net/v1.3.1/lib/libz.1.3.1.dylib" "/usr/lib/libz.1.dylib" "$DXC_BIN_DIR/lib/arm64/libdxcompiler.dylib" || true

echo "DXC built:"
"$DXC_BIN_DIR/bin/arm64/dxc-macos" --version | head -n 2
ls -lh "$DXC_BIN_DIR/bin/arm64/dxc-macos" "$DXC_BIN_DIR/lib/arm64/libdxcompiler.dylib"
