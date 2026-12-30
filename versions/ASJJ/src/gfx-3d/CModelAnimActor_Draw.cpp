/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
};

struct G1 {
    u8 pad[0xfc];
    u32 f;
};

struct G2 {
    u8 pad[0x78c];
    u16 cnt;
};

struct Obj {
    u8 p0[4];
    u32 flags;
    u8 p8[4];
    u16 state;
    u8 pe[0x78 - 0xe];
    Vec3 f78;
    Vec3 f84;
    Vec3 pos;
    u8 m9c[0x30];
    Vec3 fcc;
    u8 pd8[4];
    u8 dc;
    u8 pdd[0x14c - 0xdd];
    u8 f14c[0x20d - 0x14c];
    u8 f20d;
    u8 f20e;
    u8 f20f;
    u8 f210;
};

extern "C" {
extern u8 data_027e1ec8;
extern G1 NNS_G3dGlb;
extern G2 *gRenderer;
extern void *gWorld;
extern u8 gRoomLights;

void NNS_G3dGlbPolygonAttr(s32, s32, s32, s32, s32, s32);
void World_ApplyRoomLight(void *, s32);
void Light_ApplyToActor(void *, void *);
void Render3D_ApplyLights(void *);
void NNS_G3dGlbSetBaseScale(void *);
void NNS_G3dGlbSetBaseTrans(void *);
void MTX_ScaleApply44(void *, void *, s32, s32, s32);
void Mtx_SetRotation(void *, void *);
void MTX_Identity44_(void *);
void MTX_Copy44To33_(void *, void *);
void Model_Draw(void *);

/* Draws the animated 3D model with its position, rotation, scale, three lights (+0x138) and alpha (+0x210). */
void CModelAnimActor_Draw(Obj *self) {
    Vec3 *q;
    Vec3 *w;
    u32 polyFlags;
    G2 *renderer;
    u16 polygonId;

    if ((self->flags & 1) != 1) {
        return;
    }
    if (self->f20d != 0 && self->f20f != 0) {
        return;
    }
    polyFlags = 0;
    if (!(self->flags & 0x400)) {
        polyFlags |= 0x8000;
    }
    polygonId = gRenderer->cnt;
    NNS_G3dGlbPolygonAttr(0xf, 0, self->pos.x < Fx32(0) ? 1 : 2, polygonId, self->f210, polyFlags);
    renderer = gRenderer;
    renderer->cnt++;
    if (renderer->cnt > 0x3f) {
        renderer->cnt = 0;
    }
    if (self->flags & 0x10000) {
        World_ApplyRoomLight(gWorld, 2);
    } else if (self->state == 3) {
        World_ApplyRoomLight(gWorld, 1);
    } else {
        World_ApplyRoomLight(gWorld, 0);
        Light_ApplyToActor(&gRoomLights, self);
    }
    Render3D_ApplyLights(gRenderer);
    NNS_G3dGlbSetBaseScale(&self->pos);
    NNS_G3dGlbSetBaseTrans(&self->f78);
    if (self->dc == 1) {
        self->dc = 0;
        MTX_Identity44_(self->m9c);
        q = &self->pos;
        MTX_ScaleApply44(self->m9c, self->m9c, q->x.v, q->y.v, q->z.v);
        Mtx_SetRotation(self->m9c, &self->f84);
        w           = &self->f78;
        self->fcc.x = w->x;
        self->fcc.y = w->y;
        self->fcc.z = w->z;
    }
    MTX_Copy44To33_(self->m9c, &data_027e1ec8);
    NNS_G3dGlb.f = NNS_G3dGlb.f & ~0xa4;
    Model_Draw(self->f14c);
}
}
