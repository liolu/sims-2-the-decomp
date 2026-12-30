/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
};

struct S8 {
    s32 *a;
    u16 b;
};

struct O {
    u8 p0[4];
    u8 sub[0x58];
    u8 *res;
    u8 p60[8];
    u8 *ent;
    S8 f6c;
    S8 f74;
    S8 f7c;
    S8 arr[4];
    s32 fa4;
    Fx32 fa8;
    u16 b0 : 1;
    u16 b1 : 1;
    u16 b2 : 1;
    u16 b3 : 1;
    u16 b4 : 1;
    u16 b5 : 1;
    u16 b6 : 1;
    u16 b7 : 1;
    u16 rest : 8;
    u16 count;
    u16 cur;
    u16 last;
    u16 ids[5];
    u8 idx;
    u8 pending;
};

extern "C" {
extern Fx32 gFxOne;
bool ModelAnimSlot_Advance(S8 *, Fx32, s32);
void ModelAnim_Play(O *o, u32 id, u8 a2, s32 a3, u8 a4);
void NNS_G3dRenderObjRemoveAnmObj(void *, s32 *);
void ModelAnimSlot_Release(void *);

/* Advances the main animation, starts the next queued one at the end, blends with the old one in 4 steps and loops
 * the extra animations. */
void ModelAnim_Update(O *anim) {
    s32 i;
    S8 *slot;

    if (anim->b2) {
        Fx32 speed = anim->fa8;
        if (anim->b3 == 1) {
            speed = -speed;
        }
        anim->b0 = ModelAnimSlot_Advance(&anim->f6c, speed, anim->b1 == 1);
        if (anim->b0 && anim->pending != 0) {
            ModelAnim_Play(anim, anim->ids[anim->idx], 0, 1, 0);
            anim->idx++;
            anim->idx = anim->idx % 5;
            anim->pending--;
        }
        if (anim->b6 == 1) {
            if (anim->f74.a != 0) {
                if (anim->fa4 < 0x1000) {
                    anim->fa4 += 0x400;
                    anim->f74.a[1] = 0x1000 - anim->fa4;
                    anim->f6c.a[1] = anim->fa4;
                } else {
                    anim->f6c.a[1] = 0x1000;
                    NNS_G3dRenderObjRemoveAnmObj(anim->p0 + 4, anim->f74.a);
                    ModelAnimSlot_Release(&anim->f74);
                    anim->fa4 = 0;
                }
            } else {
                anim->f6c.a[1] = 0x1000;
            }
        }
    }
    if (anim->b7 == 1) {
        for (i = 0, slot = anim->arr; i < 4; i++, slot++) {
            if (anim->arr[i].a != 0) {
                ModelAnimSlot_Advance(slot, gFxOne, 1);
            }
        }
    }
}
}
