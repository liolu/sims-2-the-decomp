/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02017E68Fx {
    s32 v;
} Func02017E68Fx;

typedef struct Func02017E68Vec {
    Func02017E68Fx x;
    Func02017E68Fx y;
} Func02017E68Vec;

typedef struct Func02017E68Obj {
    u8 unk_00[0x94];
    Func02017E68Fx unk_94;
    Func02017E68Fx unk_98;
    Func02017E68Fx unk_9C;
    Func02017E68Fx unk_A0;
    u8 unk_A4[4];
    u8 unk_A8;
} Func02017E68Obj;

static inline void Func02017E68Set(Func02017E68Fx *d, Func02017E68Fx s) {
    d->v = s.v;
}

static inline s32 Func02017E68Get(const Func02017E68Fx *p) {
    return p->v;
}

/* Sets the slider track: X limits (+0x94, +0x98), Y limits (+0x9C, +0xA0) and vertical flag (+0xA8 bit 0). */
void IActorStylusSlider_SetTrack(void *self, u8 trackFlags, Func02017E68Vec start, Func02017E68Vec end) {
    Func02017E68Obj *slider = (Func02017E68Obj *) self;

    slider->unk_A8 = trackFlags;
    if (slider->unk_A8 & 1) {
        if (Func02017E68Get(&start.y) < end.y.v) {
            Func02017E68Set(&slider->unk_94, start.x);
            slider->unk_98 = end.x;
            Func02017E68Set(&slider->unk_9C, start.y);
            slider->unk_A0 = end.y;
        } else {
            slider->unk_94 = end.x;
            Func02017E68Set(&slider->unk_98, start.x);
            slider->unk_9C = end.y;
            Func02017E68Set(&slider->unk_A0, start.y);
        }
    } else {
        if (Func02017E68Get(&start.x) < end.x.v) {
            Func02017E68Set(&slider->unk_94, start.x);
            slider->unk_98 = end.x;
            Func02017E68Set(&slider->unk_9C, start.y);
            slider->unk_A0 = end.y;
        } else {
            slider->unk_94.v = end.x.v;
            Func02017E68Set(&slider->unk_98, start.x);
            slider->unk_9C = end.y;
            Func02017E68Set(&slider->unk_A0, start.y);
        }
    }
}
