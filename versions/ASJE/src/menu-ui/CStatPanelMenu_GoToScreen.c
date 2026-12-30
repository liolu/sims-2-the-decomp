/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 gWorld[];
extern u8 gGame[];
extern u8 gState[];
void Sound_Play(s32);
void CControllerManager_KillByType(void *, s32, s32);
void Game_OpenMenu(void *, s32, s32, s32, s32, s32);
s32 Game_HasPendingPopup(void *);

/* Changes page (arg1 = 0 to 4) with a fade, or closes the panel if arg1 = 5; page 4 gives an outfit (text 0x996)
 * at 25 aliens, then at 25 bandits. */
void CStatPanelMenu_GoToScreen(CStatPanelMenu *self, s32 arg1) {
    u8 *save;
    u8 *popup;
    s32 saveFlags;

    if (arg1 == 5) {
        Sound_Play(0x274);
        CControllerManager_KillByType(*(u8 **) (*(u8 **) gWorld + 0xF8) + 0xE0, 8, 0);
        Game_OpenMenu(*(void **) gGame, 0xC, 1, 0, 0, 0);
        return;
    }
    self->page       = arg1;
    self->fadeState  = 1;
    self->fadeFrame  = 0;
    self->fadeLength = 0x10;
    if (self->page == 0) {
        Sound_Play(0x274);
    } else {
        Sound_Play(0x275);
    }
    if (self->page != 4) {
        return;
    }
    if (Game_HasPendingPopup(*(void **) gGame) != 0) {
        return;
    }
    save      = *(u8 **) gState;
    saveFlags = *(s32 *) save;
    if ((saveFlags & 0x20000) == 0 && *(s32 *) (save + 0x74) >= 0x19) {
        *(volatile s32 *) save |= 0x20000;
        popup                    = *(u8 **) gGame;
        *(s32 *) (popup + 0xE38) = 0x996;
        *(s32 *) (popup + 0xE3C) = -1;
        *(u8 *) (popup + 0xE40)  = 0;
        return;
    }
    if ((saveFlags & 0x40000) != 0) {
        return;
    }
    save = *(u8 *volatile *) gState;
    if (*(s32 *) (save + 0x78) < 0x19) {
        return;
    }
    *(volatile s32 *) save |= 0x40000;
    popup                    = *(u8 **) gGame;
    *(s32 *) (popup + 0xE38) = 0x996;
    *(s32 *) (popup + 0xE3C) = -1;
    *(u8 *) (popup + 0xE40)  = 0;
}
