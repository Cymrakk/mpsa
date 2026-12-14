#pragma once

#include <string>

struct DialogInfo
{
	bool bActive;
	int iDialogID;
	int iStyle;
	std::string sCaption;
	std::string sText;
	std::string sButton1;
	std::string sButton2;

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
	static void RenderColoredText(const std::string& text);
	static bool RenderCustomButton(const char* id, const std::string& text);
	static std::string ReplaceTabs(std::string str);
	static std::string StripColors(const std::string& str);
private:
	static void CalculateSize(DialogInfo& info);
};
