/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
};

extern "C" {

M2C_UNK CMessageControllerParams_Ctor(void *);
M2C_UNK CFailureControllerParams_Ctor(void *);
M2C_UNK CAnimationControllerParams_Ctor(void *);
M2C_UNK CGradualLookAtControllerParams_Ctor(void *);
M2C_UNK CAttachObjectControllerParams_Ctor(void *);
M2C_UNK CAttachedObjAnimControllerParams_Ctor(void *);
M2C_UNK CControllerManager_KillChildren(void *, void *);
M2C_UNK Actor_PushController(s32, s32, void *, void *);
M2C_UNK ControllerParams_Dtor(void *);
void Actor_FacePosition(void *, Vec3 *, s32);

extern GameWorld *gWorld;

/* Xizzle version of the player capture: laser pistol, animation 0xB3, sound 0x24D and failure controller 0x33 with
 * cause 0. */
void CGoonController_XizzleCatchPlayer(u8 *self) {
    u8 msgParams[0x1C];
    u8 failParams[0x1C];
    u8 animParams[0x3C];
    u8 lookParams[0x30];
    u8 attachParams[0x24];
    u8 objAnimParams[0x18];
    Vec3 playerPos;

    CMessageControllerParams_Ctor(msgParams);
    ((CMessageControllerParams *) msgParams)->argument  = 0x11;
    ((CMessageControllerParams *) msgParams)->recipient = (s32) gWorld->player;
    ((CMessageControllerParams *) msgParams)->message   = 0x4B;
    CFailureControllerParams_Ctor(failParams);
    ((CFailureControllerParams *) failParams)->cause       = 0;
    ((CFailureControllerParams *) failParams)->destination = 0x11;
    Actor_PushController((s32) gWorld->player, 0x33, failParams, (void *) 0);
    CAnimationControllerParams_Ctor(animParams);
    CGradualLookAtControllerParams_Ctor(lookParams);
    CAttachObjectControllerParams_Ctor(attachParams);
    CAttachedObjAnimControllerParams_Ctor(objAnimParams);
    CControllerManager_KillChildren(((u8 *) ((CGoonController *) self)->actor) + 0xE0, self);
    ((CAnimationControllerParams *) animParams)->animId = 0;
    Actor_PushController((s32) ((CGoonController *) self)->actor, 3, animParams, self);
    Actor_PushController((s32) ((CGoonController *) self)->actor, 0x22, attachParams, self);
    ((CAnimationControllerParams *) animParams)->animId  = 0xB3;
    ((CAnimationControllerParams *) animParams)->soundId = 0x24D;
    Actor_PushController((s32) ((CGoonController *) self)->actor, 3, animParams, self);
    ((CAttachedObjAnimControllerParams *) objAnimParams)->animId = 0xB3;
    Actor_PushController((s32) ((CGoonController *) self)->actor, 0x23, objAnimParams, self);
    ((CAttachObjectControllerParams *) attachParams)->unk_12 = 0x122;
    ((CAttachObjectControllerParams *) attachParams)->unk_10 = 0x123;
    Actor_PushController((s32) ((CGoonController *) self)->actor, 0x22, attachParams, self);
    ((CMessageControllerParams *) msgParams)->message = 0x24;
    Actor_PushController((s32) ((CGoonController *) self)->actor, 0x21, msgParams, self);
    ((CGradualLookAtControllerParams *) lookParams)->turnAnim    = 0x135;
    ((CGradualLookAtControllerParams *) lookParams)->targetActor = (s32) gWorld->player;
    Actor_PushController((s32) ((CGoonController *) self)->actor, 0x10, lookParams, self);
    playerPos = *(Vec3 *) &gWorld->player->pos.x;
    Actor_FacePosition((void *) ((CGoonController *) self)->actor, &playerPos, 0);
    ControllerParams_Dtor(objAnimParams);
    ControllerParams_Dtor(attachParams);
    ControllerParams_Dtor(lookParams);
    ControllerParams_Dtor(animParams);
    ControllerParams_Dtor(failParams);
    ControllerParams_Dtor(msgParams);
}
}
