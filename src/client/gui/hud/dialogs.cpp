#include "dialogs.h"
#include "dialogs/dialoginput.h"
#include "dialogs/dialoglist.h"
#include "mouse/mouse.h"
#include "../../main.h"
#include <cstring>
#include <windows.h>

extern CChatWindow* pChatWindow;
extern CNetGame* pNetGame;

DialogInfo CDialogs::m_CurrentDialog;

static CRITICAL_SECTION g_DialogCS;
static bool g_bDialogCSInited = false;

static void EnsureDialogCS()
{
	if (!g_bDialogCSInited)
	{
		InitializeCriticalSection(&g_DialogCS);
		g_bDialogCSInited = true;
	}
}

void CDialogs::Show(int id, int style, const char* szCaption, const char* szText, const char* szButton1, const char* szButton2, bool bServer)
{
	EnsureDialogCS();
	EnterCriticalSection(&g_DialogCS);

	m_CurrentDialog.bActive = false;
	m_CurrentDialog.bServer = bServer;
	m_CurrentDialog.iDialogID = id;
	m_CurrentDialog.iStyle = style;
	m_CurrentDialog.sCaption = szCaption ? szCaption : "";
	m_CurrentDialog.sText = szText ? szText : "";
	m_CurrentDialog.sButton1 = szButton1 ? szButton1 : "";
	m_CurrentDialog.sButton2 = szButton2 ? szButton2 : "";

	std::vector<ParsedLine> capLines = CDialogMsgBox::ParseTextToLines(m_CurrentDialog.sCaption, false);
	m_CurrentDialog.cachedCaption = capLines.empty() ? ParsedLine() : capLines[0];

	bool isList = (style == DIALOG_STYLE_LIST);
	m_CurrentDialog.cachedLines = CDialogMsgBox::ParseTextToLines(m_CurrentDialog.sText, isList);

	std::vector<ParsedLine> b1Lines = CDialogMsgBox::ParseTextToLines(m_CurrentDialog.sButton1, false);
	m_CurrentDialog.cachedBtn1 = b1Lines.empty() ? ParsedLine() : b1Lines[0];

	std::vector<ParsedLine> b2Lines = CDialogMsgBox::ParseTextToLines(m_CurrentDialog.sButton2, false);
	m_CurrentDialog.cachedBtn2 = b2Lines.empty() ? ParsedLine() : b2Lines[0];

	memset(m_CurrentDialog.szInputBuffer, 0, sizeof(m_CurrentDialog.szInputBuffer));
	m_CurrentDialog.bInputFocused = false;
	m_CurrentDialog.iSelectedItem = 0;
	m_CurrentDialog.bSizeCalculated = false;

	CMouse::SetEnabled(true);
	m_CurrentDialog.bActive = true;

	LeaveCriticalSection(&g_DialogCS);
}

void CDialogs::MoveSelection(int delta)
{
	EnsureDialogCS();
	EnterCriticalSection(&g_DialogCS);

	if (!m_CurrentDialog.bActive || m_CurrentDialog.iStyle != DIALOG_STYLE_LIST)
	{
		LeaveCriticalSection(&g_DialogCS);
		return;
	}

	int count = (int)m_CurrentDialog.cachedLines.size();
	if (count > 0)
	{
		m_CurrentDialog.iSelectedItem += delta;
		if (m_CurrentDialog.iSelectedItem < 0)
			m_CurrentDialog.iSelectedItem = count - 1;
		else if (m_CurrentDialog.iSelectedItem >= count)
			m_CurrentDialog.iSelectedItem = 0;
	}

	LeaveCriticalSection(&g_DialogCS);
}

void CDialogs::Render()
{
	EnsureDialogCS();
	EnterCriticalSection(&g_DialogCS);

	if (!m_CurrentDialog.bActive)
	{
		LeaveCriticalSection(&g_DialogCS);
		return;
	}

	switch (m_CurrentDialog.iStyle)
	{
		case DIALOG_STYLE_MSGBOX:
			CDialogMsgBox::Render(m_CurrentDialog);
			break;

		case DIALOG_STYLE_INPUT:
		case DIALOG_STYLE_PASSWORD:
			CDialogInput::Render(m_CurrentDialog);
			break;

		case DIALOG_STYLE_LIST:
			CDialogList::Render(m_CurrentDialog);
			break;
	}

	LeaveCriticalSection(&g_DialogCS);
}

void CDialogs::Close(int iResponse)
{
	EnsureDialogCS();
	EnterCriticalSection(&g_DialogCS);

	if (!m_CurrentDialog.bActive)
	{
		LeaveCriticalSection(&g_DialogCS);
		return;
	}

	bool isServer = m_CurrentDialog.bServer;
	int closedId = m_CurrentDialog.iDialogID;
	int selectedItem = m_CurrentDialog.iSelectedItem;
	std::string inputText = m_CurrentDialog.szInputBuffer;

	m_CurrentDialog.bActive = false;
	CMouse::SetEnabled(false);

	LeaveCriticalSection(&g_DialogCS);

	if (isServer)
	{
		OnClientDialogResponse(closedId, iResponse, selectedItem, inputText.c_str());
	}
	else
	{
		OnLocalDialogResponse(closedId, iResponse, selectedItem, inputText.c_str());
	}
}

void CDialogs::Hide()
{
	EnsureDialogCS();
	EnterCriticalSection(&g_DialogCS);

	if (!m_CurrentDialog.bActive)
	{
		LeaveCriticalSection(&g_DialogCS);
		return;
	}

	m_CurrentDialog.bActive = false;
	CMouse::SetEnabled(false);

	LeaveCriticalSection(&g_DialogCS);
}

void CDialogs::OnClientDialogResponse(int iDialogID, int iResponse, int iListItem, const char* szInputText)
{
	if (!pNetGame || !pNetGame->GetRakClient())
		return;

	RakNet::BitStream bsSend;
	WORD wDialogID = (WORD)iDialogID;
	BYTE byteResponse = (BYTE)iResponse;
	WORD wListItem = (WORD)iListItem;

	const char* text = szInputText ? szInputText : "";
	size_t len = strlen(text);
	if (len > 128) len = 128;
	BYTE byteInputLen = (BYTE)len;

	bsSend.Write(wDialogID);
	bsSend.Write(byteResponse);
	bsSend.Write(wListItem);
	bsSend.Write(byteInputLen);
	if (byteInputLen > 0)
	{
		bsSend.Write(text, byteInputLen);
	}

	pNetGame->GetRakClient()->RPC(RPC_DialogResponse, &bsSend, HIGH_PRIORITY, RELIABLE, 0, FALSE);
}

void CDialogs::OnLocalDialogResponse(int iDialogID, int iResponse, int iListItem, const char* szInputText)
{
	// Заглушка
}
