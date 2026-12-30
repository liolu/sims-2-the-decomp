/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
M2C_UNK ScriptSet_SpawnGroup(s32, u8);
M2C_UNK ScriptSet_RunScript(s32, u8);
void *CScene_GetScripts(s32);
extern GameWorld *gWorld;

/* When the player enters a trigger: spawns group +0x1D and runs script +0x1E of the room; only once (+0x1F) if
 * +0x1C is 0. */
void ZoneTrigger_Run(ZoneTrigger *zone) {
    u8 groupId;
    u8 scriptId;
    u8 *scripts;
    if (zone->mode == 0) {
        if (zone->hasRun == 1) {
            return;
        }
        zone->hasRun = 1;
    }
    scriptId = zone->scriptId;
    groupId  = zone->groupId;
    scripts  = CScene_GetScripts((s32) gWorld->scene);
    ScriptSet_SpawnGroup(*(s32 *) (scripts + 4) + 0x24, groupId);
    ScriptSet_RunScript(*(s32 *) (scripts + 4) + 0x24, scriptId);
}
