/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

M2C_UNK Screen_PopCurrent();
M2C_UNK Screen_PushCurrent(M2C_UNK);
M2C_UNK CHudDisplay_ShowNotification(s32, s32, s32);
extern CPopupManager *gGame;

/* Completes the first active quest with id questId and shows success text textId (-1 = none). */
void Npc_CompleteQuestById(s32 npcList, s32 questId, s32 textId) {
    s32 quest;
    s32 menuTop;
    u8 slot;
    s32 found;

    found = 0;
    slot  = 0;
loop_1:
    quest = (slot * 0x4C) + npcList;
    if ((M2C_FIELD(quest, u8 *, 0xA41) != 0) && (questId == M2C_FIELD(quest, s32 *, 0xA38))) {
        M2C_FIELD(quest, u8 *, 0xA41)   = 0U;
        found                           = 1;
        M2C_FIELD(npcList, s8 *, 0xD08) = 1;
    } else {
        slot += 1;
        if ((u32) slot < 0xAU) {
            goto loop_1;
        }
    }
    if (textId == -1) {
        return;
    }
    if (found == 0) {
        return;
    }
    menuTop = (s32) gGame->menuTop;
    Screen_PushCurrent(0);
    CHudDisplay_ShowNotification(menuTop + 0x24, textId, 0x973);
    Screen_PopCurrent();
}
