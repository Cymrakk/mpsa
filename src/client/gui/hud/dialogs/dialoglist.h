#pragma once

#include "dialogmsgbox.h"

class CDialogList
{
public:
	static void Render(DialogInfo& info);

private:
	static void CalculateSize(DialogInfo& info);
};

