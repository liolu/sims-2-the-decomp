/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
};

typedef struct {
    u8 pad[0x218];
    u16 flag : 1;
} Q;

typedef struct {
    u8 pad[4];
    Q *q;
    u8 pad2[0x20];
    s8 val;
} P;

extern "C" {
extern u32 gWorld;

void Bubble_Show(void *, void *, s32, s32, s32);
void *World_FindNearestActor(u32, void *, s32, s32, Fx32, s32, s32);
s32 CControllerManager_IsControllerActive(void *, s32, s32);
void CMessageControllerParams_Ctor(void *);
void Actor_PushController(void *, s32, void *, void *);
void ControllerParams_Dtor(void *);
void CAnimationControllerParams_Ctor(void *);
s32 CGoonController_GetSound(void *, s32);

/* Adds amount to the alert level (+0x28, max 40). When it crosses 10, shows a bubble, warns another enemy if
 * warnOthers is set, and returns 1. */
s32 CGoonController_AddAlert(P *self, s8 amount, s32 warnOthers) {
    u8 msgParams[0x1c];
    u8 animParams[0x3c];
    s32 alerted;
    s32 wasBelow;
    void *nearGoon;

    alerted  = 0;
    wasBelow = 0;
    if (self->val < 10) {
        wasBelow = 1;
    }
    self->val += amount;
    if (self->val >= 10 && wasBelow) {
        if (self->q->flag != 1) {
            Bubble_Show((u8 *) self->q + 0x214, self->q, 4, 2, 60);
        }
        if (warnOthers != 0) {
            nearGoon = World_FindNearestActor(gWorld, self->q, 2, -1, 0x2710000, 9, 1);
            if (nearGoon != 0 && CControllerManager_IsControllerActive((u8 *) nearGoon + 0xe0, 0x2f, 0) != 0) {
                CMessageControllerParams_Ctor(msgParams);
                *(void **) (msgParams + 0x18)                     = self->q;
                *(void **) (msgParams + 0x10)                     = nearGoon;
                ((CMessageControllerParams *) msgParams)->message = 0x22;
                Actor_PushController(self->q, 0x21, msgParams, self);
                ControllerParams_Dtor(msgParams);
            }
        }
        CAnimationControllerParams_Ctor(animParams);
        ((CAnimationControllerParams *) animParams)->animId  = 0x77;
        ((CAnimationControllerParams *) animParams)->soundId = CGoonController_GetSound(self, 4);
        Actor_PushController(self->q, 3, animParams, self);
        alerted = 1;
        ControllerParams_Dtor(animParams);
    }
    if (self->val > 40) {
        self->val = 40;
    }
    return alerted;
}
}
