/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct E {
    u16 id;
    u16 val;
    u16 pad;
} E;

typedef struct S8 {
    s32 a;
    u16 b;
} S8;

typedef struct O {
    u8 p0[4];
    u8 sub[0x58];
    u8 *res;
    u8 p60[8];
    E *ent;
    S8 f6c;
    S8 f74;
    S8 f7c;
    S8 arr[4];
    s32 fa4;
    s32 fa8;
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
} O;

extern void ModelAnimSlot_Load(void *, u16, void *, s32);
extern void NNS_G3dRenderObjAddAnmObj(void *, s32);
extern void ModelAnimSlot_Release(void *);
extern void NNS_G3dRenderObjRemoveAnmObj(void *, s32);

static inline s32 Find(O *o, u32 id) {
    s32 i;
    for (i = 0; i < o->count; i++) {
        if (id == o->ent[i].id) {
            return i;
        }
    }
    return o->count;
}

/* Plays the animation with id id (looping = loop, restart = restart, reversed = reversed). 0x74 = visibility, 0xC8
 * to 0xCB = extra layered animations. */
void ModelAnim_Play(O *anim, u32 id, u8 looping, s32 restart, u8 reversed) {
    E *animTable;
    s32 i;
    u8 *res;
    s32 n;
    s32 k;

    animTable = anim->ent;
    if (animTable == NULL) {
        return;
    }
    if (id == 0x74) {
        if (anim->b5) {
            return;
        }
        for (i = 0; i < anim->count; i++) {
            if (animTable[i].id == 0x74) {
                res = anim->res;
                ModelAnimSlot_Load(&anim->f7c, animTable[i].val, res + *(s32 *) (res + *(u16 *) (res + 0xE) + 0xC), 0);
                NNS_G3dRenderObjAddAnmObj(anim->sub, anim->f7c.a);
                anim->b5 = 1;
                return;
            }
        }
        return;
    }
    if (id >= 0xC8 && id <= 0xCB) {
        i = Find(anim, id);
        if ((u32) i >= (u32) anim->count) {
            return;
        }
        res = anim->res;
        k   = id - 0xC8;
        ModelAnimSlot_Load(&anim->arr[k], animTable[i].val, res + *(s32 *) (res + *(u16 *) (res + 0xE) + 0xC), 0);
        NNS_G3dRenderObjAddAnmObj(anim->sub, anim->arr[k].a);
        anim->b7 = 1;
        return;
    }
    anim->b2 = 1;
    anim->b0 = 0;
    if (restart == 0 && id == anim->last && reversed == anim->b3) {
        return;
    }
    if (anim->b2 != 0) {
        if (anim->b2 != 0) {
            if (anim->b6 == 1) {
                if (anim->f74.a != 0) {
                    NNS_G3dRenderObjRemoveAnmObj(anim->sub, anim->f74.a);
                    ModelAnimSlot_Release(&anim->f74);
                }
            } else {
                if (anim->f6c.a != 0) {
                    NNS_G3dRenderObjRemoveAnmObj(anim->sub, anim->f6c.a);
                    ModelAnimSlot_Release(&anim->f6c);
                }
            }
            anim->cur = 0xFFFF;
            anim->b2  = 0;
            anim->b0  = 1;
        }
    } else {
        if (anim->f74.a != 0) {
            NNS_G3dRenderObjRemoveAnmObj(anim->sub, anim->f74.a);
            ModelAnimSlot_Release(&anim->f74);
        }
    }
    anim->cur = Find(anim, id);
    if (anim->cur >= anim->count) {
        id        = 0;
        anim->cur = id;
    }
    anim->fa4  = 0;
    anim->b0   = 0;
    anim->b1   = looping;
    anim->b3   = reversed;
    anim->last = id;
    if (anim->b6 != 1 && anim->f6c.a != 0) {
        ModelAnimSlot_Release(&anim->f6c);
    } else if (anim->b6 == 1) {
        anim->f74.a = anim->f6c.a;
        anim->f74.b = anim->f6c.b;
    }
    res = anim->res;
    ModelAnimSlot_Load(&anim->f6c, anim->ent[anim->cur].val, res + *(s32 *) (res + *(u16 *) (res + 0xE) + 0xC), 1);
    if (anim->b6 == 1) {
        if (anim->f74.a != anim->f6c.a) {
            NNS_G3dRenderObjAddAnmObj(anim->sub, anim->f6c.a);
        }
    } else {
        NNS_G3dRenderObjAddAnmObj(anim->sub, anim->f6c.a);
    }
    anim->b2 = 1;
}
