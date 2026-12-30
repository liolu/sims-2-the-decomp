/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CControllerManager_KillByType(u8 *, s32, s32);
void Game_OpenMenu(u8 *, s32, s32, s32, s32, s32);
s32 Random_Chance(s32);
u8 *ObjectDef_GetNpc(s32);
s32 Text_GetString(s32);
void Text_SetFirstString(s32);
void Game_ShowPopup(u8 *, s32, s32, s32, s32, s32);
void Npc_SetNextArrival(u8 *, s32);
extern u8 *gGame;
extern u8 *gWorld;
extern GameState *gState;
extern s32 gSpamNpcs[];

static inline void Close(void) {
    CControllerManager_KillByType(*(u8 **) (gWorld + 0xf8) + 0xe0, 8, 0);
    Game_OpenMenu(gGame, 0xc, 1, 0, 0, 0);
}

/* Spam menu update: after confirmation, a one in two chance to succeed (text 0x984, the NPC will come to the
 * hotel) or be caught (0x985); +0x70 = state, +0x6C = chosen NPC. */
void CSpamMenu_Update(CSpamMenu *self) {
    CPopupManager *popup;
    u8 wasClosed;

    ((u8 *) popup) = gGame;
    if (popup->popupId == 3) {
        wasClosed     = popup->unk_19;
        popup->unk_19 = 0;
        if (wasClosed != 0) {
            Close();
            return;
        }
    }
    if (self->state == 1) {
        if ((*(u32 *) (self->backButton + 4) & 0x400000) == 0x400000) {
            Close();
        }
        return;
    }
    if (self->state != 2) {
        return;
    }
    if ((*(u32 *) (self->sendButton + 4) & 0x400000) != 0x400000) {
        return;
    }
    ((u8 *) popup) = gGame;
    wasClosed      = popup->unk_19;
    popup->unk_19  = 0;
    if (wasClosed == 0) {
        return;
    }
    ((u8 *) popup) = gGame;
    switch (popup->popupId) {
        case 0:
            if (popup->popupResult == 0) {
                self->state = 0;
                return;
            }
            if (Random_Chance(0x32) != 0) {
                Text_SetFirstString(Text_GetString(*(u16 *) (ObjectDef_GetNpc(gSpamNpcs[self->selectedNpc]) + 8)));
                Game_ShowPopup(gGame, 0x984, -1, 0, 1, 1);
            } else {
                Game_ShowPopup(gGame, 0x985, -1, 0, 2, 1);
            }
            Npc_SetNextArrival(gState->npcs, gSpamNpcs[self->selectedNpc]);
            return;
        case 1:
            Close();
            return;
        case 2:
            Game_OpenMenu(((u8 *) popup), 0xc, 1, 1, 7, 0xe);
            break;
    }
}
