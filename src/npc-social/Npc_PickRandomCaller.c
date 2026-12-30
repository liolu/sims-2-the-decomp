/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 Random_Chance(s32);
s32 Npc_PickRandomGuest(u8 *, s32);
s32 Random_GetRange(s32, s32);

/* Picks an NPC other than excluded: a hotel guest in 95% of cases, else an ordinary NPC from 2 to 23 whose state
 * allows it. */
s32 Npc_PickRandomCaller(u8 *table, s32 excluded) {
    s32 picked;
    u8 skipCount;
    u8 i;
    s32 npcState;

    picked = 0x3F;
    if (Random_Chance(0x5F)) {
        picked = Npc_PickRandomGuest(table, excluded);
    }
    if (picked == 0x3F) {
        skipCount = Random_GetRange(0, 0x2A);
        i         = 0;
        while (picked == 0x3F) {
            npcState = *(s32 *) (table + i * 0x2C + 0x10);
            if (!(npcState == 1 || npcState == 2 || npcState == 6 || npcState == 7 || npcState == 8 || npcState == 0xB ||
                  npcState == 9 || npcState == 4 || i == excluded || i > 0x17 || i == 1 || i == 0)) {
                if (skipCount == 0) {
                    picked = i;
                    break;
                }
                skipCount = skipCount - 1;
            }
            i = i + 1;
            if (i >= 0x39) {
                i = 0;
            }
        }
    }
    return picked;
}
