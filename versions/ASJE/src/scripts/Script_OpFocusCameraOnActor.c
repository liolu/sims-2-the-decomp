/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
extern GameWorld *gWorld;
s32 ScriptGroup_GetActor(s32, s32);
void Camera_FocusOnTarget(s32);

/* Script command 0x29: places the camera at (42, 50, -42) from actor (p2,p3) and makes it follow that actor. */
void Script_OpFocusCameraOnActor(u8 *context, u8 *params) {
    s32 actorAddr;
    s32 groupIndex;
    s32 actorIndex;

    groupIndex = params[2];
    actorIndex = params[3];
    if (groupIndex == 255) {
        actorAddr = (s32) gWorld->player;
    } else {
        actorAddr = *(s32 *) (context + 4);
        actorAddr = *(s32 *) (actorAddr + 40);
        actorAddr = ScriptGroup_GetActor(actorAddr + groupIndex * 8, actorIndex);
    }
    if (actorAddr == 0) {
        return;
    }
    Camera_FocusOnTarget(actorAddr + 120);
}
