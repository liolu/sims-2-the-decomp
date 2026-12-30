/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 h[10];
} T20;

s32 Actor_PlayAnim(u8 *, s32, s32, s32, s32);
s32 Random_Chance(s32);
s32 Random_GetUpTo(s32);
void ModelAnim_Queue(u8 *, u16);
extern u8 *gPad;
extern T20 gCreateASimIdleAnims;

/* Now and then plays on the displayed Sim one of ten animations (gCreateASimIdleAnims), after at least 350 frames,
 * then returns to animation 0. */
void CCreateASim_UpdateIdleAnim(CCreateASim *self) {
    T20 idleAnims;
    CActorHero *sim;

    idleAnims = gCreateASimIdleAnims;
    if (self->idleAnimPlaying != 0) {
        ((u8 *) sim) = *(u8 **) (((u8 *) self) + *(u16 *) (((u8 *) self) + 0x76) * 4 + 0x48);
        if (self->idleAnim == sim->anim && (((u32) (sim->unk_1F8 << 0x1F)) >> 0x1F) == 1) {
            Actor_PlayAnim(((u8 *) sim), 0, 1, 1, 0);
            self->idleAnim        = 0;
            self->idleAnimPlaying = 0;
        }
    } else if ((Random_Chance(1) != 0 || (*(u16 *) (gPad + 2) & 1)) && self->idleFrames > 0x15E) {
        self->idleFrames      = 0;
        self->idleAnim        = idleAnims.h[Random_GetUpTo(9)];
        self->idleAnimPlaying = 1;
        ModelAnim_Queue(*(u8 **) ((u8 *) self + self->gender * 4 + 0x48) + 0x14C, self->idleAnim);
    }
    self->idleFrames = self->idleFrames + 1;
}
