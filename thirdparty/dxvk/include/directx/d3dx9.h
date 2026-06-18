// Minimal D3DX9 compatibility layer for DXVK-native builds.
// Fills the gap between DXVK (D3D9 core) and the game's expectations (D3DX9 math).
#ifndef D3DX9_H
#define D3DX9_H

#include <d3d9.h>
#include <d3dx9math.h>
#include <cmath>
#include <cfloat>

#ifndef RGB
#define RGB(r,g,b) ((uint32_t)(((uint8_t)(r)|((uint16_t)((uint8_t)(g))<<8))|(((uint32_t)(uint8_t)(b))<<16)))
#endif

#ifndef D3DSAMP_SHADOWFILTER
#define D3DSAMP_SHADOWFILTER ((D3DSAMPLERSTATETYPE)13)
#endif

#ifndef D3DXSHADER_AVOID_FLOW_CONTROL
#define D3DXSHADER_AVOID_FLOW_CONTROL (1 << 10)
#endif

struct ID3DXBuffer {
    void* m_data;
    DWORD m_size;
    void* GetBufferPointer() { return m_data; }
    DWORD GetBufferSize() { return m_size; }
    ULONG AddRef() { return 1; }
    ULONG Release() { delete this; return 0; }
    HRESULT QueryInterface(REFIID, void**) { return S_OK; }
};

typedef ID3DXBuffer* LPD3DXBUFFER;

inline HRESULT D3DXCompileShader(
    LPCSTR pSrcData,
    UINT srcDataLen,
    const void* pDefines,
    void* pInclude,
    LPCSTR pFunctionName,
    LPCSTR pProfile,
    DWORD flags,
    ID3DXBuffer** ppCompiledShader,
    ID3DXBuffer** ppErrorMessages,
    void* pConstantTable
) {
    *ppCompiledShader = new ID3DXBuffer();
    return S_OK;
}
#include <cfloat>

// ======== ID3DXMatrixStack ========
struct ID3DXMatrixStack {
    int m_ref;
    int m_depth;
    D3DXMATRIX m_stack[32];
    
    ID3DXMatrixStack() : m_ref(1), m_depth(0) {
        D3DXMatrixIdentity(&m_stack[0]);
    }
    int Release() { 
        int r = --m_ref; 
        if (r <= 0) delete this; 
        return r; 
    }
    int AddRef() { return ++m_ref; }
    HRESULT Create() { return D3D_OK; }
    
    D3DXMATRIX* GetTop() { return &m_stack[m_depth]; }
    void Push() { 
        if (m_depth < 31) { 
            m_stack[m_depth+1] = m_stack[m_depth]; 
            m_depth++; 
        } 
    }
    void Pop() { if (m_depth > 0) m_depth--; }
    void LoadIdentity() { D3DXMatrixIdentity(&m_stack[m_depth]); }
    void LoadMatrix(const D3DXMATRIX* pM) { m_stack[m_depth] = *pM; }
    void MultMatrix(const D3DXMATRIX* pM) { 
        D3DXMatrixMultiply(&m_stack[m_depth], &m_stack[m_depth], pM); 
    }
    void MultMatrixLocal(const D3DXMATRIX* pM) {
        D3DXMatrixMultiply(&m_stack[m_depth], pM, &m_stack[m_depth]);
    }
    void RotateAxis(const D3DXVECTOR3* pV, float angle) { }
    void RotateAxisLocal(const D3DXVECTOR3* pV, float angle) { }
    void RotateYawPitchRoll(float yaw, float pitch, float roll) { }
    void Scale(float x, float y, float z) { }
    void ScaleLocal(float x, float y, float z) { }
    void Translate(float x, float y, float z) { }
    void TranslateLocal(float x, float y, float z) { }
};

typedef ID3DXMatrixStack* LPD3DXMATRIXSTACK;

inline HRESULT D3DXCreateMatrixStack(DWORD flags, ID3DXMatrixStack** ppStack) {
    *ppStack = new ID3DXMatrixStack();
    return (*ppStack) ? D3D_OK : E_OUTOFMEMORY;
}

// ======== Math Functions (not in d3dx9math.h) ========
inline D3DXMATRIX* D3DXMatrixOrthoOffCenterRH(D3DXMATRIX *pOut, float l, float r, float b, float t, float zn, float zf) {
    __builtin_memset(pOut, 0, sizeof(*pOut));
    pOut->_11 = 2.0f / (r - l);
    pOut->_22 = 2.0f / (t - b);
    pOut->_33 = 1.0f / (zn - zf);
    pOut->_41 = (l + r) / (l - r);
    pOut->_42 = (t + b) / (b - t);
    pOut->_43 = zn / (zn - zf);
    pOut->_44 = 1.0f;
    return pOut;
}

inline D3DXMATRIX* D3DXMatrixPerspectiveRH(D3DXMATRIX *pOut, float w, float h, float zn, float zf) {
    __builtin_memset(pOut, 0, sizeof(*pOut));
    pOut->_11 = 2.0f * zn / w;
    pOut->_22 = 2.0f * zn / h;
    pOut->_33 = zf / (zn - zf);
    pOut->_34 = -1.0f;
    pOut->_43 = zn * zf / (zn - zf);
    return pOut;
}

inline D3DXMATRIX* D3DXMatrixPerspectiveOffCenterRH(D3DXMATRIX *pOut, float l, float r, float b, float t, float zn, float zf) {
    __builtin_memset(pOut, 0, sizeof(*pOut));
    pOut->_11 = 2.0f * zn / (r - l);
    pOut->_22 = 2.0f * zn / (t - b);
    pOut->_31 = (l + r) / (r - l);
    pOut->_32 = (t + b) / (t - b);
    pOut->_33 = zf / (zn - zf);
    pOut->_34 = -1.0f;
    pOut->_43 = zn * zf / (zn - zf);
    return pOut;
}

// ======== D3DXPLANE ========
inline D3DXPLANE* D3DXPlaneTransform(D3DXPLANE *pOut, const D3DXPLANE *pP, const D3DXMATRIX *pM) {
    D3DXPLANE tmp;
    tmp.a = pP->a * pM->_11 + pP->b * pM->_21 + pP->c * pM->_31 + pP->d * pM->_41;
    tmp.b = pP->a * pM->_12 + pP->b * pM->_22 + pP->c * pM->_32 + pP->d * pM->_42;
    tmp.c = pP->a * pM->_13 + pP->b * pM->_23 + pP->c * pM->_33 + pP->d * pM->_43;
    tmp.d = pP->a * pM->_14 + pP->b * pM->_24 + pP->c * pM->_34 + pP->d * pM->_44;
    *pOut = tmp;
    return pOut;
}

#endif // D3DX9_H
