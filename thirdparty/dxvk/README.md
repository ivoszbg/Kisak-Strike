# DXVK-Native for Kisak-Strike

## Build
```bash
# Build DXVK from source (requires Meson + glslangValidator)
cd /tmp
git clone --branch v2.7.1 https://github.com/doitsujin/dxvk.git
cd dxvk
git submodule update --init
meson setup build --buildtype=release \
    -Denable_d3d9=true -Denable_d3d10=false \
    -Denable_d3d11=false -Denable_dxgi=false \
    -Dnative_sdl2=enabled -Dnative_glfw=disabled
ninja -C build src/d3d9/libdxvk_d3d9.so.0.20701
cp build/src/d3d9/libdxvk_d3d9.so.0.20701 \
    Kisak-Strike/thirdparty/dxvk/lib/linux64/libdxvk_d3d9.so
```

## Runtime requirements
- `libvulkan.so.1` (Vulkan loader)
- `libSDL2-2.0.so.0` (SDL2)
- Vulkan-capable GPU with up-to-date drivers

## Environment variables (required)
```bash
export DXVK_WSI_DRIVER=SDL2
export LD_LIBRARY_PATH="$PWD/bin/linux64:$PWD/bin"
```

## DXVK_STATE_CACHE
DXVK automatically creates a state cache file alongside the executable.
To enable: Set `DXVK_STATE_CACHE=1` before running.
The cache is stored at:
  `csgo_linux64.dxvk-cache`
On subsequent runs DXVK will skip pipeline compilation for already-cached
states, reducing stutter.

## shaderapidx9 build notes
- `dxabstract.cpp`, `dx9asmtogl.cpp`, `dx9asmtogl2.cpp` are excluded when
  USE_DXVK=ON (they are ToGL-specific).
- `libtogl_client` is not linked.
- `GetOpenGLEntryPoints` is skipped (it would crash on Wayland without X11).
- `DX_TO_GL_ABSTRACTION` is not defined.
- `USE_DXVK` is defined globally for all targets.
