/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 x;
    s32 y;
} Vec2;
typedef struct {
    s16 a;
    s16 b;
    u16 c;
} Ent;
typedef struct {
    Ent e[(0x132c) / 6];
} Scr;

typedef struct {
    u32 pad0 : 8;
    u32 mode : 2;
    u32 pad1 : 22;
} Bits;

typedef struct {
    u8 pad[0x10];
    Bits bits;
    u8 pad2[0x30 - 0x14];
    Vec2 size;
    u8 pad3[0x40 - 0x38];
    u16 c;
} Obj;

extern s32 gScreen;
extern Scr data_0213c018[];

u16 Oam_GetAffineIndex(void *);
s32 Oam_AllocAffineSlot(void);
void Oam_SetAffineIndex(void *, s32);

/* Sets the x scale (+0x30), y scale (+0x34) and angle (+0x40) of the sprite, reserving an affine slot if needed. */
void CActorSprite_SetScale(Obj *self, Vec2 scale, u16 c) {
    volatile Vec2 t;
    s16 a;
    s32 idx;
    s16 b;

    t.x          = scale.x;
    self->size.x = scale.x;
    t.y          = scale.y;
    self->size.y = scale.y;
    self->c      = c;
    if (self->bits.mode == 1 || self->bits.mode == 3) {
        idx = Oam_GetAffineIndex(&self->bits);
    } else {
        idx = Oam_AllocAffineSlot();
        Oam_SetAffineIndex(&self->bits, idx);
    }
    a = 0x100000 / ((s32 *) &scale)[0];
    b = 0x100000 / ((s32 *) &scale)[1];
    if (a == 0) {
        a = 1;
    }
    if (b == 0) {
        b = 1;
    }
    data_0213c018[gScreen].e[idx].a = a;
    data_0213c018[gScreen].e[idx].b = b;
    data_0213c018[gScreen].e[idx].c = c;
    if (self->bits.mode != 1 && self->bits.mode != 3) {
        self->bits.mode = 1;
    }
}
