#pragma once

#include "dialogs/dialogmsgbox.h"

#define DIALOG_STYLE_MSGBOX		0
#define DIALOG_STYLE_INPUT		1
#define DIALOG_STYLE_LIST		2
#define DIALOG_STYLE_PASSWORD	3

class CDialogs
{
public:
	static void Show(int id, int style, const char* szCaption, const char* szText, const char* szButton1, const char* szButton2 = "");
	static void Close(int iResponse = 0);

	static void MoveSelection(int delta);

	static void Render();
	static bool IsActive() { return m_CurrentDialog.bActive; }
	static int GetActiveStyle() { return m_CurrentDialog.iStyle; }

private:
	static void OnClientDialogResponse(int iDialogID, int iResponse, int iListItem, const char* szInputText);
	static DialogInfo m_CurrentDialog;
};
