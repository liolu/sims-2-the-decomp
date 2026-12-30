/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void GPMenu_CTabRelations_ShowNpc(M2C_UNK);
M2C_UNK Sound_Play(M2C_UNK);

/* Touch on a portrait of the Relations tab: plays sound 0x159 and shows this character's sheet. */
void GPMenu_CNPCButton_OnTouchStart(s32 button) {
    s32 npcIndex;
    s32 pageStart;
    u16 slot;
    void *tab;

    Sound_Play(0x159);
    tab  = M2C_FIELD(button, void **, 0x90);
    slot = M2C_FIELD(button, u16 *, 0xA);
    if ((s32) slot >= (s32) M2C_FIELD(tab, s32 *, 0x1C)) {
        return;
    }
    pageStart = M2C_FIELD(tab, s32 *, 0x20);
    npcIndex  = pageStart + ((slot - pageStart) & 3);
    if (npcIndex == M2C_FIELD(tab, s32 *, 0x24)) {
        return;
    }
    M2C_FIELD(tab, s32 *, 0x24) = npcIndex;
    GPMenu_CTabRelations_ShowNpc((s32) tab);
}
