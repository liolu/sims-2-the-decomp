/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

struct VO {
    virtual void f0(s32 *p);
    virtual void f1(s32 *p);
    virtual void f2(s32 *p);
    virtual void f3(s32 *p);
    virtual void f4(s32 *p);
    virtual void f5(s32 *p);
};

extern "C" {
extern GameState *gState;
s32 Npc_HasQuest(void *, s32, s32);
u16 CListManager_GetCount(void *);
s32 **CListManager_GetNodeAt(void *, s32);
s32 Random_GetUpTo(u16);
s32 Random_GetRange(s32, u16);

/* Shuffles the deck with 300 random moves; if message 0x86A is active, puts 5 cards of pirate 0 and 3 of pirate 1
 * on top. */
void CPirateCards_ShuffleDeck(u8 *self) {
    s32 j;
    u8 stacked0;
    u8 stacked1;
    s32 *it2;
    s32 t;
    s32 i;
    s32 *it1;
    s32 k;
    s32 *it3;
    if (Npc_HasQuest(gState->npcs, 0x86a, -1) == 0 || ((CPirateCards *) self)->opponentMode != 0) {
        if (CListManager_GetCount(self + 0x24) <= 1) {
            return;
        }
        for (i = 0; i < 300; i++) {
            it1 = *CListManager_GetNodeAt(self + 0x24, Random_GetUpTo((u16) (CListManager_GetCount(self + 0x24) - 1)));
            ((VO *) (self + 0x24))->f3(it1);
            ((VO *) (self + 0x24))->f2(it1);
        }
        return;
    }
    if (CListManager_GetCount(self + 0x24) <= 1) {
        return;
    }
    stacked0 = 0;
    stacked1 = 0;
    for (j = 0; j < CListManager_GetCount(self + 0x24); j++) {
        it2 = *CListManager_GetNodeAt(self + 0x24, j);
        t   = *it2;
        if (t == 0 && stacked0 < 5) {
            stacked0++;
            ((VO *) (self + 0x24))->f3(it2);
            ((VO *) (self + 0x24))->f5(it2);
            j--;
        } else if (t == 1 && stacked1 < 3) {
            stacked1++;
            ((VO *) (self + 0x24))->f3(it2);
            ((VO *) (self + 0x24))->f5(it2);
            j--;
        }
    }
    for (k = 0; k < 300; k++) {
        it3 = *CListManager_GetNodeAt(self + 0x24, Random_GetRange(9, (u16) (CListManager_GetCount(self + 0x24) - 1)));
        ((VO *) (self + 0x24))->f3(it3);
        ((VO *) (self + 0x24))->f2(it3);
    }
}
}
