/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func0200be7cFx {
    s32 v;
} Func0200be7cFx;

typedef struct Func0200be7cObj {
    u8 unk_00[0x18];
    Func0200be7cFx unk_18;
    Func0200be7cFx unk_1C;
} Func0200be7cObj;

static inline void Func0200be7cInit(Func0200be7cFx *p, s32 v) {
    p->v = v;
}

static inline s32 Func0200be7cGet(Func0200be7cFx b) {
    return b.v;
}

/* Computes the min and max limits in x, y, z of the cylinder from its radius (+0x1C) and half height (+0x18). */
void CShapeCylinder_GetBounds(s32 *self, s32 *bounds) {
    Func0200be7cObj *o = (Func0200be7cObj *) self;
    Func0200be7cFx a;
    Func0200be7cFx b;
    Func0200be7cFx c;

    Func0200be7cInit(&a, -o->unk_1C.v);
    bounds[0] = Func0200be7cGet(a);
    bounds[1] = Func0200be7cGet(o->unk_1C);
    Func0200be7cInit(&b, -o->unk_18.v);
    bounds[2] = Func0200be7cGet(b);
    bounds[3] = Func0200be7cGet(o->unk_18);
    Func0200be7cInit(&c, -o->unk_1C.v);
    bounds[4] = Func0200be7cGet(c);
    bounds[5] = Func0200be7cGet(o->unk_1C);
}
