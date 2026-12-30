/* compiler: 1.2/sp2p3 -pragma "opt_propagation off" */
#include "game.h"
#include "m2c.h"

extern void *gState;
extern void *gGame;
extern u8 gMissions;

s32 Music_PlayJingle(s32);
void Mem_Set(void *, s32, s32);

/* Completes goal goal (bit 2) and shows text 0x991; if the whole mission is done, text 0x992 and moves to the next
 * mission. script = script run on closing. */
void Goal_Complete(u8 *goals, s32 goal, s8 script) {
    s32 nextMission;
    u8 *goalFlags;
    u8 missionNo;
    s32 goalIndex;
    u8 curMission;
    s32 k;
    u8 *popup;
    s32 complete;
    s32 offset;
    u8 *entry;
    s32 _crt;

    if (((GoalData *) goals)->mission == 4) {
        return;
    }
    if ((*(u8 *) (goals + goal + 1) & 2) != 2) {
        ((GoalData *) goals)->unk_24       = ((GoalData *) goals)->unk_24 + 1;
        ((GoalData *) goals)->lastGoalTime = ((GameState *) gState)->now;
    }
    goalFlags                         = ((GoalData *) goals)->goals;
    goalFlags[goal]                   = goalFlags[goal] | 2;
    ((CPopupManager *) gGame)->unk_18 = script;
    missionNo                         = ((GoalData *) goals)->mission;
    if (missionNo == 4) {
        complete = 1;
    } else {
        offset   = missionNo * 0x114;
        complete = 0;
        if ((s32) (&gMissions)[offset] > 0) {
            entry     = (u8 *) ((u32) &gMissions + offset);
            offset    = entry[1];
            goalIndex = offset;
            do {
                if ((*(u8 *) (goals + goalIndex + 1) & 1) != 1) {
                    complete = 0;
                    goto done;
                }
                if ((*(u8 *) (goals + (complete + offset) + 1) & 2) != 2) {
                    complete = 0;
                    goto done;
                }
                complete++;
                goalIndex++;
            } while (complete < entry[0]);
        }
        complete = 1;
    }
done:
    if (complete != 0) {
        Music_PlayJingle(0x18);
        popup                                                   = gGame;
        ((CPopupManager *) popup)->pendingPopupText             = 0x992;
        ((CPopupManager *) popup)->pendingPopupTitle            = -1;
        *(u8 *) &((CPopupManager *) popup)->pendingPopupButtons = 0;
        curMission                                              = ((GoalData *) goals)->mission;
        if (curMission >= 5) {
            return;
        }
        nextMission = curMission + 1;
        Mem_Set(((GoalData *) goals)->goals, 0, 0x22);
        ((GoalData *) goals)->unk_23  = 0;
        ((GoalData *) goals)->unk_24  = 0;
        ((GoalData *) goals)->mission = nextMission;
    } else {
        Music_PlayJingle(0x18);
        popup                                                   = gGame;
        ((CPopupManager *) popup)->pendingPopupText             = 0x991;
        ((CPopupManager *) popup)->pendingPopupTitle            = -1;
        *(u8 *) &((CPopupManager *) popup)->pendingPopupButtons = 0;
    }
}
