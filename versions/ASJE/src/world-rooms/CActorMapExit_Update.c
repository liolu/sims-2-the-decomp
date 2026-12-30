/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK CActorMapExit_PlayStateSound(void *);
M2C_UNK Actor_PlayAnim(void *, u16, M2C_UNK, M2C_UNK, s32);
M2C_UNK CModelAnimActor_UpdateOcclusionFade(void *);
M2C_UNK CActorMapExit_ReadBoxTest(void *);
void CActorMapExit_StartBoxTest(void *);
void CModelAnimActor_Update(void *);
extern s32 gFxZero;

/* Runs the door: states 0 closed, 1 closing, 2 open, 3 opening (+0x211), with a timer of 0x1E frames at +0x212. */
void CActorMapExit_Update(CActorMapExit *self) {
    volatile s32 sp4;
    volatile s32 sp8;
    s32 value;
    s32 *p;
    u8 state;
    u16 animFlags;

    CActorMapExit_StartBoxTest(self);
    CModelAnimActor_Update(self);
    state = *((u8 *) &self->doorState);
    if (state == 1 || state == 3) {
        if (((u32) (self->animStatus << 31) >> 31) == 1) {
            sp4 = 0;
            sp8 = 0;
            p   = (s32 *) self->mainAnimObj;
            if (p != NULL) {
                value = *p;
            } else {
                value = gFxZero;
            }
            if (value != sp8) {
                *((u8 *) &self->doorState)  = 2;
                *((u8 *) &self->closeTimer) = 0x1E;
            } else {
                *((u8 *) &self->doorState) = 0;
                CActorMapExit_PlayStateSound(self);
            }
        }
    } else {
        if (*((u8 *) &self->closeTimer) != 0) {
            *((u8 *) &self->closeTimer) = *((u8 *) &self->closeTimer) - 1;
            if (*((u8 *) &self->closeTimer) == 0) {
                animFlags        = self->animStatus;
                self->animStatus = animFlags | 8;
                Actor_PlayAnim(self, 0x87, 0, 0, 1);
                *((u8 *) &self->doorState) = 1;
                CActorMapExit_PlayStateSound(self);
            }
        }
    }
    CActorMapExit_ReadBoxTest(self);
    CModelAnimActor_UpdateOcclusionFade(self);
}
