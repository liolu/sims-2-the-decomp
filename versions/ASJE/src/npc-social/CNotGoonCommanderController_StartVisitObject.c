/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 gWorld;
s32 World_PickRandomActor(s32, s32, s32, s32);
void CControllerManager_KillChildren(void *, void *);
void CAnimationControllerParams_Ctor(void *);
void Actor_PushController(s32, s32, void *, void *);
void CWaypointControllerParams_Ctor(void *);
void ControllerParams_Dtor(void *);

typedef struct {
    volatile s32 m[5];
    struct {
        u8 a[0x10];
        s32 k;
        u8 b[0x1c];
        u16 h;
        u8 c[0xa];
    } o1;
    struct {
        u8 a[0x10];
        s32 x, y;
        volatile s32 z;
        u8 b[0x8];
        s32 c;
        u8 d[0x10];
    } o2;
} FR;

/* Picks a random nearby object (+0x44), walks to it and plays animation 0x55 with sound 0x246. */
void CNotGoonCommanderController_StartVisitObject(CNotGoonCommanderController *self) {
    FR frame;
    s32 world;
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 *objectPos;
    s32 speed;

    world = *(s32 *) &gWorld;
    *(s32 *) ((u8 *) ((CController *) self) + 0x44) =
        World_PickRandomActor(world, (s32) ((CController *) self)->actor, 0xb, -1);
    if ((s32) self->targetObject == 0) {
        return;
    }
    CControllerManager_KillChildren((void *) ((s32) self->actor + 0xe0), self);
    CAnimationControllerParams_Ctor(&frame.o1);
    frame.o1.h = 0x55;
    frame.o1.k = 0x246;
    Actor_PushController((s32) self->actor, 3, &frame.o1, self);
    CWaypointControllerParams_Ctor(&frame.o2);
    speed      = 0xc000;
    objectPos  = (u8 *) &self->targetObject->pos.x;
    posX       = *(s32 *) objectPos;
    frame.m[2] = posX;
    frame.o2.x = posX;
    posY       = *(s32 *) (objectPos + 4);
    frame.m[3] = posY;
    frame.o2.y = posY;
    posZ       = *(s32 *) (objectPos + 8);
    frame.m[4] = posZ;
    frame.o2.z = posZ;
    frame.m[0] = speed;
    frame.m[1] = speed;
    frame.o2.c = speed;
    Actor_PushController((s32) self->actor, 0x1b, &frame.o2, self);
    ControllerParams_Dtor(&frame.o2);
    ControllerParams_Dtor(&frame.o1);
}
