#!/bin/bash
# DXVK-Native integration test suite for Kisak-Strike
# Run with: bash test_dxvk.sh
# Requires a display (X11 or Wayland) and Vulkan-capable GPU

set -e

GAMEROOT="$(cd "$(dirname "$0")"/../game && pwd)"
BUILDIR="$(cd "$(dirname "$0")/cmake-build" && pwd)"
SRCDIR="$(dirname "$0")"
PASS=0
FAIL=0

pass() { PASS=$((PASS+1)); echo "  ✅ $1"; }
fail() { FAIL=$((FAIL+1)); echo "  ❌ $1"; }

echo "=== DXVK-Native Integration Test Suite ==="
echo "Source dir: $SRCDIR"
echo "Build dir:  $BUILDIR"
echo "Game dir:   $GAMEROOT"
echo ""

# ----- Step 1: Build verification -----
echo "--- Step 1: Build verification ---"

if [ -f "$BUILDIR/CMakeCache.txt" ]; then
    DXVK=$(grep "^USE_DXVK:" "$BUILDIR/CMakeCache.txt" 2>/dev/null | cut -d= -f2)
    if [ "$DXVK" = "ON" ]; then
        pass "USE_DXVK=ON in CMakeCache"
    else
        fail "USE_DXVK=OFF or missing — rebuild with -DUSE_DXVK=ON"
        echo "  Run: cmake .. -DUSE_DXVK=ON -DUSE_ROCKETUI=ON"
        exit 1
    fi
else
    fail "No CMakeCache found — run cmake first"
    exit 1
fi

# Check key binaries exist
for lib in shaderapidx9_client.so engine_client.so launcher_client.so; do
    if [ -f "$GAMEROOT/bin/linux64/$lib" ]; then
        pass "$lib found"
    else
        fail "$lib missing — rebuild"
    fi
done

# Check DXVK library
if [ -f "$SRCDIR/thirdparty/dxvk/lib/linux64/libdxvk_d3d9.so" ]; then
    pass "DXVK library vendored"
else
    fail "DXVK library missing from thirdparty/dxvk/"
fi

# Check DXVK soname symlink
if [ -L "$GAMEROOT/bin/linux64/libdxvk_d3d9.so.0" ]; then
    pass "DXVK soname symlink OK"
else
    fail "Missing libdxvk_d3d9.so.0 symlink in game/bin/linux64/"
    echo "  Run: ln -sf libdxvk_d3d9.so $GAMEROOT/bin/linux64/libdxvk_d3d9.so.0"
fi

# Check no togl libraries remain
if [ ! -f "$GAMEROOT/bin/linux64/libtogl_client.so" ] && [ ! -f "$GAMEROOT/bin/libtogl_client.so" ]; then
    pass "No stale togl libraries"
else
    fail "Stale togl library found — remove it"
fi

# Check for undefined symbols in key DLLs
echo ""
echo "--- Step 2: Symbol verification ---"
for lib in shaderapidx9_client engine_client launcher_client; do
    # Only check for ToGL/GL-specific symbols that indicate DX_TO_GL_ABSTRACTION was compiled in
    UNDEF=$(nm -D "$GAMEROOT/bin/linux64/${lib}.so" 2>/dev/null | grep " U " | grep -iE "glxew|cgGL|ssgInit|togl|ToGLConnect|ToGLDisconnect|Four_Zeros" | grep -ivE "libvstdlib|vstdlib" | head -5)
    if [ -z "$UNDEF" ]; then
        pass "$lib.so: no ToGL/GL symbols"
    else
        fail "$lib.so has GL symbols: $UNDEF"
    fi
done

# Check runtime dependencies
echo ""
echo "--- Step 3: Runtime dependency check ---"
cd "$GAMEROOT"
export LD_LIBRARY_PATH="$GAMEROOT/bin/linux64:$GAMEROOT/bin"

for lib in shaderapidx9_client.so engine_client.so launcher_client.so; do
    MISSING=$(ldd "$GAMEROOT/bin/linux64/$lib" 2>/dev/null | grep "not found" | head -5)
    if [ -z "$MISSING" ]; then
        pass "$lib: all deps resolved"
    else
        fail "$lib: missing deps: $MISSING"
    fi
done

# Check Vulkan loader
echo ""
echo "--- Step 4: Vulkan environment check ---"
if ldconfig -p 2>/dev/null | grep -q libvulkan.so.1; then
    pass "Vulkan loader (libvulkan.so.1) available"
else
    fail "Vulkan loader not found — install vulkan-loader"
fi

if command -v vulkaninfo &>/dev/null; then
    vulkaninfo --summary 2>/dev/null | grep -E "GPU id|deviceName|Vulkan" | head -5
fi

if [ -n "$DISPLAY" ] || [ -n "$WAYLAND_DISPLAY" ]; then
    pass "Display server available"
else
    echo "  ⚠️  No display detected — skipping window/rendering tests"
fi

# Check DXVK WSI driver
echo ""
echo "--- Step 5: DXVK configuration check ---"
if [ -f "$GAMEROOT/csgo_dxvk.sh" ]; then
    pass "csgo_dxvk.sh launch script exists"
    grep -q "DXVK_WSI_DRIVER=SDL2" "$GAMEROOT/csgo_dxvk.sh" && pass "  DXVK_WSI_DRIVER=SDL2 set" || fail "  DXVK_WSI_DRIVER=SDL2 missing"
    grep -q "DXVK_STATE_CACHE=1" "$GAMEROOT/csgo_dxvk.sh" && pass "  DXVK_STATE_CACHE=1 set" || fail "  DXVK_STATE_CACHE=1 missing"
else
    fail "csgo_dxvk.sh not found"
fi

# ----- Summary -----
echo ""
echo "=== Results: $PASS passed, $FAIL failed ==="
if [ $FAIL -gt 0 ]; then
    echo "Fix the issues above before running the game."
    exit 1
else
    echo "All checks passed! Ready for rendering test."
    echo ""
    echo "To run the game:"
    echo "  cd $GAMEROOT"
    echo "  ./csgo_dxvk.sh -console -windowed +map de_dust2"
    echo ""
    echo "Watch DXVK logs for:"
    echo "  'D3D9DeviceEx::ResetSwapChain' → swapchain created OK"
    echo "  'CreateShaderModule' → shaders compiling"
    echo "  Any 'err:' messages indicate problems"
fi
