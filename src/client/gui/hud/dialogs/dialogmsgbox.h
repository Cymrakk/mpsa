#pragma once

#include <string>
#include <vector>
#include <imgui.h>

struct ColoredSegment
{
	std::string utf8Text;
	ImVec4 color;
};

struct ParsedLine
{
	std::vector<ColoredSegment> segments;
	std::string cleanUtf8;
};

struct DialogInfo
{
	bool bActive;
	bool bServer;
	int iDialogID;
	int iStyle;

	std::string sCaption;
	std::string sText;
	std::string sButton1;
	std::string sButton2;

	ParsedLine cachedCaption;
	std::vector<ParsedLine> cachedLines;
	ParsedLine cachedBtn1;
	ParsedLine cachedBtn2;

	char szInputBuffer[256];
	bool bInputFocused;
	int iSelectedItem;

	float fWidth;
	float fHeight;
	bool bSizeCalculated;
};

class CDialogMsgBox
{
public:
	static void Render(DialogInfo& info);
	static std::vector<ParsedLine> ParseTextToLines(const std::string& text, bool skipEmptyLines = false);
	static void RenderParsedLine(const ParsedLine& line);
	static bool RenderCustomButton(const char* id, const ParsedLine& btnLine);
	static std::string ReplaceTabs(std::string str);

private:
	static void CalculateSize(DialogInfo& info);
};

