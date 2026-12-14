#pragma once

#include "dialogmsgbox.h"
#include <vector>

class CDialogList
{
public:
	static void Render(DialogInfo& info);
	static int GetItemsCount(const std::string& text);

private:
	static void CalculateSize(DialogInfo& info, const std::vector<std::string>& items);
	static std::vector<std::string> SplitLines(const std::string& text);
};
