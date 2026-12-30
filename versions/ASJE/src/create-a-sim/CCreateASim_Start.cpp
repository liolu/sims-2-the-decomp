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
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 a, s32 b, s32 c) :
        x(a),
        y(b),
        z(c) {}
    Vec3(const Fx32 &a, const Fx32 &b, const Fx32 &c) :
        x(a),
        y(b),
        z(c) {}
    Vec3(Fx32 ax, Fx32 ay, Fx32 az, int) {
        Set(ax, ay, az);
    }
    void Set(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
    bool operator==(const Vec3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

extern "C" {
extern Fx32 gAngleZero;
}

struct Cam {
    Vec3 pos;
    Vec3 tgt;
    u8 pad18[0x64 - 0x18];
    u8 dirty;
    u8 pad65[0x24c - 0x65];
    Vec3 f24c;
    Vec3 f258;
    s32 state;
    s32 prev;
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos.Set(p.x, p.y, p.z);
            dirty = 1;
        }
    }
    void SetTarget(const Vec3 &p) {
        if (!(p == tgt)) {
            tgt.Set(p.x, p.y, p.z);
            dirty = 1;
        }
    }
    void SetF258(const Vec3 &v) {
        f258 = v;
    }
    void SetTargetXYZ(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        Vec3 t;
        t.Set(ax, ay, az);
        if (!(t == tgt)) {
            tgt.Set(t.x, t.y, t.z);
            dirty = 1;
        }
    }
};

struct Spr {
    u8 pad0[4];
    s32 flags;
    u8 pad8[0x50 - 8];
    Fx32 x;
    Fx32 y;
};

struct Game {
    u8 pad0[0x100];
    u8 f100[4];
};

struct Self {
    u8 pad0[0x50];
    Spr *a;
    Spr *b;
    u8 pad58[0x5c - 0x58];
    Vec3 pos;
};

extern "C" {
void Music_Play(s32);
void Render3D_SetVramMode(void *, s32, s32);
void Bg_ShowLayer(s32);
void Screen_SetDisplayBits(s32);
void Camera_OnStateChange(Cam *);
void RoomLight_Load(void *, s32);
void CCreateASim_CreateModels(Self *);
void *Mem_New(s32, s32, s32);
Spr *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_SetResource(Spr *, void *);
void CActorSprite_SetPaletteSlot(Spr *, s32);
void Screen_SetVideoModeAndReset(s32);
void CCreateASim_OpenPage(Self *);
void CCreateASim_LoadPageBackgrounds(Self *);
extern s32 gScreen;
extern void *gRenderer;
extern Cam gCamera;
extern Game *gWorld;
extern u8 data_ov003_0214f660[];
extern u8 data_ov003_0214f668[];

/* Starts Create-a-Sim: music 3, 3D scene and fixed camera on one screen, rotation arrows, then the first page on
 * the other screen. */
void CCreateASim_Start(Self *self) {
    void *alloc;

    Music_Play(3);
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    Render3D_SetVramMode(gRenderer, 3, 0x3000);
    Bg_ShowLayer(0);
    Screen_SetDisplayBits(0x1000);
    *(volatile u16 *) REG_BG0CNT = (*(volatile u16 *) REG_BG0CNT & ~3) | 1;
    Vec3 a(0, 0, 0);
    gCamera.f24c = a;
    Vec3 b(gAngleZero, gAngleZero, gAngleZero);
    gCamera.SetF258(b);
    gCamera.prev  = gCamera.state;
    gCamera.state = 1;
    Camera_OnStateChange(&gCamera);
    if (self->pos != gCamera.pos) {
        gCamera.pos.Set(self->pos.x, self->pos.y, self->pos.z);
        gCamera.dirty = 1;
    }
    Vec3 t(Fx32(-0xd6), gAngleZero, gAngleZero, 0);
    gCamera.SetTarget(t);
    RoomLight_Load(gWorld->f100, 0x21);
    CCreateASim_CreateModels(self);
    alloc = Mem_New(0x74, 0, 4);
    if (alloc != NULL) {
        alloc = CActorSprite_CtorAlloc(alloc, 0);
    }
    self->a = (Spr *) alloc;
    CActorSprite_SetResource(self->a, data_ov003_0214f660);
    self->a->flags |= 0x20010;
    self->a->x = Fx32(0);
    self->a->y = Fx32(0xbf000);
    alloc      = Mem_New(0x74, 0, 4);
    if (alloc != NULL) {
        alloc = CActorSprite_CtorAlloc(alloc, 0);
    }
    self->b = (Spr *) alloc;
    CActorSprite_SetResource(self->b, data_ov003_0214f668);
    self->b->flags |= 0x20010;
    self->b->x = Fx32(0xff000);
    self->b->y = Fx32(0xbf000);
    CActorSprite_SetPaletteSlot(self->a, 0);
    CActorSprite_SetPaletteSlot(self->b, 0);
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    CCreateASim_OpenPage(self);
    CCreateASim_LoadPageBackgrounds(self);
}
}
