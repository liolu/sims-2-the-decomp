/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef void (*FnV)(void);

extern u8 gPiratePlankStages;
extern s32 gScreen;

/* Moves cards +0x338 and pirate +0x34C (velocity, gravity), counts down +0x2E8 and calls stage +0x2EE of table
 * gPiratePlankStages. */
void CPirateCards_UpdateWalkPlank(CPirateCards *self) {
    volatile s32 st[13];
    u8 i;
    enum {
        ZZ = 0
    } zero;
    s32 t;
    u8 *sprite;
    enum {
        KV = 0xC8000
    } kk;
    enum {
        KW = 0xC8000
    } k2;

    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    i = 0;
    do {
        sprite = *(u8 **) ((u8 *) self + (i << 2) + 0x338);
        if (sprite != NULL) {
            t                        = *(s32 *) (sprite + 0x60);
            st[4]                    = t;
            *(s32 *) (sprite + 0x50) = *(s32 *) (sprite + 0x50) + t;
            sprite                   = *(u8 **) ((u8 *) self + (i << 2) + 0x338);
            t                        = *(s32 *) (sprite + 0x64);
            st[5]                    = t;
            *(s32 *) (sprite + 0x54) = *(s32 *) (sprite + 0x54) + t;
        }
        i = (i + 1) & 0xFF;
    } while (i < 5);

    sprite = self->effectSprite;
    if (sprite != NULL) {
        t                        = *(s32 *) (sprite + 0x6C);
        st[6]                    = t;
        zero                     = 0;
        *(s32 *) (sprite + 0x64) = *(s32 *) (sprite + 0x64) + t;
        st[0]                    = zero;
        st[7]                    = zero;
        sprite                   = self->effectSprite;
        if (*(s32 *) (sprite + 0x6C) == zero || (kk = 0xC8000, st[1] = kk, st[8] = kk, *(s32 *) (sprite + 0x54) <= kk)) {
            t                        = *(s32 *) (sprite + 0x60);
            st[9]                    = t;
            *(s32 *) (sprite + 0x50) = *(s32 *) (sprite + 0x50) + t;
        }
        sprite                   = self->effectSprite;
        k2                       = 0xC8000;
        t                        = *(s32 *) (sprite + 0x64);
        st[10]                   = t;
        *(s32 *) (sprite + 0x54) = *(s32 *) (sprite + 0x54) + t;
        st[2]                    = k2;
        st[11]                   = k2;
        sprite                   = self->effectSprite;
        if (*(s32 *) (sprite + 0x50) > k2) {
            st[3]                    = 0;
            st[12]                   = 0;
            *(s32 *) (sprite + 0x60) = 0;
        }
    }
    if (self->animTimer > 0) {
        self->animTimer = self->animTimer - 1;
    }
    ((FnV *) &gPiratePlankStages)[self->effectStage]();
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}
