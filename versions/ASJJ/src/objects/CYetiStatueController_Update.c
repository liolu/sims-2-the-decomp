/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Actor_PlayAnim(void *, u16, M2C_UNK, M2C_UNK, s32);
s32 Random_GetUpTo(s32);
extern u8 data_0211df48;

/* Animates the statue: about one chance in 10000 per frame to start the next animation of the 0x27 to 0x2A cycle
 * (table data_0211df48). */
void CYetiStatueController_Update(CYetiStatueController *self) {
    CActor *o;
    s32 nextStep;

    if (self->animStep & 1) {
        nextStep       = self->animStep + 1;
        self->animStep = (u8) (nextStep % 4);
        o              = self->actor;
        if (((u32) (o->unk_1F8 << 31) >> 31) != 1) {
            return;
        }
        Actor_PlayAnim(o, *(u16 *) ((u8 *) &data_0211df48 + self->animStep * 2), 0, 1, 0);
        return;
    }
    if (Random_GetUpTo(0x2710) != 0) {
        return;
    }
    nextStep       = self->animStep + 1;
    self->animStep = (u8) (nextStep % 4);
    Actor_PlayAnim(self->actor, *(u16 *) ((u8 *) &data_0211df48 + self->animStep * 2), 0, 1, 0);
}
