/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 FX_Div(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    s32 Int() const {
        return v >> 12;
    }
};

struct Ent {
    u8 *spr;
    void *pal;
    u32 f8;
    u16 t;
    u8 state;
    u8 pad;
};

struct Obj {
    u8 pad[0x28];
    Ent ent[3];
    u8 pad2[0xc9f4 - 0x28 - 0x30];
    u8 c9f4;
    u8 pad3[10];
    u8 c9ff;
};

extern "C" {
void CActorSprite_SetFrame(u8 *, u8);
void Palette_SetAnimationTime(void *, Fx32, s32);

/* Slowly damages the three organs, by 1 every 3 frames, and adapts their frame and palette to the value +0xC, from
 * 0 to 0xA00. */
void CAlienAutopsy_UpdateOrganDecay(Obj *self) {
    s32 i;
    if (self->c9f4 <= 2) {
        self->c9ff--;
    }
    for (i = 0; i < 3; i++) {
        if (self->ent[i].state != 5) {
            if (self->ent[i].t < 0xa00 && self->c9ff == 0) {
                self->ent[i].t++;
            }
            {
                Fx32 ratio = Fx32(self->ent[i].t << 12) / Fx32(0xa00000);
                CActorSprite_SetFrame(self->ent[i].spr, (ratio * Fx32(0x5000)).Int());
                Palette_SetAnimationTime(self->ent[i].pal, ratio, 0);
            }
        }
    }
    if (self->c9ff == 0) {
        self->c9ff = 3;
    }
}
}