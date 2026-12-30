/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern u8 gMissions;
extern u8 gMissionDelays;
extern u8 gState;

/* Returns 1 if the delay before the next goal has elapsed: compares the time since +0x28 with the delay in seconds
 * from table gMissionDelays. */
s32 Goal_IsNextReady(GoalData *goals) {
    s32 missionNo;
    s32 nextIndex;
    s32 goalCount;
    s32 delay;
    s32 elapsed;

    missionNo = goals->mission;
    if (missionNo == 4) {
        return 0;
    }
    if (missionNo == 0 && (goals->goals[0] & 1) != 1) {
        return 1;
    }
    goalCount = ((u8 *) &gMissions)[missionNo * 0x114];
    nextIndex = goals->unk_24 + 1;
    if (nextIndex >= goalCount) {
        if (missionNo == 3) {
            return 1;
        }
        missionNo = missionNo + 1;
        nextIndex = 0;
    }
    delay   = *(s32 *) ((u8 *) &gMissionDelays + missionNo * 0x114 + nextIndex * 8);
    elapsed = *(s32 *) (*(u8 **) &gState + 0x4000 + 0x80c);
    elapsed = (s32) ((s64) elapsed - goals->lastGoalTime);
    return elapsed >= delay;
}
