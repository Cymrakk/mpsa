#include "dialogmsgbox.h"
#include "../dialogs.h"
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

std::vector<ParsedLine> CDialogMsgBox::ParseTextToLines(const std::string& text, bool skipEmptyLines)
{
	std::vector<ParsedLine> result;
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
			if (!skipEmptyLines)
			{
				ParsedLine emptyLine;
				result.push_back(emptyLine);
			}
		}
		else
		{
			line = ReplaceTabs(line);
			ParsedLine parsedLine;
			std::string cleanRaw;

			size_t pos = 0;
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
					ColoredSegment seg;
					seg.utf8Text = CP1251ToUTF8(segment.c_str());
					seg.color = currentColor;
					parsedLine.segments.push_back(seg);
					cleanRaw += segment;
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

			parsedLine.cleanUtf8 = CP1251ToUTF8(cleanRaw.c_str());
			result.push_back(parsedLine);
		}

		if (end == std::string::npos)
			break;
		start = end + 1;
	}

	return result;
}

void CDialogMsgBox::RenderParsedLine(const ParsedLine& line)
{
	if (line.segments.empty())
	{
		ImGui::TextUnformatted(" ");
		return;
	}

	for (size_t i = 0; i < line.segments.size(); ++i)
	{
		if (i > 0)
			ImGui::SameLine(0.0f, 0.0f);

		ImGui::TextColored(line.segments[i].color, "%s", line.segments[i].utf8Text.c_str());
	}
}

bool CDialogMsgBox::RenderCustomButton(const char* id, const ParsedLine& btnLine)
{
	ImVec2 pos = ImGui::GetCursorPos();
	ImVec2 cursor = ImGui::GetCursorScreenPos();
	ImVec2 textSize = ImGui::CalcTextSize(btnLine.cleanUtf8.c_str());

	float btnWidth = textSize.x + 24.0f;
	float btnHeight = ImGui::GetFontSize() + 8.0f;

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
	RenderParsedLine(btnLine);
	ImGui::SetCursorPos(ImVec2(pos.x + btnWidth, pos.y));
	ImGui::Dummy(ImVec2(0.0f, btnHeight));

	return clicked;
}


void CDialogMsgBox::CalculateSize(DialogInfo& info)
{
	ImGuiStyle& style = ImGui::GetStyle();
	float fontSize = ImGui::GetFontSize();

	float maxW = ImGui::CalcTextSize(info.cachedCaption.cleanUtf8.c_str()).x + 20.0f;
	float maxH = fontSize + 13.0f;

	for (size_t i = 0; i < info.cachedLines.size(); ++i)
	{
		float lineW = ImGui::CalcTextSize(info.cachedLines[i].cleanUtf8.c_str()).x;
		if (lineW > maxW)
			maxW = lineW;

		maxH += fontSize + style.ItemSpacing.y + 1.0f;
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
	RenderParsedLine(info.cachedCaption);

	ImGui::SetCursorPos(ImVec2(10.0f, headerHeight + 8.0f));
	float childHeight = sh - headerHeight - (fontSize + 26.0f);
	if (childHeight < 30.0f) childHeight = 30.0f;

	ImGui::BeginChild("##MsgBoxBody", ImVec2(sw - 20.0f, childHeight), false);
	for (size_t i = 0; i < info.cachedLines.size(); ++i)
	{
		RenderParsedLine(info.cachedLines[i]);
	}
	ImGui::EndChild();

	float totalBtnW = 0.0f;
	if (!info.sButton1.empty())
		totalBtnW += ImGui::CalcTextSize(info.cachedBtn1.cleanUtf8.c_str()).x + 24.0f;
	if (!info.sButton2.empty())
		totalBtnW += ImGui::CalcTextSize(info.cachedBtn2.cleanUtf8.c_str()).x + 24.0f;
	if (!info.sButton1.empty() && !info.sButton2.empty())
		totalBtnW += 10.0f;

	ImGui::SetCursorPos(ImVec2((sw - totalBtnW) * 0.5f, sh - (fontSize + 16.0f)));

	if (!info.sButton1.empty())
	{
		if (RenderCustomButton("##btn1", info.cachedBtn1))
			CDialogs::Close(1);
	}

	if (!info.sButton2.empty())
	{
		if (!info.sButton1.empty())
			ImGui::SameLine(0.0f, 10.0f);

		if (RenderCustomButton("##btn2", info.cachedBtn2))
			CDialogs::Close(0);
	}

	ImGui::End();

	ImGui::PopStyleColor(2);
	ImGui::PopStyleVar(3);
}

