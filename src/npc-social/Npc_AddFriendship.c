/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern s32 gFriendshipThresholds;
extern GameState *gState;

/* Adds amount to the friendship (+0x1C, -100 to 100), one more if the aspiration is 2, then recomputes level +0x1B
 * with thresholds gFriendshipThresholds (-50, -30, -1, 30, 50, 75). */
void Npc_AddFriendship(u8 *npc, s32 amount) {
    s32 total;
    u8 *levelPtr;

    total = *(s8 *) (npc + 0x1C) + amount;
    if (gState->aspiration == 2) {
        total += 1;
    }
    if (total < -0x64) {
        total = -0x64;
    } else if (total > 0x64) {
        total = 0x64;
    }
    *(s8 *) (npc + 0x1C) = (s8) total;
    levelPtr             = npc + 0x1B;
    *levelPtr            = 0;
    while (npc[0x1B] < 6 && *(s8 *) (npc + 0x1C) > ((s32 *) &gFriendshipThresholds)[npc[0x1B]]) {
        *levelPtr = *levelPtr + 1;
    }
}
