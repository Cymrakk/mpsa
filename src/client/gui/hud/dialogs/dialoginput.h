#pragma once

#include "dialogmsgbox.h"

class CDialogInput
{
public:
	static void Render(DialogInfo& info);

private:
	static void CalculateSize(DialogInfo& info);
	static std::string GetKeyboardLayoutCode();
};
