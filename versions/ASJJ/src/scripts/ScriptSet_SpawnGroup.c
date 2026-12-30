/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 *f;
    u8 *g;
} Ent;
typedef struct {
    Ent *list;
    u16 a;
    u16 cnt;
} Grp;

extern s32 (*data_0211e30c[])(u8 *, s32, s32);

void Screen_PushCurrent(s32);
void Screen_PopCurrent(void);

/* Spawns the actors of group group (from 1) of a script set; the first call always spawns group 1. */
void ScriptSet_SpawnGroup(u8 *scriptSet, u32 group) {
    Grp *groupPtr;
    u32 groupIndex;
    u16 k;
    u8 *spawnInfo;

    if (*(u16 *) (scriptSet + 0x18) == 0) {
        return;
    }
    if (scriptSet[0x23] == 1) {
        if (group <= 1) {
            return;
        }
    }
    groupIndex = (u16) (group - 1);
    if (scriptSet[0x23] == 0) {
        scriptSet[0x23] = 1;
        groupIndex      = 0;
    }
    if (groupIndex >= *(u16 *) (scriptSet + 0x18)) {
        return;
    }
    groupPtr = (Grp *) (*(u8 **) (scriptSet + 4) + groupIndex * 8);
    for (k = 0; k < groupPtr->cnt; k = (u16) (k + 1)) {
        if (groupPtr->list[k].f == 0) {
            spawnInfo = groupPtr->list[k].g;
            if (data_0211e30c[spawnInfo[6]] != 0) {
                Screen_PushCurrent(0);
                groupPtr->list[k].f = (u8 *) data_0211e30c[spawnInfo[6]](spawnInfo, (u16) (groupPtr->a + 1), (u16) (k + 1));
                Screen_PopCurrent();
                if (groupPtr->list[k].f != 0) {
                    groupPtr->list[k].f[8] = (u8) groupPtr->a;
                    groupPtr->list[k].f[9] = (u8) k;
                }
            }
        }
    }
}
