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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 &operator*=(Fx32 b) {
        *this = *this * b;
        return *this;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    void Copy(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
    Vec3 operator+(const Vec3 &b) const {
        return Vec3(x + b.x, y + b.y, z + b.z);
    }
    Vec3 &operator*=(const Fx32 &s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Mtx44;

extern "C" {
void Vec3_CopyCtor(Vec3 *, const Vec3 *);
void Rot3_CopyCtor(Vec3 *, const Vec3 *);
void Mtx_CtorEmpty(Mtx44 *);
void MTX_Identity44_(Mtx44 *);
void MTX_ScaleApply44(Mtx44 *, Mtx44 *, s32, s32, s32);
void Mtx_SetRotation(Mtx44 *, Vec3 *);
Vec3 Mtx_TransformPoint44(Mtx44 *, const Vec3 &);
}

struct Mtx44 {
    s32 m[4][4];
    void Identity() {
        MTX_Identity44_(this);
    }
    void Scale(const Vec3 &s) {
        MTX_ScaleApply44(this, this, s.x.v, s.y.v, s.z.v);
    }
    void Rotate(Vec3 *r) {
        Mtx_SetRotation(this, r);
    }
    void SetTrans(const Vec3 &p) {
        m[3][0] = p.x.v;
        m[3][1] = p.y.v;
        m[3][2] = p.z.v;
    }
};

struct Xform {
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    Mtx44 mtx;
    u8 dirty;

    Xform(const Vec3 &p, const Vec3 &r, const Vec3 &s) {
        Vec3_CopyCtor(&pos, &p);
        Rot3_CopyCtor(&rot, &r);
        Vec3_CopyCtor(&scale, &s);
        Mtx_CtorEmpty(&mtx);
        dirty = 1;
    }
    const Vec3 &GetPos() const {
        return pos;
    }
    const Vec3 &GetScale() const {
        return scale;
    }
    Mtx44 *GetMtx() {
        if (dirty == 1) {
            dirty = 0;
            mtx.Identity();
            mtx.Scale(GetScale());
            mtx.Rotate(&rot);
            mtx.SetTrans(GetPos());
        }
        return &mtx;
    }
};

struct Sub {
    s32 f0;
    s32 flags;
};

struct Ent {
    u8 pad0[0xa];
    u16 state;
    u8 pad0c[0x1c - 0xc];
    Sub *f1c;
    u8 pad20[0x78 - 0x20];
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    Mtx44 mtx;
    u8 dirty;
    u8 paddd[0x128 - 0xdd];
    u8 f128[4];
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos.Copy(p);
            dirty = 1;
        }
    }
    void SetX(const Fx32 &x) {
        SetPosX(x);
    }
    void SetPosX(Fx32 x) {
        SetPos(Vec3(x, pos.y, pos.z));
    }
    void SetZ(const Fx32 &z) {
        SetPosZ(z);
    }
    void SetPosZ(Fx32 z) {
        SetPos(Vec3(pos.x, pos.y, z));
    }
};

struct Grid {
    u8 cell[32][48];
    s32 f600;
    u8 f604;
    u8 f605;
    u8 f606;
};

struct Obj {
    void *vt;
    Ent *ent;
    u8 pad8[0x28 - 0x8];
    s32 idx;
    u8 f2c;
    u8 f2d;
    u8 pad2e[2];
    Grid *grid;
    u8 pad34[0x3c - 0x34];
    Vec3 pos;
    s32 f48;
    Ent *f4c;
};

struct Cam;
extern "C" void Camera_OnStateChange(Cam *);

struct Cam {
    Vec3 pos;
    u8 pad0c[0x64 - 0xc];
    u8 dirty;
    u8 pad65[0x264 - 0x65];
    s32 state;
    s32 prev;
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos.Copy(p);
            dirty = 1;
        }
    }
    void SetState(s32 s) {
        prev  = state;
        state = s;
        Camera_OnStateChange(this);
    }
};

extern "C" {
extern Cam gCamera;
extern s32 gGame;
void CControllerManager_SendMessage(void *, s32, Ent *, s32);
void *Mem_New(s32, s32, s32);
Sub *CActorObject_CtorFromId(void *, s32);
void Actor_PlayAnim(Ent *, s32, s32, s32, s32);
void Game_OpenMenuOnOtherScreen(s32, s32, s32, s32, s32);
void CArtGallery_SetCanvas(Grid *);
void Camera_LookAt(Cam *, const Vec3 *);
void Actor_FaceActor(Ent *, Ent *, s32);

/* Makes actor painter paint: brush (object 0x103), animation 0x31, menu 0xB (CArtGallery) on the other screen and
 * camera placed in front of the picture. */
s32 CArtGalleryPaintingController_StartPainting(Obj *self, Ent *painter) {
    if (self->f2d == 0 && painter->state != 0x16) {
        CControllerManager_SendMessage(painter->f128, 0x14, self->ent, 2);
        Sub *brush = (Sub *) Mem_New(0x214, 3, 4);
        if (brush != 0) {
            brush = CActorObject_CtorFromId(brush, 0x103);
        }
        brush->flags &= ~4;
        painter->f1c = brush;
        Actor_PlayAnim(painter, 0x31, 1, 1, 0);
        self->f4c = painter;
        Game_OpenMenuOnOtherScreen(gGame, 0xb, 0, 0, 0);
        CArtGallery_SetCanvas(self->grid);
        self->f2c        = 1;
        self->grid->f606 = 1;
        self->pos.Copy(gCamera.pos);
        Vec3 look(0, 0xa000, 0);
        Vec3 camPos = Vec3(-0xa000, 0xa000, -0x14000) + look;
        Ent *t      = self->ent;
        Xform xf(Vec3(0, 0, 0), t->rot, t->scale);
        if (self->ent->state == 0x13) {
            camPos *= Fx32(0x2000);
        }
        camPos = Mtx_TransformPoint44(xf.GetMtx(), camPos);
        camPos = self->ent->pos + camPos;
        gCamera.SetState(4);
        gCamera.SetPos(camPos);
        Camera_LookAt(&gCamera, &(self->ent->pos + look));
        camPos = self->ent->pos + Mtx_TransformPoint44(xf.GetMtx(), Vec3(0, 0, -0x6000));
        self->f4c->SetX(camPos.x);
        self->f4c->SetZ(camPos.z);
        Actor_FaceActor(self->f4c, self->ent, 0);
    }
    return 0;
}
}
