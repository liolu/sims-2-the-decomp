/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator+=(const Fx32 &b) {
        v += b.v;
        return *this;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 ax, s32 ay, s32 az) {
        x.v = ax;
        y.v = ay;
        z.v = az;
    }
};

struct Obj {
    u8 pad0[4];
    u32 flags;
    u8 pad8[4];
    u16 type;
    u8 padE[0x78 - 0xe];
    Vec3 pos;
};

struct Node {
    Obj *obj;
    Node *next;
};

struct Scene {
    u8 pad[4];
    s32 mode;
};

struct Game {
    u8 pad[0xda8];
    Scene *scene;
};

struct G1 {
    u8 pad[0xfc];
    u32 f;
};

extern "C" {
extern s32 gScreen;
extern Game *gGame;
extern u8 data_027e1ec8;
extern G1 NNS_G3dGlb;
extern u8 gVec3Zero;
extern u8 gVec3One;
extern s16 gSinTable[];
extern u8 gRoomLights;
extern Fx32 gFxPi;
extern u8 gShadowDisplayList;
void MTX_Identity33_(void *);
void NNS_G3dGlbSetBaseTrans(void *);
void NNS_G3dGlbSetBaseScale(void *);
void NNS_G3dGlbFlushP(void);
void NNS_G3dGeFlushBuffer(void);
Node *CListManager_GetHead(void *);
void Light_SumDirections(u8 *, Vec3 *, Vec3 *);
s32 FX_Atan2(s32, s32);
void G3_RotY(s32, s32);
void G3_RotX(s32, s32);
void MI_SendGXCommand(s32, void *, s32);
}

static inline s32 GetMode(void) {
    Game *g = gGame;
    return g->scene ? g->scene->mode : 0x32;
}

static inline Fx32 Atan2(Fx32 y, Fx32 x) {
    return Fx32(FX_Atan2(y.v, x.v));
}
static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(gSinTable[(Idx(a) >> 4) * 2]);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(gSinTable[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}
static inline void Translate(s32 x, s32 y, s32 z) {
    *(volatile s32 *) 0x04000470 = x;
    *(volatile s32 *) 0x04000470 = y;
    *(volatile s32 *) 0x04000470 = z;
}

/* Draws the round shadow (display list gShadowDisplayList) under characters with flag 0x800000, oriented by the
 * light; only in menus 2 and 9. */
extern "C" void ActorList_DrawShadows(void *actorList) {
    Node *node;
    if (gScreen != 0) {
        return;
    }
    if (GetMode() != 2 && GetMode() != 9) {
        return;
    }
    MTX_Identity33_(&data_027e1ec8);
    NNS_G3dGlb.f &= ~0xa4;
    NNS_G3dGlbSetBaseTrans(&gVec3Zero);
    NNS_G3dGlbSetBaseScale(&gVec3One);
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();
    *(volatile s32 *) REG_MTX_MODE     = 3;
    *(volatile s32 *) REG_MTX_IDENTITY = 0;
    *(volatile s32 *) REG_MTX_MODE     = 2;
    for (node = CListManager_GetHead(actorList); node != 0; node = node->next) {
        Obj *actor = node->obj;
        if ((actor->flags & 1) == 1 && (actor->type == 1 || actor->type == 2) && (actor->flags & 0x800000) == 0x800000) {
            Vec3 v(0, 0, 0);
            Light_SumDirections(&gRoomLights, &actor->pos, &v);
            Vec3 r(0, 0, 0);
            *(volatile s32 *) REG_MTX_PUSH = 0;
            Translate(actor->pos.x.v, actor->pos.y.v, actor->pos.z.v);
            r.x = Atan2(v.z, v.y);
            if (v.x != Fx32(0) || v.y != Fx32(0) || v.z != Fx32(0)) {
                r.x += gFxPi;
            }
            r.y = Atan2(v.x, v.z);
            if (v.z < Fx32(0)) {
                r.y += gFxPi;
            }
            G3_RotY(Sin(r.y).v, Cos(r.y).v);
            G3_RotX(Sin(r.x).v, Cos(r.x).v);
            Translate(0, -0x4800, 0);
            *(volatile s32 *) REG_DIF_AMB        = 0;
            *(volatile s32 *) REG_SPE_EMI        = 0;
            *(volatile s32 *) REG_TEXIMAGE_PARAM = 0;
            *(volatile s32 *) REG_POLYGON_ATTR   = 0x88071;
            *(volatile s32 *) REG_BEGIN_VTXS     = 0;
            MI_SendGXCommand(3, &gShadowDisplayList, 0x510);
            *(volatile s32 *) REG_END_VTXS       = 0;
            *(volatile s32 *) REG_DIF_AMB        = 0x8000;
            *(volatile s32 *) REG_SPE_EMI        = 0;
            *(volatile s32 *) REG_TEXIMAGE_PARAM = 0;
            *(volatile s32 *) REG_POLYGON_ATTR   = 0x10880b1;
            *(volatile s32 *) REG_BEGIN_VTXS     = 0;
            MI_SendGXCommand(3, &gShadowDisplayList, 0x510);
            *(volatile s32 *) REG_END_VTXS = 0;
            *(volatile s32 *) REG_MTX_POP  = 1;
        }
    }
}
