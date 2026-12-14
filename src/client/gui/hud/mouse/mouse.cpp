#include "mouse.h"
#include "../../../main.h"
#include <imgui.h>

extern CGame* pGame;

IDirect3DDevice9* CMouse::m_pDevice = NULL;
IDirect3DTexture9* CMouse::m_pTexture = NULL;
bool CMouse::m_bEnabled = false;
BYTE CMouse::m_origUpdateMouseByte = 0;
BYTE CMouse::m_origRsMouseSetPosByte = 0;

void ClearGamePadState()
{
	memset((PVOID)0xB73458, 0, 96);
	memset((PVOID)0xB73418, 0, 24);
	memset((PVOID)0xB72F20, 0, 256);
}

void CMouse::Init(IDirect3DDevice9* pDevice)
{
	m_pDevice = pDevice;
	if (!m_pDevice || m_pTexture)
		return;

	char szPath[MAX_PATH];
	GetModuleFileNameA(NULL, szPath, MAX_PATH);
	char* pSlash = strrchr(szPath, '\\');
	if (pSlash) *(pSlash + 1) = '\0';
	strcat(szPath, "mouse.png");

	D3DXCreateTextureFromFileA(m_pDevice, szPath, &m_pTexture);
}

void CMouse::Shutdown()
{
	if (m_bEnabled)
		SetEnabled(false);

	if (m_pTexture)
	{
		m_pTexture->Release();
		m_pTexture = NULL;
	}
}

void CMouse::PatchGameMouse(bool bDisableGameMouse)
{
	DWORD dwOldProt1, dwOldProt2;
	VirtualProtect((PVOID)0x541DD0, 1, PAGE_EXECUTE_READWRITE, &dwOldProt1);
	if (bDisableGameMouse)
	{
		if (m_origUpdateMouseByte == 0)
			m_origUpdateMouseByte = *(BYTE*)0x541DD0;
		*(BYTE*)0x541DD0 = 0xC3;
	}
	else if (m_origUpdateMouseByte != 0)
	{
		*(BYTE*)0x541DD0 = m_origUpdateMouseByte;
	}
	VirtualProtect((PVOID)0x541DD0, 1, dwOldProt1, &dwOldProt1);
	VirtualProtect((PVOID)0x6194A0, 1, PAGE_EXECUTE_READWRITE, &dwOldProt2);
	if (bDisableGameMouse)
	{
		if (m_origRsMouseSetPosByte == 0)
			m_origRsMouseSetPosByte = *(BYTE*)0x6194A0;
		*(BYTE*)0x6194A0 = 0xC3;
	}
	else if (m_origRsMouseSetPosByte != 0)
	{
		*(BYTE*)0x6194A0 = m_origRsMouseSetPosByte;
	}
	VirtualProtect((PVOID)0x6194A0, 1, dwOldProt2, &dwOldProt2);

	ClearGamePadState();
}

void CMouse::SetEnabled(bool bEnable)
{
	if (m_bEnabled == bEnable)
		return;

	m_bEnabled = bEnable;
	PatchGameMouse(bEnable);
	ClearGamePadState();

	if (pGame)
	{
		pGame->ToggleKeyInputsDisabled(bEnable ? TRUE : FALSE);

		if (bEnable)
		{
			RECT rect;
			GetClientRect(pGame->GetMainWindowHwnd(), &rect);
			POINT pt = { (rect.right - rect.left) / 2, (rect.bottom - rect.top) / 2 };
			ClientToScreen(pGame->GetMainWindowHwnd(), &pt);
			SetCursorPos(pt.x, pt.y);
		}
	}
}

void CMouse::Render()
{
	if (!m_bEnabled)
		return;

	ClearGamePadState();
	SetCursor(NULL);

	ImVec2 mousePos = ImGui::GetMousePos();
	ImDrawList* drawList = ImGui::GetForegroundDrawList();

	if (m_pTexture)
	{
		ImVec2 cursorSize(32.0f, 32.0f);
		drawList->AddImage(
			(ImTextureID)m_pTexture,
			mousePos,
			ImVec2(mousePos.x + cursorSize.x, mousePos.y + cursorSize.y)
		);
	}
	else
	{
		drawList->AddCircleFilled(mousePos, 5.0f, IM_COL32(255, 255, 255, 255));
	}
}
