#include "imguirender.h"
#include "mouse/mouse.h"
#include "dialogs.h"
#include <imgui.h>
#include <imgui_impl_win32.h>
#include <imgui_impl_dx9.h>

#include <string>

bool CImGuiRender::m_bInitialized = false;

std::string CP1251ToUTF8(const char* str)
{
	if (!str || !str[0])
		return "";

	int wlen = MultiByteToWideChar(1251, 0, str, -1, NULL, 0);
	if (wlen <= 0)
		return "";

	wchar_t* wstr = new wchar_t[wlen];
	MultiByteToWideChar(1251, 0, str, -1, wstr, wlen);

	int ulen = WideCharToMultiByte(CP_UTF8, 0, wstr, -1, NULL, 0, NULL, NULL);
	if (ulen <= 0)
	{
		delete[] wstr;
		return "";
	}

	char* ustr = new char[ulen];
	WideCharToMultiByte(CP_UTF8, 0, wstr, -1, ustr, ulen, NULL, NULL);

	std::string res(ustr);
	delete[] wstr;
	delete[] ustr;

	return res;
}

void CImGuiRender::Init(HWND hWnd, IDirect3DDevice9* pDevice)
{
	if (m_bInitialized || !hWnd || !pDevice)
		return;

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();

	ImGuiIO& io = ImGui::GetIO();
	io.IniFilename = NULL;
	io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;

	io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\segoeui.ttf", 16.0f, NULL, io.Fonts->GetGlyphRangesCyrillic());
	ImGui::StyleColorsDark();

	ImGui_ImplWin32_Init(hWnd);
	ImGui_ImplDX9_Init(pDevice);

	CMouse::Init(pDevice);
	CDialogs::Render();

	m_bInitialized = true;
}

void CImGuiRender::Shutdown()
{
	if (!m_bInitialized)
		return;

	CMouse::Shutdown();

	ImGui_ImplDX9_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();

	m_bInitialized = false;
}

void CImGuiRender::OnLostDevice()
{
	if (m_bInitialized)
		ImGui_ImplDX9_InvalidateDeviceObjects();
}

void CImGuiRender::OnResetDevice()
{
	if (m_bInitialized)
		ImGui_ImplDX9_CreateDeviceObjects();
}

void CImGuiRender::Render()
{
	if (!m_bInitialized)
		return;

	ImGui_ImplDX9_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();
	if (CMouse::IsEnabled())
	{
	}
	CMouse::Render();
	CDialogs::Render();

	ImGui::EndFrame();
	ImGui::Render();
	ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
}
