/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} C16;
struct U16Pair {
    u16 a, b;
    U16Pair() {
        u16 *p = (u16 *) this;
        p[0]   = 0;
        p[1]   = 0;
    }
};
struct U8Quad {
    u8 a, b, c, d;
    U8Quad() {
        u8 *p = (u8 *) this;
        p[0]  = 0;
        p[1]  = 0;
        p[2]  = 0;
        p[3]  = 0;
    }
};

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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
    s32 ToInt() const {
        return v >> 12;
    }
};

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
    Vec2 operator-(const Vec2 &b) const {
        return Vec2(x - b.x, y - b.y);
    }
    Vec2 &operator-=(const Vec2 &b) {
        *this = *this - b;
        return *this;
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

struct Obj;

struct Spr {
    void *vt;
    u32 flags;
    u8 pad8[0x14 - 8];
    u32 attr;
    u8 pad18[0x50 - 0x18];
    Vec2 pos;
    u8 pad58[0x74 - 0x58];

    void SetPal(s32 p) {
        attr = (attr & ~0xf000) | ((p & 0xf) << 12);
    }
    void SetPrio(s32 p) {
        attr = (attr & ~0xc00) | ((p & 3) << 10);
    }
    void Show() {
        flags |= 1;
    }
    void Hide() {
        flags &= ~1;
    }
};

struct Btn : Spr {
    u8 pad74[0x90 - 0x74];
    Obj *owner;
    u8 f94;
};

struct AnimBtn : Spr {
    u8 pad74[0x90 - 0x74];
    void *anim;
    s32 f94;
    s32 f98;
    u8 f9c;
    u8 f9d;
};

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9(u8 v);
};

struct Icon;

/* Second sprite inside an Icon */
struct SubSpr {
    void *vt;
    u8 pad4[0x14 - 4];
    u32 attr;
    u8 pad18[0x74 - 0x18];
    Icon *parent;
    u8 pad78[0x98 - 0x78];

    void SetPal(s32 p) {
        attr = (attr & ~0xf000) | ((p & 0xf) << 12);
    }
};

struct Icon {
    void *vt;
    u8 pad4[0x90 - 4];
    SubSpr sub;
    Obj *owner;
    u8 pad12c[0x13c - 0x12c];
    s32 f13c;
    s32 f140;
    s32 f144;
    s32 f148;
    u8 pad14c[0x169 - 0x14c];
    u8 stock;
    u8 f16a;
    u8 f16b;
    u8 pad16c[0x170 - 0x16c];
    u8 sel;
};

struct ModelSet {
    u8 pad0[0xe];
    u16 ofs;
};

struct Thing {
    u8 pad0[0xc];
    u16 type;
    u8 pade[0x78 - 0xe];
    Fx32 x;
    Fx32 y;
    Fx32 z;
    u8 pad84[0x1a8 - 0x84];
    ModelSet *model;
};

struct Node {
    Thing *obj;
    Node *next;
};

struct List {
    u8 pad[0x34];
};

struct Tile {
    s16 x, y, z;
};

struct World {
    u8 pad0[0xf4];
    s32 lot;
    Thing *player;
    void *fc;
};

struct Map {
    u8 pad0[4];
    Fx32 x;
    Fx32 z;
    u8 padc[0x10 - 0xc];
    u16 w;
    u16 h;
    u8 n;
};

struct Bg {
    u8 pad0[0x28];
    void *tiles;
    s32 f2c;
    s32 f30;
    u8 pad34[0x80 - 0x34];
    Vec2 scroll;
    s32 f88;
    s32 f8c;
    u8 pad90[0x95 - 0x90];
    u8 f95;

    void SetTiles(void *t, s32 w, s32 h) {
        tiles = t;
        f30   = w;
        f2c   = h;
        f95   = 1;
    }
    void SetScroll(Fx32 x, Fx32 y) {
        f8c    = 0;
        scroll = Vec2(x, y);
    }
};

struct Entry {
    u8 pad[0x54];
    s32 cnt;
};

struct Inv {
    Entry e[8];
    u8 pad2c0[0x2e0 - 0x2c0];
    s32 cur;
    Thing *things[22];

    u8 Count() {
        return e[cur].cnt;
    }
};

struct Save {
    u8 pad[0x21d8];
    u8 f21d8;
    u8 pad21d9[0x41f8 - 0x21d9];
    Inv inv;
};

struct Obj {
    u8 pad0[8];
    s32 f8;
    s32 fc;
    u8 pad10[0x24 - 0x10];
    s32 lot;
    u16 pal[16];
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
    u8 pada4[0xc4 - 0xa4];
    s32 fc4;
    s32 fc8;
    Icon *a[6];
    Icon *b[14];
    u8 pad11c[0x120 - 0x11c];
    Btn *f120;
    Spr *spr[6];
    Bg *bg;
    Map *map;
    void *tiles;

    void SetBg(Vec2 p) {
        bg->SetScroll(p.x - Fx32(0x28000), p.y - Fx32(0x18000));
    }
    void ResetAngle() {
        angle = Fx32(0);
    }
};

struct TileIds {
    u16 map;
    u16 tiles;
};

struct Cam;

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
extern Save *gState;
extern const u16 gRoomGridFiles[];
extern const TileIds data_02127630[];
extern const u16 data_0212760c[];
extern C16 data_02127600;
extern C16 data_02127604;
extern C16 data_02127608;
extern u8 CBlueprintStylus_vtable[];
extern u8 CObjectButton_vtable[];
extern u8 CGridObject_vtable[];
extern u8 data_02127664[];
extern u8 data_02127684[];
extern u8 data_021276a4[];
extern u8 data_021276c4[];
extern u8 data_02127750[];
extern u8 CRotateButton_vtable[];
extern u8 data_02127758[];
extern u8 CActorStylusPushbutton_vtable[];
extern u8 data_02127768[];
extern u8 data_02127778[];
extern u8 data_02127780[];

void Screen_SetVideoModeAndReset(s32);
s32 Hotel_FindGuestRoom(s32);
Map *RomBin_Load(u16);
void *RomBin_LoadUnpacked(u16);
void Bg_SetControl(s32, C16);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void Bg_FillTile(s32, s32, s32);
void *Mem_New(s32, s32, s32);
Bg *CSimpleScroller_Ctor(Bg *, C16, s32, s32, u8, s32, s32);
void IActorStylus_Ctor(void *, u16);
void CActorSprite_Ctor(SubSpr *, u16);
void IActorStylus_SetRegionBox(void *, Fx32, Fx32, Fx32, Fx32);
void Palette_LoadBgData(void *, s32, s32);
void CObjectButton_Init(Icon *);
void Palette_LoadObjData(void *, s32, s32);
Spr *CActorSprite_CtorAlloc(Spr *, s32);
void CActorSprite_SetResource(void *, void *);
void CActorSprite_SetFrame(void *, u8);
void Text_SetLayer(C16);
void Bg_ClearLayerWithTile(s32, s32);
void Text_LoadInkPalettes(s32, s32, s32, s32, s32);
void Text_SetFont(s32, s32, s32);
void Text_ClearMapRow(s32, s32, s32);
u8 *Text_GetString(u16);
s32 Text_DrawLine(s32, s32, s32, u8 *, s32);
Node *CListManager_GetHead(void *);
Vec3 CPlacementMenu_PlanToWorld(Obj *, const Vec2 &);
s32 *Camera_GetPosition(void *);
s32 *Camera_GetRotation(void *);
void Vec3_Copy(void *, const void *);
void Rot3_Copy(void *, const void *);
Vec3 Vec3_Subtract(const Vec3 &, const Vec3 &);
Rot Rot3_Sub(const Rot &, const Rot &);
void CPlacementMenu_ApplyCamera(Obj *);
void NNSi_G3dModifyPolygonAttrMask(void *, s32, s32);
Tile **CScene_FindEntrance(void *, s32);
}

static inline void Flip() {
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}

/* The nesting depth of these wrappers decides where the zeroed pair and quad sit in the stack frame. */
static inline void ShowMap1(Obj *o) {
    Bg_LoadFile(1, data_02127630[o->lot].map, 1, 0, 0, 0, U16Pair(), U8Quad(), 3);
}
static inline void ShowTop1() {
    Bg_LoadFile(0, 0x1a10, 0, 0, 0, 0x100, U16Pair(), U8Quad(), 0);
}
static inline void ShowMap2(Obj *o) {
    ShowMap1(o);
}
static inline void ShowTop2() {
    ShowTop1();
}
static inline void ShowMap3(Obj *o) {
    ShowMap2(o);
}
static inline void ShowTop3() {
    ShowTop2();
}
static inline void ShowMap4(Obj *o) {
    ShowMap3(o);
}
static inline void ShowTop4() {
    ShowTop3();
}
static inline void ShowMap5(Obj *o) {
    ShowMap4(o);
}
static inline void ShowTop5() {
    ShowTop4();
}
static inline void ShowMap6(Obj *o) {
    ShowMap5(o);
}
static inline void ShowTop6() {
    ShowTop5();
}

static inline void InitView(Btn *e, u16 idx, Obj *o) {
    IActorStylus_Ctor(e, idx);
    e->vt    = CBlueprintStylus_vtable;
    e->owner = o;
    e->Hide();
    e->pos = Vec2(Fx32(0x28000), Fx32(0x18000));
    IActorStylus_SetRegionBox(e, Fx32(0), Fx32(0), Fx32(0xb0000), Fx32(0x7c000));
}

static inline void InitIcon(Icon *e, u8 idx, Obj *o, u8 stock) {
    IActorStylus_Ctor(e, idx);
    e->vt     = CObjectButton_vtable;
    SubSpr *s = &e->sub;
    CActorSprite_Ctor(s, idx);
    e->sub.vt = CGridObject_vtable;
    s->parent = e;
    e->owner  = o;
    e->f13c   = 0;
    e->f140   = 0;
    e->f144   = 0;
    e->f148   = 0;
    e->stock  = stock;
    e->f16a   = 0;
    e->f16b   = 0;
    e->sel    = 0;
    CObjectButton_Init(e);
    e->sub.SetPal(9);
}

static inline void InitBtn(Btn *e, u16 idx, Obj *o) {
    IActorStylus_Ctor(e, idx);
    e->vt    = CRotateButton_vtable;
    e->owner = o;
    e->f94   = 0;
}

static inline void InitAnim(AnimBtn *e, void *anim, s32 n) {
    IActorStylus_Ctor(e, 0);
    e->vt   = CActorStylusPushbutton_vtable;
    e->anim = anim;
    e->f94  = n;
    e->f98  = 0;
    e->f9c  = 1;
    e->f9d  = 0;
    ((VA *) e)->f9(e->f9d);
}

static inline void SetModelAlpha(ModelSet *m) {
    NNSi_G3dModifyPolygonAttrMask((u8 *) m + *(s32 *) ((u8 *) m + m->ofs + 0xc), 0, 0x1f0000);
}

static inline Obj *Start(Obj *o, const Vec3 &to, const Rot &rot) {
    Vec3_Copy(o->pos0, Camera_GetPosition(&gCamera));
    Vec3_Copy(o->dpos, &Vec3_Subtract(to, *(Vec3 *) o->pos0));
    Rot3_Copy(o->rot0, Camera_GetRotation(&gCamera));
    Rot3_Copy(o->drot, &Rot3_Sub(rot, *(Rot *) o->rot0));
    return o;
}

/* Sets up the scrolling lot view: backgrounds, icons, buttons, start position (f8 == 2: centred on the selected
   object, f8 == 1: on the player) and the camera transition */

/* Opens the placement menu: loads the room plan and grid, creates 6 pocket buttons, 14 room buttons and the rotate
 * button, and starts the top view. */
extern "C" void CPlacementMenu_Start(Obj *self) {
    C16 c;
    C16 c2;
    s32 i;
    s32 j;
    s32 k;
    s32 m;

    Screen_SetVideoModeAndReset(0);
    self->lot = Hotel_FindGuestRoom(gWorld->lot);
    self->map = RomBin_Load(gRoomGridFiles[self->lot]);
    c.v       = data_02127600.v;
    Bg_SetControl(1, data_02127600);
    ShowMap6(self);
    Bg_FillTile(1, 0, 0);
    self->pal[0]       = data_0212760c[0];
    self->pal[1]       = data_0212760c[1];
    self->pal[2]       = data_0212760c[2];
    *(u16 *) 0x5000400 = data_0212760c[0];
    for (i = 0; i < self->map->n; i++) {
        self->pal[(u32) (i + 3)] = data_0212760c[3];
    }
    self->tiles = RomBin_LoadUnpacked(data_02127630[self->lot].tiles);
    {
        Bg *bg = (Bg *) Mem_New(0x98, 3, 4);
        if (bg != NULL) {
            bg = CSimpleScroller_Ctor(bg, c, 1, 0, 0, 1, 0);
        }
        self->bg = bg;
    }
    self->bg->SetTiles(self->tiles, self->map->w >> 3, self->map->h >> 3);
    self->pos = Vec2(Fx32(0), Fx32(0));
    self->f58 = 0;
    {
        Btn *e = (Btn *) Mem_New(0x94, 0, 4);
        if (e != NULL) {
            InitView(e, 0, self);
        }
        self->f120 = e;
    }
    Bg_SetControl(0, data_02127608);
    ShowTop6();
    Palette_LoadBgData(self->pal, 0xf0, 0x10);
    self->state = 0;
    self->f60   = 0;
    self->f64   = 0x10;
    self->f68   = Fx32(0);
    for (j = 0; j < 6; j++) {
        Icon *e = (Icon *) Mem_New(0x174, 0, 4);
        if (e != NULL) {
            InitIcon(e, j, self, 1);
        }
        self->a[j] = e;
    }
    for (k = 0; k < 14; k++) {
        Icon *e = (Icon *) Mem_New(0x174, 0, 4);
        if (e != NULL) {
            InitIcon(e, k, self, 0);
        }
        self->b[k] = e;
    }
    Palette_LoadObjData(data_02127664, 0x90, 0x10);
    Palette_LoadObjData(data_02127684, 0xa0, 0x10);
    Palette_LoadObjData(data_021276a4, 0xb0, 0x10);
    Palette_LoadObjData(data_021276c4, 0xc0, 0x10);
    {
        Spr *s = (Spr *) Mem_New(0x74, 0, 4);
        if (s != NULL) {
            s = CActorSprite_CtorAlloc(s, 0);
        }
        self->spr[0] = s;
    }
    self->spr[0]->SetPal(8);
    self->spr[0]->SetPrio(0);
    CActorSprite_SetResource(self->spr[0], data_02127750);
    self->spr[0]->Hide();
    self->f5a = 0;
    {
        Btn *e = (Btn *) Mem_New(0x98, 0, 4);
        if (e != NULL) {
            InitBtn(e, 0, self);
        }
        self->spr[1] = e;
        e->SetPal(13);
        e->SetPrio(1);
        e->pos = Vec2(Fx32(0xea000), Fx32(0x58000));
        CActorSprite_SetResource(e, data_02127758);
        IActorStylus_SetRegionBox(e, Fx32(-0x10000), Fx32(-0x10000), Fx32(0x10000), Fx32(0x10000));
        e->f94 = 0;
        e->Show();
    }
    {
        AnimBtn *e = (AnimBtn *) Mem_New(0xa0, 0, 4);
        if (e != NULL) {
            InitAnim(e, data_02127768, 13);
        }
        self->spr[2] = e;
        e->pos       = Vec2(Fx32(0xeb000), Fx32(0x12000));
        e->SetPrio(1);
        IActorStylus_SetRegionBox(e, Fx32(-0x10000), Fx32(-0x10000), Fx32(0x10000), Fx32(0x10000));
        e->Show();
    }
    for (m = 3; m <= 4; m++) {
        Spr *s = (Spr *) Mem_New(0x74, 0, 4);
        if (s != NULL) {
            s = CActorSprite_CtorAlloc(s, 0);
        }
        self->spr[m] = s;
        self->spr[m]->SetPal(15);
        self->spr[m]->SetPrio(1);
        CActorSprite_SetResource(self->spr[m], data_02127778);
        self->spr[m]->Show();
    }
    self->spr[3]->pos = Vec2(Fx32(0x4000), Fx32(0x4c000));
    CActorSprite_SetFrame(self->spr[3], gState->inv.Count());
    self->spr[4]->pos = Vec2(Fx32(0x4000), Fx32(0x6c000));
    CActorSprite_SetFrame(self->spr[4], 14);
    {
        Spr *s = (Spr *) Mem_New(0x74, 0, 4);
        if (s != NULL) {
            s = CActorSprite_CtorAlloc(s, 0);
        }
        self->spr[5] = s;
    }
    self->spr[5]->SetPal(15);
    self->spr[5]->SetPrio(1);
    CActorSprite_SetResource(self->spr[5], data_02127780);
    self->spr[5]->pos = Vec2(Fx32(0x13000), Fx32(0x3a000));

    c2 = data_02127604;
    Bg_SetControl(2, c2);
    Text_SetLayer(c2);
    Bg_FillTile(2, 0, 0);
    Bg_ClearLayerWithTile(2, 0);
    Text_LoadInkPalettes(0x20, 0x21, 6, 5, 0);
    Text_LoadInkPalettes(0x20, 0x21, 6, 5, 1);
    Text_SetFont(3, 0, 0);
    {
        s32 lot = gWorld->lot;
        Text_ClearMapRow(6, 1, 0x18);
        Text_ClearMapRow(6, 2, 0x18);
        Text_DrawLine(1, 0x80, 8, Text_GetString(lot + 0x43), 1);
    }

    i         = 0;
    self->f59 = 0;
    self->f5b = 0;
    if (self->f8 == 2) {
        Inv *inv = &gState->inv;
        s32 n    = inv->e[self->lot].cnt;
        Thing *t = (Thing *) self->fc;
        for (; i < n; i++) {
            if (inv->things[i] == t) {
                break;
            }
        }
        self->pos.x = (t->x - self->map->x) * Fx32(0x2000);
        self->pos.y = (t->z - self->map->z) * Fx32(0x2000);
        self->pos -= Vec2(Fx32(0x58000), Fx32(0x3e000));
        if (self->pos.x < Fx32(0)) {
            self->pos.x = Fx32(0);
        } else if (self->pos.x + Fx32(0xb0000) >= Fx32(self->map->w << 12)) {
            self->pos.x = Fx32((self->map->w - 0xb0) << 12);
        }
        if (self->pos.y < Fx32(0)) {
            self->pos.y = Fx32(0);
        } else if (self->pos.y + Fx32(0x7c000) >= Fx32(self->map->h << 12)) {
            self->pos.y = Fx32((self->map->h - 0x7c) << 12);
        }
        self->b[i]->sel = 1;
        ((VA *) self->b[i])->f5();
        ((VA *) self->b[i])->f7();
    } else if (self->f8 == 1) {
        Thing *t    = gWorld->player;
        self->pos.x = (t->x - self->map->x) * Fx32(0x2000);
        self->pos.y = (t->z - self->map->z) * Fx32(0x2000);
        self->pos -= Vec2(Fx32(0x58000), Fx32(0x3e000));
        if (self->pos.x < Fx32(0)) {
            self->pos.x = Fx32(0);
        } else if (self->pos.x + Fx32(0xb0000) >= Fx32(self->map->w << 12)) {
            self->pos.x = Fx32((self->map->w - 0xb0) << 12);
        }
        if (self->pos.y < Fx32(0)) {
            self->pos.y = Fx32(0);
        } else if (self->pos.y + Fx32(0x7c000) >= Fx32(self->map->h << 12)) {
            self->pos.y = Fx32((self->map->h - 0x7c) << 12);
        }
        ((VA *) self->a[self->fc])->f5();
        ((VA *) self->a[self->fc])->f7();
    }
    self->SetBg(self->pos);
    self->mode = gCamera.state;
    (void) Start(self,
                 CPlacementMenu_PlanToWorld(self, self->pos + Vec2(Fx32(0x58000), Fx32(0x3e000))) +
                     Vec3(Fx32(0), Fx32(0x80000), Fx32(0)),
                 Rot(-gAngle90Deg, gAngleZero, gAngleZero));
    gCamera.SetState(1);
    CPlacementMenu_ApplyCamera(self);
    self->ResetAngle();

    Flip();
    for (Node *n = CListManager_GetHead(&gActorLists[gScreen]); n != 0; n = n->next) {
        if (n->obj->type == 2) {
            SetModelAlpha(n->obj->model);
        }
    }
    SetModelAlpha(gWorld->player->model);
    Flip();
    {
        Tile *t = *CScene_FindEntrance(gWorld->fc, 0);
        Fx32 x(t->x << 12);
        Fx32 z(t->z << 12);
        self->fc4 = (x - self->map->x).ToInt() / 2;
        self->fc8 = (z - self->map->z).ToInt() / 2;
    }
    gState->f21d8 = 0;
}
