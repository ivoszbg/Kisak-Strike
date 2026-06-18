#ifdef USE_DXVK
#include <SDL2/SDL.h>
#include "togl/rendermechanism.h"

static bool g_bDxvkWindowTestDone = false;

void DxvkWindowTest(void *hwnd)
{
    if (g_bDxvkWindowTestDone) return;
    g_bDxvkWindowTestDone = true;

    fprintf(stderr, "DX_TEST: starting DxvkWindowTest with hwnd=%p\n", hwnd);
    fflush(stderr);

    IDirect3D9 *d3d = Direct3DCreate9(D3D_SDK_VERSION);
    if (!d3d) { fprintf(stderr, "DX_TEST: D3DCreate9 FAILED\n"); return; }
    fprintf(stderr, "DX_TEST: D3DCreate9 OK\n");

    D3DPRESENT_PARAMETERS pp;
    memset(&pp, 0, sizeof(pp));
    pp.Windowed = TRUE;
    pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    pp.BackBufferFormat = D3DFMT_X8R8G8B8;
    pp.BackBufferCount = 1;
    pp.hDeviceWindow = (HWND)hwnd;

    fprintf(stderr, "DX_TEST: calling CreateDevice\n");
    fflush(stderr);
    
    IDirect3DDevice9 *dev = NULL;
    HRESULT hr = d3d->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, (HWND)hwnd,
        D3DCREATE_HARDWARE_VERTEXPROCESSING, &pp, &dev);

    if (FAILED(hr) || !dev) {
        fprintf(stderr, "DX_TEST: CreateDevice FAILED 0x%x\n", hr);
        d3d->Release();
        return;
    }
    fprintf(stderr, "DX_TEST: CreateDevice OK, rendering red...\n");

    for (int i = 0; i < 10; i++) {
        dev->BeginScene();
        dev->Clear(0, NULL, D3DCLEAR_TARGET, D3DCOLOR_XRGB(255,0,0), 1.0f, 0);
        dev->EndScene();
        hr = dev->Present(NULL, NULL, NULL, NULL);
        fprintf(stderr, "DX_TEST: frame %d Present=0x%x\n", i, hr);
        fflush(stderr);
        SDL_Delay(33);
    }

    dev->Release();
    d3d->Release();
    fprintf(stderr, "DX_TEST: done\n");
}
#endif
