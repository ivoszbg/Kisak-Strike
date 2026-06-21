//================ Copyright (c) 1996-2009 Valve Corporation. All Rights Reserved. =================
//
//
//
//==================================================================================================
#ifndef WINUTILS_H
#define WINUTILS_H

#include "tier0/platform.h"
#include <d3d9.h>

#if !defined(_WIN32)

	void Sleep( unsigned int ms );
	bool IsIconic( HWND hWnd );
	BOOL ClientToScreen( HWND hWnd, LPPOINT pPoint );

	#ifdef DX_TO_VK_ABSTRACTION
		BOOL GetClientRect( HWND hWnd, RECT *lpRect );
	#endif

	void* GetCurrentThread();
	void SetThreadAffinityMask( void *hThread, int nMask );
	void GlobalMemoryStatus( MEMORYSTATUS *pOut );
#endif

#endif // WINUTILS_H
