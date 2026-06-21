#ifndef DXABSTRACT_TYPES_H
#define DXABSTRACT_TYPES_H

#pragma once

#include "tier0/basetypes.h"
#include "tier0/platform.h"
#include "tier0/dbg.h"
#include "tier1/utlvector.h"

#define TOGL_INTERFACE
#define TOGL_OVERLOAD
#define TOGL_CLASS
#define TOGL_GLOBAL
#define TOGLMETHODCALLTYPE
#define DXABSTRACT_BREAK_ON_ERROR() DebuggerBreak()

#define D3DXINLINE inline

#define D3D_OK	S_OK

#define D3DXSHADER_DEBUG                    (1 << 0)
#define D3DXSHADER_AVOID_FLOW_CONTROL       (1 << 9)

struct D3DXVECTOR2
{
	float x, y;
	operator FLOAT* ();
	operator CONST FLOAT* () const;
};

struct D3DXVECTOR3
{
	float x, y, z;
	D3DXVECTOR3() {}
	D3DXVECTOR3( float a, float b, float c );
	operator FLOAT* ();
	operator CONST FLOAT* () const;
};

struct D3DXVECTOR4
{
	float x, y, z, w;
	D3DXVECTOR4() {}
	D3DXVECTOR4( float a, float b, float c, float d );
};

class TOGL_CLASS D3DXMATRIX : public D3DMATRIX
{
public:
	D3DXMATRIX() {};
	D3DXMATRIX(CONST D3DXMATRIX& src) { V_memcpy(this, &src, sizeof(src)); }
	D3DXMATRIX(CONST float* pf) { V_memcpy(this, pf, sizeof(*this)); }
	D3DXMATRIX(CONST D3DMATRIX& src) { V_memcpy(this, &src, sizeof(src)); }

	float& operator()( int row, int column );
	const float& operator()( int row, int column ) const;
	D3DXMATRIX operator*( const D3DXMATRIX &o ) const;
	operator FLOAT* ();
	bool operator != ( CONST D3DXMATRIX& src ) const;
};

typedef struct TOGL_CLASS D3DXPLANE
{
	float a, b, c, d;

	float& operator[]( int i );
	bool operator==( const D3DXPLANE &o );
	bool operator!=( const D3DXPLANE &o );
	operator float*();
	operator const float*() const;
} D3DXPLANE;

struct TOGL_CLASS ID3DXMatrixStack
{
	int	m_refcount[2];
	bool m_mark;

	CUtlVector<D3DMATRIX>	m_stack;
	int						m_stackTop;

	ID3DXMatrixStack();
	HRESULT	Create();
	D3DXMATRIX* GetTop();
	void Push();
	void Pop();
	void LoadIdentity();
	void LoadMatrix( const D3DXMATRIX *pMat );
	void MultMatrix( const D3DXMATRIX *pMat );
	void MultMatrixLocal( const D3DXMATRIX *pMat );
	HRESULT ScaleLocal(FLOAT x, FLOAT y, FLOAT z);
	HRESULT RotateAxisLocal(CONST D3DXVECTOR3* pV, FLOAT Angle);
	HRESULT TranslateLocal(FLOAT x, FLOAT y, FLOAT z);
	void AddRef( int which=0, char *comment = NULL );
	ULONG Release( int which=0, char *comment = NULL );
};

typedef ID3DXMatrixStack* LPD3DXMATRIXSTACK;

#endif // DXABSTRACT_TYPES_H
