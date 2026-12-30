/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    s32 v;
} W;
extern "C" {
s32 ScriptGroup_GetActor(s32, u8);
s32 Camera_StartLookTransition(void *, s32, W, u8);
extern u8 gCamera;
extern GameWorld *gWorld;

/* Script command 0x1A: moves the camera to actor (p4,p5) over 30 frames, then uses p6. */
void Script_OpPanCameraToActor(u8 *context, u8 *params) {
    s32 actorAddr;
    u8 groupIndex;
    u8 actorIndex;
    W duration;

    groupIndex = params[4];
    actorIndex = params[5];
    if (groupIndex == 0xFF) {
        actorAddr = (s32) gWorld->player;
    } else {
        actorAddr = ScriptGroup_GetActor(*(s32 *) (*(u8 **) (context + 4) + 0x28) + (groupIndex * 8), actorIndex);
    }
    if (actorAddr == 0) {
        return;
    }
    duration.v = 0x1E000;
    Camera_StartLookTransition(&gCamera, actorAddr + 0x78, duration, params[6]);
}
}
