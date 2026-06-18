#ifndef D3DX9MATH_H
#define D3DX9MATH_H

#include <d3d9.h>
#include <cmath>
#include <cstdlib>

struct D3DXVECTOR2 { float x, y; float& operator[](int i) { return (&x)[i]; } const float& operator[](int i) const { return (&x)[i]; } };
struct D3DXVECTOR3 {
    float x, y, z;
    float& operator[](int i) { return (&x)[i]; }
    const float& operator[](int i) const { return (&x)[i]; }
    operator float*() { return &x; }
    operator const float*() const { return &x; }
};
struct D3DXVECTOR4 { float x, y, z, w; };
struct D3DXPLANE {
    float a, b, c, d;
    float& operator[](int i) { return (&a)[i]; }
    const float& operator[](int i) const { return (&a)[i]; }
    operator float*() { return &a; }
    operator const float*() const { return &a; }
    bool operator!=(const D3DXPLANE& o) const { return a != o.a || b != o.b || c != o.c || d != o.d; }
};
struct D3DXMATRIX;
inline D3DXMATRIX* D3DXMatrixMultiply(D3DXMATRIX *pOut, const D3DXMATRIX *pA, const D3DXMATRIX *pB);

typedef struct D3DXMATRIX : public D3DMATRIX {
    D3DXMATRIX() { __builtin_memset(m, 0, sizeof(m)); }
    D3DXMATRIX(const D3DMATRIX& other) { __builtin_memcpy(m, other.m, sizeof(m)); }
    D3DXMATRIX& operator=(const D3DMATRIX& other) { __builtin_memcpy(m, other.m, sizeof(m)); return *this; }
    D3DXMATRIX& operator*=(const D3DXMATRIX& other) {
        D3DXMATRIX tmp;
        D3DXMatrixMultiply(&tmp, this, &other);
        *this = tmp;
        return *this;
    }
    D3DXMATRIX operator*(const D3DXMATRIX& other) const {
        D3DXMATRIX result = *this;
        D3DXMatrixMultiply(&result, &result, &other);
        return result;
    }
    float& operator[](int i) { return (&m[0][0])[i]; }
    const float& operator[](int i) const { return (&m[0][0])[i]; }
    float& operator()(int i, int j) { return m[i][j]; }
    const float& operator()(int i, int j) const { return m[i][j]; }
    operator const float*() const { return &m[0][0]; }
    operator float*() { return &m[0][0]; }
    bool operator!=(const D3DXMATRIX& o) const {
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                if (m[i][j] != o.m[i][j]) return true;
        return false;
    }
} D3DXMATRIX, *LPD3DXMATRIX;

inline D3DXMATRIX* D3DXMatrixIdentity(D3DXMATRIX *pOut) {
    pOut->_11 = pOut->_22 = pOut->_33 = pOut->_44 = 1.0f;
    pOut->_12 = pOut->_13 = pOut->_14 = 0;
    pOut->_21 = pOut->_23 = pOut->_24 = 0;
    pOut->_31 = pOut->_32 = pOut->_34 = 0;
    pOut->_41 = pOut->_42 = pOut->_43 = 0;
    return pOut;
}

inline D3DXMATRIX* D3DXMatrixTranspose(D3DXMATRIX *pOut, const D3DXMATRIX *pM) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            pOut->m[i][j] = pM->m[j][i];
    return pOut;
}

inline D3DXMATRIX* D3DXMatrixMultiply(D3DXMATRIX *pOut, const D3DXMATRIX *pA, const D3DXMATRIX *pB) {
    D3DXMATRIX tmp;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) {
            tmp.m[i][j] = 0;
            for (int k = 0; k < 4; k++)
                tmp.m[i][j] += pA->m[i][k] * pB->m[k][j];
        }
    *pOut = tmp;
    return pOut;
}

inline D3DXMATRIX* D3DXMatrixInverse(D3DXMATRIX *pOut, float *pDeterminant, const D3DXMATRIX *pM) {
    __builtin_memcpy(pOut, pM, sizeof(*pOut));
    return pOut;
}

inline const char* D3DXGetPixelShaderProfile(IDirect3DDevice9*) { return "ps_3_0"; }

inline D3DXVECTOR3* D3DXVec3Subtract(D3DXVECTOR3 *pOut, const D3DXVECTOR3 *pV1, const D3DXVECTOR3 *pV2) {
    pOut->x = pV1->x - pV2->x;
    pOut->y = pV1->y - pV2->y;
    pOut->z = pV1->z - pV2->z;
    return pOut;
}

inline D3DXVECTOR3* D3DXVec3Cross(D3DXVECTOR3 *pOut, const D3DXVECTOR3 *pV1, const D3DXVECTOR3 *pV2) {
    pOut->x = pV1->y * pV2->z - pV1->z * pV2->y;
    pOut->y = pV1->z * pV2->x - pV1->x * pV2->z;
    pOut->z = pV1->x * pV2->y - pV1->y * pV2->x;
    return pOut;
}

inline float D3DXVec3Dot(const D3DXVECTOR3 *pV1, const D3DXVECTOR3 *pV2) {
    return pV1->x * pV2->x + pV1->y * pV2->y + pV1->z * pV2->z;
}

inline D3DXVECTOR3* D3DXVec3TransformCoord(D3DXVECTOR3 *pOut, const D3DXVECTOR3 *pV, const D3DXMATRIX *pM) {
    float w = pV->x * pM->_14 + pV->y * pM->_24 + pV->z * pM->_34 + pM->_44;
    if (w != 0.0f) {
        pOut->x = (pV->x * pM->_11 + pV->y * pM->_21 + pV->z * pM->_31 + pM->_41) / w;
        pOut->y = (pV->x * pM->_12 + pV->y * pM->_22 + pV->z * pM->_32 + pM->_42) / w;
        pOut->z = (pV->x * pM->_13 + pV->y * pM->_23 + pV->z * pM->_33 + pM->_43) / w;
    }
    return pOut;
}

inline D3DXVECTOR4* D3DXVec4Transform(D3DXVECTOR4 *pOut, const D3DXVECTOR4 *pV, const D3DXMATRIX *pM) {
    pOut->x = pV->x * pM->_11 + pV->y * pM->_21 + pV->z * pM->_31 + pV->w * pM->_41;
    pOut->y = pV->x * pM->_12 + pV->y * pM->_22 + pV->z * pM->_32 + pV->w * pM->_42;
    pOut->z = pV->x * pM->_13 + pV->y * pM->_23 + pV->z * pM->_33 + pV->w * pM->_43;
    pOut->w = pV->x * pM->_14 + pV->y * pM->_24 + pV->z * pM->_34 + pV->w * pM->_44;
    return pOut;
}

inline D3DXPLANE* D3DXPlaneNormalize(D3DXPLANE *pOut, const D3DXPLANE *pP) {
    float len = pP->a * pP->a + pP->b * pP->b + pP->c * pP->c;
    if (len > 0) { float inv = 1.0f / __builtin_sqrtf(len); pOut->a = pP->a * inv; pOut->b = pP->b * inv; pOut->c = pP->c * inv; pOut->d = pP->d * inv; }
    else *pOut = *pP;
    return pOut;
}

inline D3DXVECTOR4* D3DXVec4Normalize(D3DXVECTOR4 *pOut, const D3DXVECTOR4 *pV) {
    float len = pV->x * pV->x + pV->y * pV->y + pV->z * pV->z + pV->w * pV->w;
    if (len > 0) { float inv = 1.0f / __builtin_sqrtf(len); pOut->x = pV->x * inv; pOut->y = pV->y * inv; pOut->z = pV->z * inv; pOut->w = pV->w * inv; }
    else *pOut = *pV;
    return pOut;
}

inline D3DXMATRIX* D3DXMatrixTranslation(D3DXMATRIX *pOut, float x, float y, float z) {
    D3DXMatrixIdentity(pOut);
    pOut->_41 = x;
    pOut->_42 = y;
    pOut->_43 = z;
    return pOut;
}

#endif // D3DX9MATH_H
