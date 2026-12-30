/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02018520Fx {
    s32 v;
} Func02018520Fx;

typedef struct Func02018520Obj {
    u8 unk_00[0x18];
    u16 unk_18;
    u8 unk_1A[0x50 - 0x1A];
    s32 unk_50;
    s32 unk_54;
} Func02018520Obj;

static inline void Func02018520Init(Func02018520Fx *p, s32 v) {
    p->v = v;
}

static inline s32 Func02018520Get(Func02018520Fx b) {
    return b.v;
}

/* Places text sprite self so that it is horizontally centred on point (centerX, centerY). */
void CActorSprite_CenterTextAt(u8 *self, s32 centerX, s32 centerY) {
    Func02018520Obj *obj = (Func02018520Obj *) self;
    Func02018520Fx x;
    Func02018520Fx y;
    s32 fxLeft;
    s32 fxTop;
    u32 width;

    width  = obj->unk_18;
    fxLeft = centerX - (s32) (width >> 1);
    fxLeft = fxLeft << 12;
    fxTop  = centerY << 12;
    Func02018520Init(&x, fxLeft);
    obj->unk_50 = Func02018520Get(x);
    Func02018520Init(&y, fxTop);
    obj->unk_54 = Func02018520Get(y);
}
