/* compiler: 1.2/sp2p3 -pragma "opt_strength_reduction off" */
#include "classes.h"
#include "m2c.h"

typedef struct {
    s32 v;
} W;

typedef struct G {
    u8 *p0;
    u8 pad[0x98];
    s32 x9c;
} G;

extern G gLoadSave;
extern u8 data_0211e854[];
extern u8 data_0211e8b4[];
extern u8 CArtButton_vtable[];

void *Mem_New(s32, s32, s32);
void IActorStylus_Ctor(void *, u16);
void IActorStylus_SetRegionBox(void *, W, W, W, s32);
void CActorSprite_SetResource(void *, void *);

/* Creates the 12 concept art thumbnails (4 per row); each bit of the u16 at +0xC of the current save header
 * unlocks a picture, otherwise a padlock is shown. */
void COptionPageConcept_Open(COptionPageConcept *self) {
    s32 fr[7];
    u16 unlockedBits;
    s32 i;
    s32 col;
    s32 row;
    s32 isUnlocked;
    u8 *thumbnail;
    u8 *resource;
    u32 x;

    *(u32 *) ((u8 *) self->titleActor + 4) |= 1;
    if (gLoadSave.x9c != -1) {
        unlockedBits = *(u16 *) (gLoadSave.p0 + 0xc);
    } else {
        unlockedBits = 0;
    }
    resource = data_0211e854;
    for (i = 0; i < 12; i++) {
        isUnlocked = (unlockedBits & (1 << i)) ? 1 : 0;
        thumbnail  = Mem_New(0x90, 0, 4);
        if (thumbnail != NULL) {
            IActorStylus_Ctor(thumbnail, (u16) i);
            *(u8 **) thumbnail          = CArtButton_vtable;
            thumbnail[0x8d]             = isUnlocked;
            x                           = *(u32 *) (thumbnail + 0x14);
            x                           = (x & ~0xf000) | ((((u16) i + 3) & 0xf) << 12);
            *(u32 *) (thumbnail + 0x14) = x;
            x                           = *(u32 *) (thumbnail + 0x14);
            x                           = (x & ~0xc00) | 0x400;
            *(u32 *) (thumbnail + 0x14) = x;
            fr[5]                       = 0x20000;
            fr[4]                       = 0x28000;
            fr[3]                       = 0;
            fr[2]                       = 0;
            IActorStylus_SetRegionBox(thumbnail, *(W *) &fr[2], *(W *) &fr[3], *(W *) &fr[4], 0x20000);
        }
        col = i & 3;
        row = i >> 2;
        if (isUnlocked) {
            CActorSprite_SetResource(thumbnail, resource);
        } else {
            CActorSprite_SetResource(thumbnail, data_0211e8b4);
        }
        fr[0]                                = (col * 0x30 + 0x39) << 12;
        fr[1]                                = (row * 0x28 + 0x49) << 12;
        *(s32 *) (thumbnail + 0x50)          = fr[0];
        fr[6]                                = fr[1];
        *(s32 *) (thumbnail + 0x54)          = fr[6];
        *(u8 **) ((u8 *) self + 0xc + i * 4) = thumbnail;
        resource += 8;
    }
}
