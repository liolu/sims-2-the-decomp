/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VC0 {
    virtual void f0();
    virtual M2C_UNK f1();
};
struct VC1 {
    virtual void f0();
    virtual M2C_UNK f1();
};

extern "C" M2C_UNK Sound_Play(...);

/* When the cloud ends, shows the pirate, plays its voice according to its number +0x2EC (sounds 0x119-0x11F,
 * 0x22B, 0x123 for ghosts) and goes to stage 2. */
extern "C" void CPirateCards_UpdatePlankPuff(CPirateCards *self) {
    s16 temp_r0_2;
    s32 finished;
    void *puff;
    void *temp_r0_3;
    void *pirateSprite;

    puff = self->animSprites;
    if (M2C_FIELD(puff, s32 *, 4) & 0x400000) {
        finished = 1;
    } else {
        finished = 0;
    }
    if (finished == 0) {
        return;
    }
    if (puff != NULL) {
        if (puff != NULL) {
            ((VC0 *) (puff))->f1();
        }
        self->animSprites = 0;
    }
    pirateSprite                      = (void *) self->effectSprite;
    M2C_FIELD(pirateSprite, s32 *, 4) = (s32) (M2C_FIELD(pirateSprite, s32 *, 4) | 0x10);
    temp_r0_2                         = self->plankCardId;
    switch (temp_r0_2) {
        case 0:
            Sound_Play(0x119);
            break;
        case 1:
            Sound_Play(0x11E);
            break;
        case 2:
            Sound_Play(0x11B);
            break;
        case 3:
            Sound_Play(0x11C);
            break;
        case 4:
            Sound_Play(0x11A);
            break;
        case 5:
            Sound_Play(0x11F);
            break;
        case 6:
            Sound_Play(0x22B);
            break;
        case 7:
            Sound_Play(0x11D);
            break;
        default:
            Sound_Play(0x123);
            break;
    }
    self->animTimer   = 8;
    self->effectStage = 2;
    temp_r0_3         = self->animSprites;
    if (temp_r0_3 != NULL) {
        ((VC1 *) (temp_r0_3))->f1();
    }
    self->animSprites = 0;
}
