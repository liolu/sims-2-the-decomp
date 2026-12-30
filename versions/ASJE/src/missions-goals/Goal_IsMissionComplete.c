/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern u8 gMissions;

/* Returns 1 if all goals of the current mission are unlocked and completed, according to table gMissions (0x114
 * bytes per mission: count, first goal). */
s32 Goal_IsMissionComplete(u8 *goals) {
    volatile s32 unk_00;
    s32 goalIndex;
    s32 count;
    s32 offset;
    u8 *entry;
    u8 missionNo;

    missionNo = ((GoalData *) goals)->mission;
    if (missionNo == 4) {
        return 1;
    }
    offset = missionNo * 0x114;
    count  = 0;
    if ((s32) (&gMissions)[offset] > 0) {
        entry     = (u8 *) ((u32) &gMissions + offset);
        offset    = entry[1];
        goalIndex = offset;
        do {
            if ((*(u8 *) (goals + goalIndex + 1) & 1) != 1) {
                return 0;
            }
            if ((*(u8 *) (goals + (count + offset) + 1) & 2) != 2) {
                return 0;
            }
            count++;
            goalIndex++;
        } while (count < entry[0]);
    }
    return 1;
}
