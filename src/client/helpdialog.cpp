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
            "{CCCCCC}F1:{FFFFFF}\tShow this help window\n"
            "{CCCCCC}TAB:{FFFFFF}\tPlayer list (Scoreboard)\n"
            "{CCCCCC}F4:{FFFFFF}\tChange class on next spawn\n"
            "{CCCCCC}F5:{FFFFFF}\tNetwork traffic statistics\n"
            "{CCCCCC}F7:{FFFFFF}\tToggle chat display mode\n"
            "{CCCCCC}F8:{FFFFFF}\tTake a screenshot\n"
            "{CCCCCC}F9:{FFFFFF}\tToggle kill feed\n"
            "{CCCCCC}T / F6:{FFFFFF}\tOpen chat input line\n"
            "{CCCCCC}G:{FFFFFF}\tEnter vehicle as passenger",
            "Close"
        );
    }
}
