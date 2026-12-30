/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
s32 FX_Div(s32, s32);
extern s16 gSinTable[];
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    Fx32 operator>>(s32 n) const {
        return Fx32(v >> n);
    }
};

static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(gSinTable[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}
static inline u16 PackRgb555(const Fx32 &r, const Fx32 &g, const Fx32 &b) {
    return (r.v >> 12) | ((g.v >> 12) << 5) | ((b.v >> 12) << 10);
}

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(const Fx32 &a, const Fx32 &b) :
        x(a),
        y(b) {}
    Vec2(const Vec2 &b) {
        *this = b;
    }
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
    Vec2 operator+(const Vec2 &b) const {
        return Vec2(x + b.x, y + b.y);
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &a, const Fx32 &b, const Fx32 &c) :
        x(a),
        y(b),
        z(c) {}
    Vec3(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Vec3 operator+(const Vec3 &b) const {
        return Vec3(x + b.x, y + b.y, z + b.z);
    }
};

struct Rot {
    Fx32 x, y, z;
    Rot() {}
    Rot(s32 ax, s32 ay, s32 az) {
        x.v = ax;
        y.v = ay;
        z.v = az;
    }
};

struct Actor {
    u8 pad0[4];
    u32 flags;
    u8 pad8[4];
    u16 type;
    u8 pade[0x210 - 0xe];
    u8 alpha;

    void SetAlpha(const Fx32 &a) {
        alpha = a.v >> 12;
    }
    void SetVisible(bool on) {
        if (on) {
            flags |= 1;
        } else {
            flags &= ~1;
        }
    }
};

struct Node {
    Actor *obj;
    Node *next;
};

struct List {
    u8 pad[0x34];
};

struct World {
    u8 pad0[0xf8];
    Actor *player;
};

struct Btn {
    u8 pad0[0x8c];
    u8 hit;

    bool Take() {
        u8 r = hit;
        hit  = 0;
        return r;
    }
};

struct Bg {
    u8 pad0[0x80];
    Vec2 scroll;
    s32 f88;
    s32 f8c;

    void SetScroll(Fx32 x, Fx32 y) {
        f8c    = 0;
        scroll = Vec2(x, y);
    }
};

struct Cam;
struct Item;

struct Entry {
    u8 pad[0x54];
    s32 cnt;
};

struct Inv {
    Entry e[8];
    u8 pad2c0[0x2e0 - 0x2c0];
    s32 cur;

    u8 Count() {
        return e[cur].cnt;
    }
};

struct Save {
    u8 pad[0x4200];
    Inv inv;
};

struct Obj {
    u8 pad0[0x48];
    Vec2 pos;
    Vec2 prev;
    u8 f58;
    u8 f59;
    u8 f5a;
    u8 f5b;
    s32 state;
    s32 f60;
    s32 f64;
    Fx32 f68;
    s32 mode;
    s32 pos0[3];
    s32 dpos[3];
    s32 rot0[3];
    s32 drot[3];
    Fx32 angle;
    u8 pada4[0xcc - 0xa4];
    Item *a[6];
    Item *b[14];
    u8 pad11c[0x124 - 0x11c];
    Actor *f124;
    u8 pad128[0x12c - 0x128];
    Btn *f12c;
    void *f130;
    u8 pad134[0x13c - 0x134];
    Bg *bg;

    void SetBg(Vec2 p) {
        bg->SetScroll(p.x - Fx32(0x28000), p.y - Fx32(0x18000));
    }
};

extern "C" {
void Camera_OnStateChange(Cam *);
}

struct Cam {
    u8 pad0[0x264];
    s32 state;
    s32 prev;

    void SetState(s32 s) {
        prev  = state;
        state = s;
        Camera_OnStateChange(this);
    }
};

extern "C" {
extern s32 gScreen;
extern List gActorLists[];
extern World *gWorld;
extern s32 gAngle90Deg;
extern s32 gAngleZero;
extern Cam gCamera;
extern void *gGame;
extern Save *gState;

void Sound_Play(s32);
void CPlacementMenu_StartExit(Obj *);
void CPlacementMenu_FadeActors(Obj *);
Node *CListManager_GetHead(void *);
Vec3 CPlacementMenu_PlanToWorld(Obj *, const Vec2 &);
s32 *Camera_GetPosition(void *);
s32 *Camera_GetRotation(void *);
void Vec3_Copy(void *, const void *);
void Rot3_Copy(void *, const void *);
Vec3 Vec3_Subtract(const Vec3 &, const Vec3 &);
Rot Rot3_Sub(const Rot &, const Rot &);
void Game_OpenMenu(void *, s32, s32, s32, s32, s32);
void CPlacementMenu_ApplyCamera(Obj *);
void CObjectButton_UpdatePosition(Item *, Vec2);
void CActorSprite_SetFrame(void *, u8);
void Palette_LoadObjData(void *, s32, s32);
}

static inline void Flip() {
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}

/* Camera move towards a position and a rotation: stores the start values and the distances.
   The cast on its call changes the inlining order, and with it the stack slots. */
static inline Obj *Start(Obj *o, const Vec3 &to, const Rot &rot) {
    Vec3_Copy(o->pos0, Camera_GetPosition(&gCamera));
    Vec3_Copy(o->dpos, &Vec3_Subtract(to, *(Vec3 *) o->pos0));
    Rot3_Copy(o->rot0, Camera_GetRotation(&gCamera));
    Rot3_Copy(o->drot, &Rot3_Sub(rot, *(Rot *) o->rot0));
    return o;
}

/* Handles opening, plan, wall view and exit (+0x5C), the camera, button positions and the blinking color; reopens
 * menu 12 at the end. */
extern "C" void CPlacementMenu_Update(Obj *self) {
    s32 i;
    u16 color;

    if (self->f12c->Take()) {
        Sound_Play(0x160);
        CPlacementMenu_StartExit(self);
    }
    self->f5b = 0;
    if (self->f60 < self->f64) {
        self->f60++;
    }
    self->f68 = Fx32(self->f60 << 12) / Fx32(self->f64 << 12);
    Vec2 pos  = self->f58 ? self->prev : self->pos;
    switch (self->state) {
        case 0:
            CPlacementMenu_FadeActors(self);
            if (self->f60 >= self->f64) {
                Flip();
                for (Node *n = CListManager_GetHead(&gActorLists[gScreen]); n != 0; n = n->next) {
                    if (n->obj->type == 2) {
                        n->obj->flags |= 0x82;
                    }
                }
                gWorld->player->flags &= ~1;
                Flip();
                self->state = 1;
            }
            break;
        case 1: {
            (void) Start(self,
                         CPlacementMenu_PlanToWorld(self, pos + Vec2(Fx32(0x58000), Fx32(0x3e000))) +
                             Vec3(Fx32(0), Fx32(0x80000), Fx32(0)),
                         Rot(-gAngle90Deg, gAngleZero, gAngleZero));
            break;
        }
        case 2:
            break;
        case 3:
            gWorld->player->SetAlpha(self->f68 * Fx32(0x1f000));
            if (self->f60 >= self->f64) {
                gCamera.SetState(self->mode);
                Game_OpenMenu(gGame, 0xc, 1, 0, 0, 0);
            }
            break;
    }
    CPlacementMenu_ApplyCamera(self);
    self->SetBg(pos);
    for (i = 0; i < 6; i++) {
        CObjectButton_UpdatePosition(self->a[i], pos);
    }
    for (i = 0; i < 14; i++) {
        CObjectButton_UpdatePosition(self->b[i], pos);
    }
    self->f124->SetVisible(self->f5a);
    CActorSprite_SetFrame(self->f130, gState->inv.Count());
    Fx32 t   = (Cos(self->angle) + Fx32(0x1000)) >> 1;
    Fx32 inv = Fx32(0x1000 - t.v);
    Fx32 r   = t * Fx32(0) + inv * Fx32(0x1f000);
    Fx32 g   = t * Fx32(0x18000) + inv * Fx32(0x1f000);
    Fx32 b   = t * Fx32(0x7000) + inv * Fx32(0x10000);
    color    = PackRgb555(r, g, b);
    Palette_LoadObjData(&color, 0xa2, 1);
    self->angle += Fx32(0x600);
}
