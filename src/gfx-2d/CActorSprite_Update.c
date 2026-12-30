/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern s32 gScreen;
extern s32 data_027e0004;

void CActorSprite_ReloadPalette(void *);
void CActorSprite_ReleasePaletteOnUpdate(void *);
void CActorSprite_UpdateAnim(void *);
void CActorSprite_UpdateScaleTween(void *);
s32 CActorSprite_FreeTiles(void *);

/* Sprite update: animation, movement of the offset (+0x68) and gradual scale change. */
s32 CActorSprite_Update(CActorSprite *self) {
    volatile s32 sp[15];
    s32 *words = (s32 *) self;
    s32 flags;
    s32 t;
    s32 v;

    flags = words[1];
    if (flags & 0x20) {
        if (flags & 0x1000) {
            if ((flags & 0x8000000) == 0) {
                CActorSprite_ReloadPalette(self);
            }
        } else {
            if ((flags & 0x8000000) != 0) {
                CActorSprite_ReleasePaletteOnUpdate(self);
            }
        }
    }
    if (!(data_027e0004 & (0x4000 << gScreen))) {
        if (flags & 0x1008) {
            if (!(flags & 0x2000000)) {
                CActorSprite_UpdateAnim(self);
                if (self->tweenFrames != 0) {
                    CActorSprite_UpdateScaleTween(self);
                }
                t           = words[0x1a];
                sp[2]       = t;
                words[0x18] = words[0x18] + t;
                t           = words[0x1b];
                sp[3]       = t;
                words[0x19] = words[0x19] + t;
                t           = words[0x18];
                sp[12]      = t;
                v           = words[0x14] + t;
                sp[0]       = v;
                sp[4]       = v;
                words[0x16] = v;
                t           = words[0x19];
                sp[13]      = t;
                v           = words[0x15] + t;
                sp[1]       = v;
                sp[5]       = v;
                words[0x17] = v;
            }
            if (data_027e0004 & (8 << gScreen)) {
                t           = words[0x16];
                sp[6]       = t;
                words[0x14] = t;
                t           = words[0x17];
                sp[7]       = t;
                words[0x15] = t;
            }
        } else {
            t           = words[0x14];
            sp[8]       = t;
            words[0x16] = t;
            t           = words[0x15];
            sp[9]       = t;
            words[0x17] = t;
        }
    } else {
        t           = words[0x14];
        sp[10]      = t;
        words[0x16] = t;
        t           = words[0x15];
        sp[11]      = t;
        words[0x17] = t;
    }
    if ((flags & 0x40000000) != 0) {
        return flags & 0x40000000;
    }
    return CActorSprite_FreeTiles(self);
}
