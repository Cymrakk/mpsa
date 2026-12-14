#include "dialoginput.h"
#include "../dialogs.h"
#include <imgui.h>
#include <windows.h>
#include <cstdio>

extern std::string CP1251ToUTF8(const char* str);

std::string CDialogInput::GetKeyboardLayoutCode()
{
	char szKLID[KL_NAMELENGTH] = { 0 };
	if (GetKeyboardLayoutNameA(szKLID))
	{
		unsigned int langId = 0;
		sscanf(szKLID, "%x", &langId);
		char szInfo[16] = { 0 };
		if (GetLocaleInfoA(langId & 0xFFFF, LOCALE_SISO639LANGNAME, szInfo, sizeof(szInfo)))
		{
			for (int i = 0; szInfo[i]; ++i)
			{
				if (szInfo[i] >= 'a' && szInfo[i] <= 'z')
					szInfo[i] -= 32;
			}
			return std::string(szInfo);
		}
	}
	return "EN";
}

void CDialogInput::CalculateSize(DialogInfo& info)
{
	ImGuiStyle& style = ImGui::GetStyle();
	float fontSize = ImGui::GetFontSize();

	std::string cleanTitle = CDialogMsgBox::StripColors(info.sCaption);
	float maxW = ImGui::CalcTextSize(CP1251ToUTF8(cleanTitle.c_str()).c_str()).x + 24.0f;
	float maxH = fontSize + 13.0f;

	std::string cleanText = CDialogMsgBox::ReplaceTabs(CDialogMsgBox::StripColors(info.sText));
	size_t start = 0;
	while (start <= cleanText.size())
	{
		size_t end = cleanText.find('\n', start);
		std::string line = (end == std::string::npos) ? cleanText.substr(start) : cleanText.substr(start, end - start);
		if (!line.empty() && line[line.size() - 1] == '\r')
			line.erase(line.size() - 1);

		float lineW = ImGui::CalcTextSize(CP1251ToUTF8(line.c_str()).c_str()).x;
		if (lineW > maxW)
			maxW = lineW;

		maxH += fontSize + style.ItemSpacing.y + 1.0f;

		if (end == std::string::npos)
			break;
		start = end + 1;
	}

	maxH += fontSize * 2.0f + 42.0f;
	maxW += 28.0f;

	ImGuiIO& io = ImGui::GetIO();
	if (maxW < 340.0f) maxW = 340.0f;
	if (maxW > io.DisplaySize.x * 0.85f) maxW = io.DisplaySize.x * 0.85f;

	if (maxH < 140.0f) maxH = 140.0f;
	if (maxH > io.DisplaySize.y * 0.85f) maxH = io.DisplaySize.y * 0.85f;

	info.fWidth = maxW;
	info.fHeight = maxH;
	info.bSizeCalculated = true;
}

void CDialogInput::Render(DialogInfo& info)
{
	if (!info.bSizeCalculated)
		CalculateSize(info);

	ImGuiIO& io = ImGui::GetIO();

	ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 2.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
	ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.04f, 0.04f, 0.04f, 0.90f));
	ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(1.0f, 1.0f, 1.0f, 0.35f));

	ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
	ImGui::SetNextWindowSize(ImVec2(info.fWidth, info.fHeight), ImGuiCond_Always);

	char wndTitle[64];
	sprintf(wndTitle, "##ClientDialogInput_%d", info.iDialogID);

	ImGui::Begin(wndTitle, NULL,
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoTitleBar |
		ImGuiWindowFlags_NoCollapse |
		ImGuiWindowFlags_NoMove);

	float sw = ImGui::GetWindowWidth();
	float sh = ImGui::GetWindowHeight();
	float fontSize = ImGui::GetFontSize();

	ImVec2 headerPos = ImGui::GetCursorScreenPos();
	float headerHeight = fontSize + 10.0f;
	ImDrawList* drawList = ImGui::GetWindowDrawList();
	drawList->AddRectFilled(headerPos, ImVec2(headerPos.x + sw, headerPos.y + headerHeight), IM_COL32(0, 0, 0, 255));
	drawList->AddLine(ImVec2(headerPos.x, headerPos.y + headerHeight), ImVec2(headerPos.x + sw, headerPos.y + headerHeight), IM_COL32(255, 255, 255, 60), 1.0f);

	ImGui::SetCursorPos(ImVec2(8.0f, 4.0f));
	CDialogMsgBox::RenderColoredText(info.sCaption);

	float inputAreaHeight = fontSize + 14.0f;
	float buttonsAreaHeight = fontSize + 24.0f;
	float textBodyHeight = sh - headerHeight - inputAreaHeight - buttonsAreaHeight - 16.0f;
	if (textBodyHeight < 24.0f) textBodyHeight = 24.0f;

	ImGui::SetCursorPos(ImVec2(10.0f, headerHeight + 8.0f));
	ImGui::BeginChild("##InputBodyText", ImVec2(sw - 20.0f, textBodyHeight), false);
	CDialogMsgBox::RenderColoredText(info.sText);
	ImGui::EndChild();
	float inputY = headerHeight + textBodyHeight + 12.0f;
	std::string langCode = GetKeyboardLayoutCode();
	float langBadgeW = ImGui::CalcTextSize(langCode.c_str()).x + 12.0f;

	ImGui::SetCursorPos(ImVec2(10.0f, inputY));

	ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.08f, 0.08f, 0.08f, 1.0f));
	ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(1.0f, 1.0f, 1.0f, 0.55f));
	ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 2.0f);

	ImGui::PushItemWidth(sw - 20.0f - langBadgeW - 6.0f);
	if (!info.bInputFocused)
	{
		ImGui::SetKeyboardFocusHere();
		info.bInputFocused = true;
	}

	ImGuiInputTextFlags flags = ImGuiInputTextFlags_EnterReturnsTrue;
	if (info.iStyle == DIALOG_STYLE_PASSWORD)
		flags |= ImGuiInputTextFlags_Password;

	bool enterPressed = ImGui::InputText("##DialogInputField", info.szInputBuffer, sizeof(info.szInputBuffer), flags);
	ImGui::PopItemWidth();

	ImGui::PopStyleVar(2);
	ImGui::PopStyleColor(2);

	ImGui::SameLine(0.0f, 6.0f);
	ImVec2 badgePos = ImGui::GetCursorScreenPos();
	float badgeH = fontSize + 6.0f;
	drawList->AddRectFilled(badgePos, ImVec2(badgePos.x + langBadgeW, badgePos.y + badgeH), IM_COL32(20, 20, 20, 255), 2.0f);
	drawList->AddRect(badgePos, ImVec2(badgePos.x + langBadgeW, badgePos.y + badgeH), IM_COL32(255, 255, 255, 140), 2.0f);
	ImGui::SetCursorPos(ImVec2(ImGui::GetCursorPosX() + 6.0f, inputY + 3.0f));
	ImGui::TextColored(ImVec4(0.9f, 0.9f, 0.9f, 1.0f), "%s", langCode.c_str());

	if (enterPressed)
	{
		CDialogs::Close(1);
	}

	float totalBtnW = 0.0f;
	if (!info.sButton1.empty())
		totalBtnW += ImGui::CalcTextSize(CP1251ToUTF8(CDialogMsgBox::StripColors(info.sButton1).c_str()).c_str()).x + 24.0f;
	if (!info.sButton2.empty())
		totalBtnW += ImGui::CalcTextSize(CP1251ToUTF8(CDialogMsgBox::StripColors(info.sButton2).c_str()).c_str()).x + 24.0f;
	if (!info.sButton1.empty() && !info.sButton2.empty())
		totalBtnW += 10.0f;

	ImGui::SetCursorPos(ImVec2((sw - totalBtnW) * 0.5f, sh - (fontSize + 16.0f)));

	if (!info.sButton1.empty())
	{
		if (CDialogMsgBox::RenderCustomButton("##in_btn1", info.sButton1))
			CDialogs::Close(1);
	}
	if (!info.sButton2.empty())
	{
		if (!info.sButton1.empty())
			ImGui::SameLine(0.0f, 10.0f);

		if (CDialogMsgBox::RenderCustomButton("##in_btn2", info.sButton2))
			CDialogs::Close(0);
	}

	ImGui::End();

	ImGui::PopStyleColor(2);
	ImGui::PopStyleVar(3);
}
