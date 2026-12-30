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
    Fx32 operator-(const Fx32 &b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator+(const Fx32 &b) const {
        return Fx32(v + b.v);
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az, int) {
        x = ax;
        y = ay;
        z = az;
    }
    void Set(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
    bool operator==(const Vec3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

struct Cam {
    Vec3 pos;
    Vec3 tgt;
    u8 pad18[0x64 - 0x18];
    u8 dirty;
    void SetTarget(const Vec3 &p) {
        if (!(p == tgt)) {
            tgt.Set(p.x, p.y, p.z);
            dirty = 1;
        }
    }
};

struct Thing {
    u8 pad0[0x78];
    Cam cam;
};

struct Spr {
    u8 pad0[4];
    s32 flags;
};

struct VB {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
};

struct Pts {
    u8 p[10];
};

struct Pad {
    u16 cont;
    u16 trg;
};

struct Touch {
    u8 flags;
    u8 pad1[0x2a - 1];
    u16 x;
    u16 y;
};

struct Self {
    u8 pad0[0x48];
    Thing *things[2];
    Spr *a;
    Spr *b;
    VB *mode_obj;
    u8 pad5c[0x74 - 0x5c];
    u16 sel;
    u16 cur;
    u16 mode;
    u8 pad7a[0x81 - 0x7a];
    u8 busy;
};

extern "C" {
void Sound_Play(s32);
void CCreateASim_UpdateIdleAnim(Self *);
void CCreateASim_UpdateCameraZoom(Self *);
void CCreateASim_OpenPage(Self *);
void CCreateASim_LoadPageBackgrounds(Self *);
extern Pad *gPad;
extern Touch *gStylus;
extern Fx32 gAngle5Deg;
extern Pts data_ov003_021507f0;
}

static inline s32 HitTest(Self *self, s32 n, u8 *pts, s32 w, u16 h, u8 snd) {
    Touch *o;
    s32 i;
    s32 inside;
    u16 lo;
    u16 hi;
    u32 a;
    u32 b;
    u8 *p;
    o = gStylus;
    if (((u32) (*(u8 *) o << 27)) >> 31) {
        i = 0;
        if (n > 0) {
            lo = o->x;
            hi = o->y;
            do {
                p = pts + i * 2;
                b = p[1];
                a = pts[i * 2];
                if ((u32) lo >= a && (s32) lo < (s32) (a + w) && (u32) hi >= b && (s32) hi < (s32) (b + h)) {
                    inside = 1;
                } else {
                    inside = 0;
                }
                if (inside != 0) {
                    if (snd != 0) {
                        Sound_Play(0x161);
                    }
                    return i;
                }
                i++;
            } while (i < n);
        }
    }
    return -1;
}

/* Handles the five creation tabs, the zoom, the active page and the idle animation; L and R rotate the displayed
 * Sim. */
extern "C" void CCreateASim_Update(Self *self) {
    s32 tab;
    u16 pressed;

    if (self->busy) {
        CCreateASim_OpenPage(self);
        CCreateASim_LoadPageBackgrounds(self);
        return;
    }
    tab = -1;
    if (self->mode == 0) {
        Pts buf = data_ov003_021507f0;
        if ((s32) self->sel >= 5) {
            tab = -1;
        } else {
            tab = HitTest(self, 5, buf.p, 0x24, 0x1e, 1);
        }
    }
    if (tab != -1) {
        if (tab != self->sel) {
            self->sel  = tab;
            self->busy = 1;
            self->mode_obj->f2();
            return;
        }
    } else {
        if (self->mode != 0) {
            CCreateASim_UpdateCameraZoom(self);
        }
        self->mode_obj->f3();
        pressed = gPad->trg;
        if (pressed & 0x200) {
            self->a->flags &= ~1;
            Thing *t = self->things[self->cur];
            Fx32 dy  = t->cam.tgt.y - gAngle5Deg;
            Vec3 v(t->cam.tgt.x, dy, t->cam.tgt.z, 0);
            t->cam.SetTarget(v);
        } else if (pressed & 0x100) {
            self->b->flags &= ~1;
            Thing *t = self->things[self->cur];
            Fx32 dy  = t->cam.tgt.y + gAngle5Deg;
            Vec3 v(t->cam.tgt.x, dy, t->cam.tgt.z, 0);
            t->cam.SetTarget(v);
        }
    }
    CCreateASim_UpdateIdleAnim(self);
}
