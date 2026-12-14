#pragma once
#include <d3d9.h>
#include <d3dx9.h>

class CBRLogo
{
private:
	IDirect3DDevice9* m_pD3DDevice;
	ID3DXFont* m_pFont;

public:
	CBRLogo(IDirect3DDevice9* pD3DDevice);
	~CBRLogo();

	void DeleteDeviceObjects();
	void RestoreDeviceObjects();
	void Draw();
};
