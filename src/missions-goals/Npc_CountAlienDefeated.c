/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK Npc_CompleteAlienQuest(s32);
extern GameWorld *gWorld;

/* Removes one alien from the type 3 quests of the current room; at zero, calls the quest completion. */
void Npc_CountAlienDefeated(s32 npcList) {
    s32 quest;
    u16 remaining;
    u8 slot;

    slot = 0;
    do {
        quest = (slot * 0x4C) + npcList;
        if ((M2C_FIELD(quest, u8 *, 0xA41) != 0) && (M2C_FIELD(quest, s32 *, 0xA44) == 3) &&
            (M2C_FIELD(quest, u16 *, 0xA3E) == gWorld->roomId)) {
            remaining = M2C_FIELD(quest, u16 *, 0xA48);
            if (remaining != 0) {
                M2C_FIELD(quest, u16 *, 0xA48) = (u16) (remaining - 1);
                if (M2C_FIELD(quest, u16 *, 0xA48) == 0) {
                    Npc_CompleteAlienQuest(npcList);
                }
            }
        }
        slot += 1;
    } while ((u32) slot < 0xAU);
}
