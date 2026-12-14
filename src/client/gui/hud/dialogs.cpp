#include "dialogs.h"
#include "dialogs/dialoginput.h"
#include "dialogs/dialoglist.h"
#include "mouse/mouse.h"
#include "../../main.h"
#include <cstring>

extern CChatWindow* pChatWindow;

DialogInfo CDialogs::m_CurrentDialog;

void CDialogs::Show(int id, int style, const char* szCaption, const char* szText, const char* szButton1, const char* szButton2)
{
	m_CurrentDialog.bActive = true;
	m_CurrentDialog.iDialogID = id;
	m_CurrentDialog.iStyle = style;
	m_CurrentDialog.sCaption = szCaption ? szCaption : "";
	m_CurrentDialog.sText = szText ? szText : "";
	m_CurrentDialog.sButton1 = szButton1 ? szButton1 : "";
	m_CurrentDialog.sButton2 = szButton2 ? szButton2 : "";

	memset(m_CurrentDialog.szInputBuffer, 0, sizeof(m_CurrentDialog.szInputBuffer));
	m_CurrentDialog.bInputFocused = false;
	m_CurrentDialog.iSelectedItem = 0;
	m_CurrentDialog.bSizeCalculated = false;

	CMouse::SetEnabled(true);
}

void CDialogs::Close(int iResponse)
{
	if (!m_CurrentDialog.bActive)
		return;

	int closedId = m_CurrentDialog.iDialogID;
	int selectedItem = m_CurrentDialog.iSelectedItem;
	std::string inputText = m_CurrentDialog.szInputBuffer;

	m_CurrentDialog.bActive = false;
	CMouse::SetEnabled(false);

	OnClientDialogResponse(closedId, iResponse, selectedItem, inputText.c_str());
}

void CDialogs::MoveSelection(int delta)
{
	if (!m_CurrentDialog.bActive || m_CurrentDialog.iStyle != DIALOG_STYLE_LIST)
		return;

	int count = CDialogList::GetItemsCount(m_CurrentDialog.sText);
	if (count <= 0)
		return;

	m_CurrentDialog.iSelectedItem += delta;
	if (m_CurrentDialog.iSelectedItem < 0)
		m_CurrentDialog.iSelectedItem = count - 1;
	else if (m_CurrentDialog.iSelectedItem >= count)
		m_CurrentDialog.iSelectedItem = 0;
}

void CDialogs::Render()
{
	if (!m_CurrentDialog.bActive)
		return;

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
}

void CDialogs::OnClientDialogResponse(int iDialogID, int iResponse, int iListItem, const char* szInputText)
{
	if (pChatWindow)
	{
		pChatWindow->AddDebugMessage("Dialog [%d] | Resp: %d | Item: %d | Input: %s",
			iDialogID, iResponse, iListItem, szInputText);
	}
}
