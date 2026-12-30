/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02081f88Slot {
    s32 unk_00;
    u16 unk_04;
    u8 unk_06[3];
    u8 unk_09;
    u8 unk_0A[0x42];
} Func02081f88Slot;

typedef struct Func02081f88Obj {
    u8 unk_000[0xA38];
    Func02081f88Slot unk_A38[10];
} Func02081f88Obj;

/* Returns 1 if a quest with questId id questId is active for NPC npcId (-1 = any). */
s32 Npc_HasQuest(Func02081f88Obj *npcList, s32 questId, s32 npcId) {
    u8 i;

    for (i = 0; i < 10; i++) {
        if (npcList->unk_A38[i].unk_09 != 0 && questId == npcList->unk_A38[i].unk_00) {
            if (npcId == -1) {
                return 1;
            }
            if (npcId == npcList->unk_A38[i].unk_04) {
                return 1;
            }
        }
    }
    return 0;
}
