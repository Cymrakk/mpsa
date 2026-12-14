#pragma once

#include <d3d9.h>
#include <d3dx9.h>
#include <windows.h>

class CMouse
{
public:
	static void Init(IDirect3DDevice9* pDevice);
	static void Shutdown();
	static void Render();

	static void SetEnabled(bool bEnable);
	static bool IsEnabled() { return m_bEnabled; }

private:
	static void PatchGameMouse(bool bDisableGameMouse);

	static IDirect3DDevice9* m_pDevice;
	static IDirect3DTexture9* m_pTexture;
	static bool m_bEnabled;
	static BYTE m_origUpdateMouseByte;
	static BYTE m_origRsMouseSetPosByte;
};
