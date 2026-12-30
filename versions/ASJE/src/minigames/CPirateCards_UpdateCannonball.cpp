/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VC0 {
    virtual void f0();
    virtual M2C_UNK f1();
};

extern "C" M2C_UNK CActorSprite_SetResource(...);
extern "C" void *CActorSprite_CtorAlloc(...);
extern "C" void *Mem_New(...);
extern "C" M2C_UNK CActorSprite_SetPaletteSlot(...);
extern "C" M2C_UNK Sound_Play(...);
extern "C" M2C_UNK data_0212f810;

/* When the cannonball reaches the top (y <= 5), places it on the opponent's score and replaces it with an
 * explosion with sound 0x120. */
extern "C" void CPirateCards_UpdateCannonball(CPirateCards *self) {
    volatile s32 fr[22];
    s32 v;
    enum {
        K5 = 0x5000
    } k, k2;
    u8 *ball;

    ball = self->effectSprite;
    if (ball == NULL) {
        return;
    }
    k     = K5;
    fr[2] = k;
    fr[9] = k;
    if (*(s32 *) (ball + 0x54) <= k) {
        Sound_Play(0x120);
        ball   = self->effectSprite;
        v      = *(s32 *) (ball + 0x50);
        fr[10] = v;
        fr[0]  = v;
        v      = *(s32 *) (ball + 0x54);
        fr[11] = v;
        fr[1]  = v;
        if (ball != NULL) {
            ((VC0 *) ball)->f1();
        }
        ball = (u8 *) Mem_New(0x74, 0, 4);
        if (ball != NULL) {
            ball = (u8 *) CActorSprite_CtorAlloc(ball, 0);
        }
        self->effectSprite = ball;
        CActorSprite_SetPaletteSlot(self->effectSprite, 4);
        CActorSprite_SetResource(self->effectSprite, &data_0212f810);
        ball                                 = self->effectSprite;
        *(s32 *) (ball + 4)                  = *(s32 *) (ball + 4) | 0x10;
        v                                    = fr[0];
        fr[12]                               = v;
        *(s32 *) (self->effectSprite + 0x50) = v;
        v                                    = fr[1];
        fr[13]                               = v;
        *(s32 *) (self->effectSprite + 0x54) = v;
        self->effectStage                    = 1;
    }
    k2     = K5;
    fr[3]  = k2;
    fr[14] = k2;
    ball   = self->effectSprite;
    v      = *(s32 *) (ball + 0x64);
    fr[20] = v;
    if (*(s32 *) (ball + 0x54) + v >= k2) {
        return;
    }
    fr[4]                  = k2;
    fr[15]                 = k2;
    *(s32 *) (ball + 0x54) = k2;
    if (self->curPlayer == 0) {
        fr[5]                                = 0xf0000;
        fr[16]                               = 0xf0000;
        *(s32 *) (self->effectSprite + 0x50) = 0xf0000;
    } else {
        fr[6]                                = 0x70000;
        fr[17]                               = 0x70000;
        *(s32 *) (self->effectSprite + 0x50) = 0x70000;
    }
    fr[7]                                = 0;
    fr[18]                               = 0;
    *(s32 *) (self->effectSprite + 0x60) = 0;
    fr[8]                                = 0;
    fr[19]                               = 0;
    *(s32 *) (self->effectSprite + 0x64) = 0;
}
