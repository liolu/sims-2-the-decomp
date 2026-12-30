/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void Actor_FacePosition(void *a, void *b, s32 c);
void Vec3_Length(void *a, void *b);
void Vec3_Normalize(void *a);
s32 FX_Div(s32 a, s32 b, s32 c);
void ModelAnim_Freeze(void *a);
void ModelAnim_Stop(void *a);
void Actor_PlayAnim(void *a, s32 b, s32 c, s32 d, s32 e);
s32 CActor_GetBasicAnim(void *a, s32 b);

/* Turns the actor toward the target point, computes the velocity and the number of frames of the trip (+0x50),
 * then starts the walk animation. */
void CMoveToController_OnActivate(CMoveToController *self) {
    u8 locals[0x70];
    CActor *walker;
    s32 stopDist;
    s32 speed;
    s32 d;
    s32 v;
    s32 *t;
    s32 f2;
    s32 posX;
    s32 posY;
    s32 posZ;
    s32 deltaY;
    s32 deltaZ;

    if (self->teleport != 0) {
        return;
    }
    Actor_FacePosition(self->actor, (u8 *) &self->targetX, 0);
    walker                   = self->actor;
    t                        = (s32 *) &walker->pos.x;
    posZ                     = t[2];
    *(s32 *) (locals + 0x38) = posZ;
    deltaZ                   = self->targetZ - posZ;
    posY                     = t[1];
    *(s32 *) (locals + 0x3C) = posY;
    deltaY                   = self->targetY - posY;
    posX                     = walker->pos.x;
    *(s32 *) (locals + 0x40) = posX;
    *(s32 *) (locals + 0x58) = self->targetX - posX;
    *(s32 *) (locals + 0x5C) = deltaY;
    *(s32 *) (locals + 0x60) = deltaZ;
    Vec3_Length(locals, locals + 0x58);

    stopDist                 = self->stopDistance;
    *(s32 *) (locals + 0x08) = stopDist;
    if (*(s32 *) locals > stopDist) {
        Vec3_Normalize(locals + 0x58);
        v                        = *(s32 *) (locals + 0x58);
        *(s32 *) (locals + 0x18) = v;
        self->velocityX          = v;
        v                        = *(s32 *) (locals + 0x5C);
        *(s32 *) (locals + 0x1C) = v;
        self->velocityY          = v;
        v                        = *(s32 *) (locals + 0x60);
        *(s32 *) (locals + 0x20) = v;
        self->velocityZ          = v;

        speed                    = self->speed;
        *(s32 *) (locals + 0x0C) = speed;
        stopDist                 = self->stopDistance;
        *(s32 *) (locals + 0x50) = stopDist;
        *(s32 *) (locals + 0x24) = stopDist;
        f2 = *(volatile s32 *) locals; // volatile: target reloads the frame word (ldr r1,[sp,#4]) before the compare
        d  = *(s32 *) locals - stopDist;
        if (d < speed) {
            *(s32 *) (locals + 0x28) = stopDist;
            d                        = f2 - stopDist;
            *(s32 *) (locals + 0x04) = d;
            *(s32 *) (locals + 0x10) = d;
            self->speed              = d;
        }

        speed                    = self->speed;
        *(s32 *) (locals + 0x54) = speed;
        *(s32 *) (locals + 0x44) = speed;
        *(s32 *) (locals + 0x48) = speed;
        *(s32 *) (locals + 0x4C) = speed;
        *(s32 *) (locals + 0x64) = (s32) ((((long long) self->velocityX * speed) + 0x800) >> 12);
        *(s32 *) (locals + 0x68) = (s32) ((((long long) self->velocityY * speed) + 0x800) >> 12);
        *(s32 *) (locals + 0x6C) = (s32) ((((long long) self->velocityZ * speed) + 0x800) >> 12);
        self->velocityX          = *(s32 *) (locals + 0x64);
        *(s32 *) (locals + 0x2C) = *(s32 *) (locals + 0x68);
        self->velocityY          = *(s32 *) (locals + 0x68);
        *(s32 *) (locals + 0x30) = *(s32 *) (locals + 0x6C);
        self->velocityZ          = *(s32 *) (locals + 0x6C);

        speed                    = self->speed;
        *(s32 *) (locals + 0x14) = speed;
        stopDist                 = self->stopDistance;
        d                        = *(s32 *) locals - stopDist;
        *(s32 *) (locals + 0x34) = stopDist;
        v                        = FX_Div(d, speed, stopDist);
        self->framesLeft         = (u16) (v >> 12);

        if (self->keepAnim != 0) {
            return;
        }
        walker = self->actor;
        if (((u32) (walker->unk_1F8 << 31) >> 31) == 1) {
            return;
        }
        ModelAnim_Freeze((u8 *) &walker->model);
        ModelAnim_Stop((u8 *) &self->actor->model);
        v = self->walkAnim;
        if (v != 0x135) {
            Actor_PlayAnim(self->actor, v, 0, 1, 0);
            return;
        }
        if (self->useCharacterAnims != 0) {
            v = CActor_GetBasicAnim(self->actor, 0);
            Actor_PlayAnim(self->actor, v, 0, 1, 0);
            return;
        }
        Actor_PlayAnim(self->actor, 3, 0, 1, 0);

    } else {
        self->framesLeft = 0;
    }
}
