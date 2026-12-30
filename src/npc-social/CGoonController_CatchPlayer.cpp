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

struct Mode {
    u8 pad0[0x264];
    s32 cur;
    s32 prev;
};

extern "C" {

M2C_UNK CMessageControllerParams_Ctor(void *);
M2C_UNK CFailureControllerParams_Ctor(void *);
M2C_UNK CAnimationControllerParams_Ctor(void *);
M2C_UNK CControllerManager_KillChildren(void *, void *);
s32 CControllerManager_HasController(void *, s32, s32);
M2C_UNK Actor_PushController(s32, s32, void *, void *);
M2C_UNK ControllerParams_Dtor(void *);
void Actor_FacePosition(void *, Vec3 *, s32);
void Camera_OnStateChange(void);
s32 CGoonController_GetGoonType(void *);
void CGoonController_XizzleCatchPlayer(u8 *);
s32 CGoonController_GetSound(void *, s32);

extern GameWorld *gWorld;
extern Mode gCamera;

/* The enemy catches the player: camera state 3, animations 0x75 and 0x76, then failure controller 0x33 with cause
 * 0 (aliens) or 8. */
void CGoonController_CatchPlayer(u8 *self) {
    u8 msgParams[0x1C];
    Vec3 playerPos;
    u8 animParams[0x3C];
    u8 failParams[0x1C];
    u8 failParams2[0x1C];

    CControllerManager_KillChildren(((u8 *) ((CGoonController *) self)->actor) + 0xE0, self);
    ((CGoonController *) self)->caughtPlayer = 1;
    if (gCamera.cur != 3) {
        gCamera.prev = gCamera.cur;
        gCamera.cur  = 3;
        Camera_OnStateChange();
    }
    if (CControllerManager_HasController(((u8 *) gWorld->player) + 0xE0, 0x33, 0)) {
        return;
    }
    if (CGoonController_GetGoonType(self) == 4) {
        CGoonController_XizzleCatchPlayer(self);
        return;
    }
    CMessageControllerParams_Ctor(msgParams);
    ((CMessageControllerParams *) msgParams)->argument  = 0x11;
    ((CMessageControllerParams *) msgParams)->recipient = (s32) gWorld->player;
    ((CMessageControllerParams *) msgParams)->message   = 0x4B;
    playerPos                                           = *(Vec3 *) &gWorld->player->pos.x;
    Actor_FacePosition((void *) ((CGoonController *) self)->actor, &playerPos, 0);
    CAnimationControllerParams_Ctor(animParams);
    if (CGoonController_GetGoonType(self) != 3) {
        ((CAnimationControllerParams *) animParams)->animId  = 0x76;
        ((CAnimationControllerParams *) animParams)->soundId = CGoonController_GetSound(self, 0);
        Actor_PushController((s32) ((CGoonController *) self)->actor, 3, animParams, self);
    }
    ((CAnimationControllerParams *) animParams)->animId  = 0x75;
    ((CAnimationControllerParams *) animParams)->soundId = CGoonController_GetSound(self, 1);
    Actor_PushController((s32) ((CGoonController *) self)->actor, 3, animParams, self);
    ((CAnimationControllerParams *) animParams)->soundId = -1;
    if (CGoonController_GetGoonType(self) == 0 || CGoonController_GetGoonType(self) == 4) {
        CFailureControllerParams_Ctor(failParams);
        ((CFailureControllerParams *) failParams)->cause       = 0;
        ((CFailureControllerParams *) failParams)->destination = 0x11;
        Actor_PushController((s32) gWorld->player, 0x33, failParams, (void *) 0);
        ControllerParams_Dtor(failParams);
    } else {
        CFailureControllerParams_Ctor(failParams2);
        ((CFailureControllerParams *) failParams2)->cause       = 8;
        ((CFailureControllerParams *) failParams2)->destination = 0x11;
        Actor_PushController((s32) gWorld->player, 0x33, failParams2, (void *) 0);
        if (CGoonController_GetGoonType(self) != 3) {
            ((CAnimationControllerParams *) animParams)->animId = 0x14;
            Actor_PushController((s32) gWorld->player, 3, animParams, self);
            ((CAnimationControllerParams *) animParams)->animId = 0x13;
            Actor_PushController((s32) gWorld->player, 3, animParams, self);
        }
        ((CAnimationControllerParams *) animParams)->animId = 0x12;
        Actor_PushController((s32) gWorld->player, 3, animParams, self);
        ControllerParams_Dtor(failParams2);
    }
    ControllerParams_Dtor(animParams);
    ControllerParams_Dtor(msgParams);
}
}
