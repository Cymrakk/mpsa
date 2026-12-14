#include "dialogmsgbox.h"
#include "../dialogs.h"
#include <imgui.h>
#include <windows.h>
#include <cstdio>
#include <cstdlib>

extern std::string CP1251ToUTF8(const char* str);
std::string CDialogMsgBox::ReplaceTabs(std::string str)
{
	size_t pos = 0;
	while ((pos = str.find('\t', pos)) != std::string::npos)
	{
		int space = 8;
		int a = (int)(space * 1.3f) - ((pos % space) + 1);
		if (a < 1) a = 1;
		str.replace(pos, 1, a, ' ');
		pos += a;
	}
	return str;
}
std::string CDialogMsgBox::StripColors(const std::string& str)
{
	std::string res;
	res.reserve(str.size());
	for (size_t i = 0; i < str.size(); ++i)
	{
		if (str[i] == '{' && i + 7 < str.size() && str[i + 7] == '}')
		{
			bool isHex = true;
			for (int j = 1; j <= 6; ++j)
			{
				char c = str[i + j];
				if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F')))
				{
					isHex = false;
					break;
				}
			}
			if (isHex)
			{
				i += 7;
				continue;
			}
		}
		res += str[i];
	}
	return res;
}
void CDialogMsgBox::RenderColoredText(const std::string& text)
{
	ImVec4 currentColor = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);

	size_t start = 0;
	while (start <= text.size())
	{
		size_t end = text.find('\n', start);
		std::string line = (end == std::string::npos) ? text.substr(start) : text.substr(start, end - start);
		if (!line.empty() && line[line.size() - 1] == '\r')
			line.erase(line.size() - 1);

		if (line.empty())
		{
			ImGui::TextUnformatted(" ");
		}
		else
		{
			line = ReplaceTabs(line);
			size_t pos = 0;
			bool firstSegment = true;

			while (pos < line.size())
			{
				size_t tagPos = line.find('{', pos);
				bool validTag = false;
				ImVec4 nextColor = currentColor;

				if (tagPos != std::string::npos && tagPos + 7 < line.size() && line[tagPos + 7] == '}')
				{
					char hexBuf[7] = { 0 };
					bool isHex = true;
					for (int j = 0; j < 6; ++j)
					{
						char c = line[tagPos + 1 + j];
						if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F')))
						{
							isHex = false;
							break;
						}
						hexBuf[j] = c;
					}

					if (isHex)
					{
						unsigned int rgb = 0;
						sscanf(hexBuf, "%x", &rgb);
						float r = ((rgb >> 16) & 0xFF) / 255.0f;
						float g = ((rgb >> 8) & 0xFF) / 255.0f;
						float b = (rgb & 0xFF) / 255.0f;
						nextColor = ImVec4(r, g, b, 1.0f);
						validTag = true;
					}
				}

				std::string segment = validTag ? line.substr(pos, tagPos - pos) : line.substr(pos);

				if (!segment.empty())
				{
					if (!firstSegment)
						ImGui::SameLine(0.0f, 0.0f);

					ImGui::TextColored(currentColor, "%s", CP1251ToUTF8(segment.c_str()).c_str());
					firstSegment = false;
				}

				if (validTag)
				{
					currentColor = nextColor;
					pos = tagPos + 8;
				}
				else
				{
					break;
				}
			}
		}

		if (end == std::string::npos)
			break;
		start = end + 1;
	}
}
bool CDialogMsgBox::RenderCustomButton(const char* id, const std::string& text)
{
	ImVec2 cursor = ImGui::GetCursorScreenPos();
	std::string cleanText = StripColors(text);
	ImVec2 textSize = ImGui::CalcTextSize(CP1251ToUTF8(cleanText.c_str()).c_str());

	float btnWidth = textSize.x + 24.0f;
	float btnHeight = ImGui::GetFontSize() + 8.0f;

	ImVec2 pos = ImGui::GetCursorPos();
	bool clicked = ImGui::InvisibleButton(id, ImVec2(btnWidth, btnHeight));

	ImVec2 rectMax(cursor.x + btnWidth, cursor.y + btnHeight);
	bool hovered = ImGui::IsMouseHoveringRect(cursor, rectMax);
	bool held = hovered && ImGui::IsMouseDown(0);

	ImU32 bgCol = IM_COL32(15, 15, 15, 240);
	if (held)
		bgCol = IM_COL32(60, 60, 60, 255);
	else if (hovered)
		bgCol = IM_COL32(38, 38, 38, 255);

	ImDrawList* drawList = ImGui::GetWindowDrawList();
	drawList->AddRectFilled(cursor, rectMax, bgCol, 2.0f);
	drawList->AddRect(cursor, rectMax, IM_COL32(255, 255, 255, 200), 2.0f, 0, 1.0f);

	ImGui::SetCursorPos(ImVec2(pos.x + (btnWidth - textSize.x) * 0.5f, pos.y + 4.0f));
	RenderColoredText(text);

	ImGui::SetCursorPos(ImVec2(pos.x + btnWidth, pos.y));

	return clicked;
}

void CDialogMsgBox::CalculateSize(DialogInfo& info)
{
	ImGuiStyle& style = ImGui::GetStyle();
	float fontSize = ImGui::GetFontSize();

	std::string cleanTitle = StripColors(info.sCaption);
	float maxW = ImGui::CalcTextSize(CP1251ToUTF8(cleanTitle.c_str()).c_str()).x + 20.0f;
	float maxH = fontSize + 13.0f;

	std::string cleanText = ReplaceTabs(StripColors(info.sText));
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
	maxH += style.ItemSpacing.y + fontSize + 24.0f;
	maxW += 24.0f;

	ImGuiIO& io = ImGui::GetIO();
	if (maxW < 300.0f) maxW = 300.0f;
	if (maxW > io.DisplaySize.x * 0.85f) maxW = io.DisplaySize.x * 0.85f;

	if (maxH < 115.0f) maxH = 115.0f;
	if (maxH > io.DisplaySize.y * 0.85f) maxH = io.DisplaySize.y * 0.85f;

	info.fWidth = maxW;
	info.fHeight = maxH;
	info.bSizeCalculated = true;
}

void CDialogMsgBox::Render(DialogInfo& info)
{
	if (!info.bSizeCalculated)
		CalculateSize(info);

	ImGuiIO& io = ImGui::GetIO();

	ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 2.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
	ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.04f, 0.04f, 0.04f, 0.90f));
	ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(1.0f, 1.0f, 1.0f, 0.35f));

	ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Once, ImVec2(0.5f, 0.5f));
	ImGui::SetNextWindowSize(ImVec2(info.fWidth, info.fHeight), ImGuiCond_Always);

	char wndTitle[64];
	sprintf(wndTitle, "##ClientDialog_%d", info.iDialogID);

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
	RenderColoredText(info.sCaption);

	ImGui::SetCursorPos(ImVec2(10.0f, headerHeight + 8.0f));
	float childHeight = sh - headerHeight - (fontSize + 26.0f);
	if (childHeight < 30.0f) childHeight = 30.0f;

	ImGui::BeginChild("##MsgBoxBody", ImVec2(sw - 20.0f, childHeight), false);
	RenderColoredText(info.sText);
	ImGui::EndChild();

	float totalBtnW = 0.0f;
	float btn1W = 0.0f;
	float btn2W = 0.0f;

	if (!info.sButton1.empty())
	{
		std::string b1Clean = StripColors(info.sButton1);
		btn1W = ImGui::CalcTextSize(CP1251ToUTF8(b1Clean.c_str()).c_str()).x + 24.0f;
		totalBtnW += btn1W;
	}
	if (!info.sButton2.empty())
	{
		std::string b2Clean = StripColors(info.sButton2);
		btn2W = ImGui::CalcTextSize(CP1251ToUTF8(b2Clean.c_str()).c_str()).x + 24.0f;
		totalBtnW += btn2W;
	}
	if (!info.sButton1.empty() && !info.sButton2.empty())
	{
		totalBtnW += 10.0f;
	}

	ImGui::SetCursorPos(ImVec2((sw - totalBtnW) * 0.5f, sh - (fontSize + 16.0f)));

	if (!info.sButton1.empty())
	{
		if (RenderCustomButton("##btn1", info.sButton1))
		{
			CDialogs::Close(1);
		}
	}

	if (!info.sButton2.empty())
	{
		if (!info.sButton1.empty())
			ImGui::SameLine(0.0f, 10.0f);

		if (RenderCustomButton("##btn2", info.sButton2))
		{
			CDialogs::Close(0);	
		}
	}

	ImGui::End();

	ImGui::PopStyleColor(2);
	ImGui::PopStyleVar(3);
}
