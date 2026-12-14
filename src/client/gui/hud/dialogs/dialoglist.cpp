#include "dialoglist.h"
#include "../dialogs.h"
#include <imgui.h>
#include <cstdio>

extern std::string CP1251ToUTF8(const char* str);

std::vector<std::string> CDialogList::SplitLines(const std::string& text)
{
	std::vector<std::string> lines;
	size_t start = 0;
	while (start <= text.size())
	{
		size_t end = text.find('\n', start);
		std::string line = (end == std::string::npos) ? text.substr(start) : text.substr(start, end - start);
		if (!line.empty() && line[line.size() - 1] == '\r')
			line.erase(line.size() - 1);

		if (!line.empty())
			lines.push_back(line);

		if (end == std::string::npos)
			break;
		start = end + 1;
	}
	return lines;
}

int CDialogList::GetItemsCount(const std::string& text)
{
	return (int)SplitLines(text).size();
}

void CDialogList::CalculateSize(DialogInfo& info, const std::vector<std::string>& items)
{
	ImGuiStyle& style = ImGui::GetStyle();
	float fontSize = ImGui::GetFontSize();

	std::string cleanTitle = CDialogMsgBox::StripColors(info.sCaption);
	float maxW = ImGui::CalcTextSize(CP1251ToUTF8(cleanTitle.c_str()).c_str()).x + 30.0f;
	float maxH = fontSize + 13.0f; // иряър

	float rowHeight = fontSize + 8.0f;

	for (size_t i = 0; i < items.size(); ++i)
	{
		std::string cleanLine = CDialogMsgBox::ReplaceTabs(CDialogMsgBox::StripColors(items[i]));
		float lineW = ImGui::CalcTextSize(CP1251ToUTF8(cleanLine.c_str()).c_str()).x + 20.0f;
		if (lineW > maxW)
			maxW = lineW;

		maxH += rowHeight + 3.0f;
	}

	maxH += style.ItemSpacing.y + fontSize + 28.0f;
	maxW += 24.0f;

	ImGuiIO& io = ImGui::GetIO();
	if (maxW < 340.0f) maxW = 340.0f;
	if (maxW > io.DisplaySize.x * 0.85f) maxW = io.DisplaySize.x * 0.85f;

	if (maxH < 140.0f) maxH = 140.0f;
	if (maxH > io.DisplaySize.y * 0.80f) maxH = io.DisplaySize.y * 0.80f;

	info.fWidth = maxW;
	info.fHeight = maxH;
	info.bSizeCalculated = true;
}

void CDialogList::Render(DialogInfo& info)
{
	std::vector<std::string> items = SplitLines(info.sText);
	if (!info.bSizeCalculated)
		CalculateSize(info, items);

	if (info.iSelectedItem < 0) info.iSelectedItem = 0;
	if (!items.empty() && info.iSelectedItem >= (int)items.size())
		info.iSelectedItem = (int)items.size() - 1;

	ImGuiIO& io = ImGui::GetIO();

	ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 2.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
	ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.04f, 0.04f, 0.04f, 0.90f));
	ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(1.0f, 1.0f, 1.0f, 0.35f));

	ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
	ImGui::SetNextWindowSize(ImVec2(info.fWidth, info.fHeight), ImGuiCond_Always);

	char wndTitle[64];
	sprintf(wndTitle, "##ClientDialogList_%d", info.iDialogID);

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

	float listHeight = sh - headerHeight - (fontSize + 28.0f);
	if (listHeight < 30.0f) listHeight = 30.0f;

	ImGui::SetCursorPos(ImVec2(8.0f, headerHeight + 8.0f));
	ImGui::BeginChild("##ListItemsArea", ImVec2(sw - 16.0f, listHeight), false);

	float rowHeight = fontSize + 8.0f;
	float rowWidth = ImGui::GetWindowContentRegionWidth();
	bool doubleClicked = false;

	for (int i = 0; i < (int)items.size(); ++i)
	{
		ImVec2 itemScreenPos = ImGui::GetCursorScreenPos();
		ImVec2 itemLocalPos = ImGui::GetCursorPos();

		char btnId[32];
		sprintf(btnId, "##list_item_%d", i);

		if (ImGui::InvisibleButton(btnId, ImVec2(rowWidth, rowHeight)))
		{
			info.iSelectedItem = i;
		}

		ImVec2 rectMax(itemScreenPos.x + rowWidth, itemScreenPos.y + rowHeight);
		bool hovered = ImGui::IsMouseHoveringRect(itemScreenPos, rectMax);
		bool selected = (info.iSelectedItem == i);

		if (hovered && ImGui::IsMouseDoubleClicked(0))
		{
			info.iSelectedItem = i;
			doubleClicked = true;
		}
		ImDrawList* childDraw = ImGui::GetWindowDrawList();
		if (selected)
		{
			childDraw->AddRectFilled(itemScreenPos, rectMax, IM_COL32(55, 55, 55, 230), 2.0f);
			childDraw->AddRect(itemScreenPos, rectMax, IM_COL32(255, 255, 255, 180), 2.0f);
		}
		else if (hovered)
		{
			childDraw->AddRectFilled(itemScreenPos, rectMax, IM_COL32(30, 30, 30, 200), 2.0f);
		}
		ImGui::SetCursorPos(ImVec2(itemLocalPos.x + 6.0f, itemLocalPos.y + 4.0f));
		CDialogMsgBox::RenderColoredText(items[i]);
		ImGui::SetCursorPos(ImVec2(itemLocalPos.x, itemLocalPos.y + rowHeight + 3.0f));
	}

	ImGui::EndChild();

	if (doubleClicked)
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
		if (CDialogMsgBox::RenderCustomButton("##lst_btn1", info.sButton1))
			CDialogs::Close(1);
	}
	if (!info.sButton2.empty())
	{
		if (!info.sButton1.empty())
			ImGui::SameLine(0.0f, 10.0f);

		if (CDialogMsgBox::RenderCustomButton("##lst_btn2", info.sButton2))
			CDialogs::Close(0);
	}

	ImGui::End();

	ImGui::PopStyleColor(2);
	ImGui::PopStyleVar(3);
}
