#include "main.h"
#include "gui/hud/dialogs.h"
#include <stdio.h>

extern CGame* pGame;
extern GAME_SETTINGS tSettings;
extern CChatWindow *pChatWindow;
extern CFontRender *pDefaultFont;

CHelpDialog::CHelpDialog(IDirect3DDevice9 *pD3DDevice)
{
	m_pD3DDevice = pD3DDevice;
}

void CHelpDialog::Draw() {
    if (!CDialogs::IsActive()) {
        CDialogs::Show(
            1,
            DIALOG_STYLE_MSGBOX,
            "{FFFFFF}Controls and Hotkeys",
            "{B9C9BF}F1:\tShow this help window\n"
            "{B9C9BF}TAB:\tPlayer list (Scoreboard)\n"
            "{B9C9BF}F4:\tChange class on next spawn\n"
            "{B9C9BF}F5:\tNetwork traffic statistics\n"
            "{B9C9BF}F7:\tToggle chat display mode\n"
            "{B9C9BF}F8:\tTake a screenshot\n"
            "{B9C9BF}F9:\tToggle kill feed\n"
            "{B9C9BF}T / F6:\tOpen chat input line\n"
            "{B9C9BF}G:\tEnter vehicle as passenger",
            "Close"
        );
    }
}
