#pragma once

#include <d3d9.h>
#include <windows.h>

class CImGuiRender
{
public:
	static void Init(HWND hWnd, IDirect3DDevice9* pDevice);
	static void Shutdown();
	static void Render();
	static void OnLostDevice();
	static void OnResetDevice();

	static bool m_bInitialized;
};
