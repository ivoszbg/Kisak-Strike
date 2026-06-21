//======Copyright 1996-2006, Valve Corporation, All rights reserved. ======//
//
// winutils.cpp
//
//===========================================================================//

#include "winutils.h"

#ifndef _WIN32

#include "appframework/ilaunchermgr.h"

#ifdef DX_TO_VK_ABSTRACTION
#include "SDL.h"

	BOOL GetClientRect( HWND hWnd, RECT *lpRect )
{
	SDL_Window *window = (SDL_Window *)hWnd;
	int w, h;
	SDL_GetWindowSize( window, &w, &h );
	if ( lpRect )
	{
		lpRect->left = 0;
		lpRect->top = 0;
		lpRect->right = w;
		lpRect->bottom = h;
	}
	return TRUE;
}
#endif

void GlobalMemoryStatus( MEMORYSTATUS *pOut )
{
	//cheese: return 2GB physical
	pOut->dwTotalPhys = (1<<31);
}

void Sleep( unsigned int ms )
{
	DebuggerBreak();
	ThreadSleep( ms );
}

bool IsIconic( HWND hWnd )
{
	return false;
}

BOOL ClientToScreen( HWND hWnd, LPPOINT pPoint )
{
	DebuggerBreak();
	return true;
}

void* GetCurrentThread()
{
	DebuggerBreak();
	return 0;
}

void SetThreadAffinityMask( void *hThread, int nMask )
{
	DebuggerBreak();
}
#endif
