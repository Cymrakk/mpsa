#pragma once

#include "dialogs/dialogmsgbox.h"

#define DIALOG_STYLE_MSGBOX		0
#define DIALOG_STYLE_INPUT		1
#define DIALOG_STYLE_LIST		2
#define DIALOG_STYLE_PASSWORD	3

enum eClientDialogID
{
	CLIENT_DIALOG_HELP = 1,
	CLIENT_DIALOG_SETTINGS = 2
};

class CDialogs
{
public:
	static void Show(int id, int style, const char* szCaption, const char* szText, const char* szButton1, const char* szButton2 = "", bool bServer = false);
	static void ShowServer(int id, int style, const char* szCaption, const char* szText, const char* szButton1, const char* szButton2 = "")
	{
		Show(id, style, szCaption, szText, szButton1, szButton2, true);
	}
	static void Close(int iResponse = 0);
	static void Hide();

	static void MoveSelection(int delta);

	static void Render();
	static bool IsActive() { return m_CurrentDialog.bActive; }
	static int GetActiveStyle() { return m_CurrentDialog.iStyle; }

private:
	static void OnClientDialogResponse(int iDialogID, int iResponse, int iListItem, const char* szInputText);
	static void OnLocalDialogResponse(int iDialogID, int iResponse, int iListItem, const char* szInputText);
	static DialogInfo m_CurrentDialog;
};
