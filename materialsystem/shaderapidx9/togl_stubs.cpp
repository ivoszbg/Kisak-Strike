// Stub implementations for ToGL functions used when USE_DXVK is active.
// Minimal stubs for ToGL init functions. The actual D3D9 calls go through
// the standard D3D9 interface provided by DXVK.

typedef void *(*CreateInterfaceFn)(const char *, int *);

extern "C" {
    void *ToGLConnectLibraries(CreateInterfaceFn) { return 0; }
    void  ToGLDisconnectLibraries() {}
    void *GetOpenGLEntryPoints(void *) { return 0; }
    void  ClearOpenGLEntryPoints() {}
}

int GetVidMemBytes( void ) { return 512 * 1024 * 1024; } // 512 MB stub
