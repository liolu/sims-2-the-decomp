/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad[0x30];
    u16 a;
    u8 b;
    u8 c;
    u8 pad2[3];
    u8 d;
    u8 pad3[4];
} Blk;

s32 ScriptGroup_GetActor(void *);
void *CAnimationControllerParams_Ctor(void *);
void Actor_PushController(s32, s32, void *, s32);
void ControllerParams_Dtor(void *);
extern u8 gWorld;

/* Script command 0x0E: plays animation p2 of actor (p0,p1); p3, p4 and p5 set up its playback. */
void Script_OpPlayAnimation(u8 *context, u8 *params) {
    Blk animParams;
    u8 *world;
    s32 actorAddr;
    u8 groupIndex;

    groupIndex = params[0];
    *(volatile u8 *) (params + 1);
    if (groupIndex == 0xFF) {
        world     = *(u8 **) &gWorld;
        actorAddr = *(s32 *) (world + 0xF8);
    } else {
        actorAddr = ScriptGroup_GetActor(*(u8 **) (*(u8 **) (context + 4) + 0x28) + groupIndex * 8);
    }
    if (actorAddr == 0) {
        return;
    }
    CAnimationControllerParams_Ctor(&animParams);
    animParams.a = params[2];
    animParams.b = params[4];
    animParams.c = params[3];
    animParams.d = params[5];
    Actor_PushController(actorAddr, 3, &animParams, 0);
    ControllerParams_Dtor(&animParams);
}
