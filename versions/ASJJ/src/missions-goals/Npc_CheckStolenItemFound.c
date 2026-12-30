/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
void Screen_PushCurrent(s32);
void CHudDisplay_ShowNotification(void *, s32, s32);
void Screen_PopCurrent(void);
extern u8 *gGame;
extern u8 *gState;

/* When item itemId enters the pockets, completes the matching stolen item quest (0x871): text 0x970 and a reward
 * of 50. */
void Npc_CheckStolenItemFound(NpcList *npcList, s32 itemId) {
    u8 slot;
    s32 zero;
    u8 *quest;
    CPopupManager *popup;
    GameState *base;
    u8 *moneyPtr;
    s32 amount;
    s32 hud;

    zero = 0;
    slot = 0;
    do {
        quest = (u8 *) npcList + slot * 0x4C;
        if (quest[0xA41] == 0) {
            goto next;
        }
        if (*(s32 *) (quest + 0xA44) != 6 && *(s32 *) (quest + 0xA44) != 8) {
            goto next;
        }
        if (*(s32 *) (quest + 0xA38) != 0x871) {
            goto next;
        }
        if (itemId != *(u16 *) (quest + 0xA48)) {
            goto next;
        }
        quest[0xA41]         = 0;
        npcList->questsDirty = 1;
        ((u8 *) popup)       = gGame;
        hud                  = (s32) popup->menuTop;
        Screen_PushCurrent(0);
        CHudDisplay_ShowNotification(((u8 *) hud) + 0x24, 0x970, 0x973);
        ((u8 *) base)     = gState;
        moneyPtr          = (u8 *) &base->money;
        amount            = *(s32 *) moneyPtr + 0x32;
        *(s32 *) moneyPtr = amount;
        amount            = *(s32 *) moneyPtr;
        if (amount > 0xF423F) {
            *(s32 *) moneyPtr = 0xF423F;
        } else if (amount < 0) {
            *(s32 *) moneyPtr = zero;
        }
        moneyPtr[0xC]           = 1;
        amount                  = *(s32 *) (moneyPtr + 4) + 0x32;
        *(s32 *) (moneyPtr + 4) = amount;
        amount                  = *(s32 *) (moneyPtr + 4);
        if (amount > 0xF423F || amount < 0) {
            *(s32 *) (moneyPtr + 4) = 0xF423F;
        }
        Screen_PopCurrent();
    next:
        slot = (u8) (slot + 1);
    } while (slot < 10);
}
