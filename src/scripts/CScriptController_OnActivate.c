/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CWaypointControllerParams_Ctor(void *p);
void CGradualLookAtControllerParams_Ctor(void *p);
void ControllerParams_Dtor(void *p);
void CRunScriptControllerParams_Ctor(void *p);
s32 CActor_GetBasicAnim(void *o, s32 a);
void Actor_PushController(void *o, s32 a, void *p, void *b);
void Actor_PlayAnim(void *o, s32 a, s32 b, s32 c, s32 d);

typedef enum {
    MK = 0x3000
} MKE;

/* Depending on mode +0x3A: 1 walks to the point, 2 turns towards it then runs a script, 3 loops basic animation 1. */
void CScriptController_OnActivate(CScriptController *self) {
    u8 frame[0xe4];

    if (self->mode == 1) {
        s32 t;
        CWaypointControllerParams_Ctor(frame + 60);
        t                                                             = self->targetX;
        *(s32 *) (frame + 20)                                         = t;
        ((CWaypointControllerParams *) (frame + 0x3C))->unk_10        = t;
        t                                                             = self->targetY;
        *(s32 *) (frame + 24)                                         = t;
        ((CWaypointControllerParams *) (frame + 0x3C))->unk_14        = t;
        t                                                             = self->targetZ;
        *(s32 *) (frame + 28)                                         = t;
        ((CWaypointControllerParams *) (frame + 0x3C))->unk_18        = t;
        *(s32 *) (frame)                                              = 0x8000;
        *(s32 *) (frame + 8)                                          = 0x8000;
        ((CWaypointControllerParams *) (frame + 0x3C))->arrivalRadius = 0x8000;
        ((CWaypointControllerParams *) (frame + 0x3C))->walkAnim      = self->walkAnim;
        if (((CWaypointControllerParams *) (frame + 0x3C))->walkAnim == 0x3f) {
            MKE mk                                                = MK;
            t                                                     = (s32) (((s64) * (s32 *) (frame + 100) * mk + 0x800) >> 12);
            *(s32 *) (frame + 4)                                  = mk;
            *(s32 *) (frame + 12)                                 = mk;
            *(s32 *) (frame + 16)                                 = t;
            *(s32 *) (frame + 32)                                 = t;
            ((CWaypointControllerParams *) (frame + 0x3C))->speed = t;
        }
        Actor_PushController(self->actor, 0x1b, frame + 60, self);
        CGradualLookAtControllerParams_Ctor(frame + 112);
        t                                                            = self->targetX;
        *(s32 *) (frame + 36)                                        = t;
        ((CGradualLookAtControllerParams *) (frame + 0x70))->targetX = t;
        t                                                            = self->targetY;
        *(s32 *) (frame + 40)                                        = t;
        ((CGradualLookAtControllerParams *) (frame + 0x70))->targetY = t;
        t                                                            = self->targetZ;
        *(s32 *) (frame + 44)                                        = t;
        ((CGradualLookAtControllerParams *) (frame + 0x70))->targetZ = t;
        Actor_PushController(self->actor, 0x10, frame + 112, self);
        ControllerParams_Dtor(frame + 112);
        ControllerParams_Dtor(frame + 60);
    } else if (self->mode == 2) {
        s32 t;
        CRunScriptControllerParams_Ctor(frame + 160);
        ((CRunScriptControllerParams *) (frame + 0xA0))->scriptId = self->endScriptId;
        Actor_PushController(self->actor, 0x30, frame + 160, self);
        CGradualLookAtControllerParams_Ctor(frame + 180);
        t                                                            = self->targetX;
        *(s32 *) (frame + 48)                                        = t;
        ((CGradualLookAtControllerParams *) (frame + 0xB4))->targetX = t;
        t                                                            = self->targetY;
        *(s32 *) (frame + 52)                                        = t;
        ((CGradualLookAtControllerParams *) (frame + 0xB4))->targetY = t;
        t                                                            = self->targetZ;
        *(s32 *) (frame + 56)                                        = t;
        ((CGradualLookAtControllerParams *) (frame + 0xB4))->targetZ = t;
        Actor_PushController(self->actor, 0x10, frame + 180, self);
        ControllerParams_Dtor(frame + 180);
        ControllerParams_Dtor(frame + 160);
    } else if (self->mode == 3) {
        s32 t = CActor_GetBasicAnim(self->actor, 1);
        Actor_PlayAnim(self->actor, t, 1, 1, 0);
    }
}
