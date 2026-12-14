#include "CBRLogo.h"
#include "../../main.h"

extern CGame* pGame;

CBRLogo::CBRLogo(IDirect3DDevice9* pD3DDevice)
{
	m_pD3DDevice = pD3DDevice;
	m_pFont = NULL;

	RestoreDeviceObjects();
}

CBRLogo::~CBRLogo()
{
	DeleteDeviceObjects();
}

void CBRLogo::DeleteDeviceObjects()
{
	if (m_pFont)
	{
		m_pFont->Release();
		m_pFont = NULL;
	}
}

void CBRLogo::RestoreDeviceObjects()
{
	if (!m_pD3DDevice) return;
	DeleteDeviceObjects();

	D3DXCreateFontA(
		m_pD3DDevice,
		18,
		0,
		FW_BOLD,
		1,
		FALSE,
		DEFAULT_CHARSET,
		OUT_DEFAULT_PRECIS,
		ANTIALIASED_QUALITY,
		DEFAULT_PITCH | FF_DONTCARE,
		"Arial",
		&m_pFont
	);
}

void CBRLogo::Draw()
{
	if (!m_pD3DDevice || !m_pFont || !pGame) return;

	const char* szText = "MP:SA  0.1";
	int iScreenHeight = pGame->GetScreenHeight();

	RECT rectShadow = { 11, iScreenHeight - 29, 400, iScreenHeight - 5 };
	RECT rectText   = { 10, iScreenHeight - 30, 400, iScreenHeight - 5 };

	m_pFont->DrawTextA(NULL, szText, -1, &rectShadow, DT_LEFT | DT_BOTTOM | DT_NOCLIP, 0xFF000000);

	m_pFont->DrawTextA(NULL, szText, -1, &rectText, DT_LEFT | DT_BOTTOM | DT_NOCLIP, 0xFFFFFFFF);
}
