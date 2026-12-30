/* compiler: 1.2/sp2p3 -pragma "inline_max_size(10000)" */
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
    bool operator==(const Fx32 &b) const {
        return v == b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};
struct S16 {
    u16 v;
};
struct A16 {
    u16 a;
    u16 b;
};
struct B8 {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
};

struct VObj;
struct VTbl {
    void (*f0)(VObj *);
    void (*f1)(VObj *);
};
struct VObj {
    VTbl *vt;
};

struct Ent {
    u16 id;
    u8 xa;
    u8 delay;
    u8 pad[12];
};

struct Env {
    Fx32 t;
    Fx32 speed;
    u8 pad8[8];
    VObj *obj;
    u8 cur;
    u8 prev;
    u8 pad16[6];
    u16 id;
    u8 alpha;
    u8 delay;
    u8 frame;
    u8 count;
    u8 kind;
    u8 next;
    Fx32 speed0;
};

extern "C" {
extern Ent data_02132f88[];
extern u8 data_02132f8c[];
extern Fx32 data_0213e0ac;
extern S16 data_021224d4;

void Bg_HideLayer(s32);
void *Mem_New(s32, s32, s32);
VObj *CHBlankHeatWave_Ctor(void *);
void Screen_SetBlendPlanes(s32, s32);
void Screen_SetBlendAlpha(u16, u16);
void Bg_LoadFileWithControl(S16, s32, s32, s32, s32, s32, s32, A16, B8, s32);
void Bg_SetControl(s32, S16);
}

static inline void Release(VObj *p) {
    if (p != 0) {
        p->vt->f1(p);
    }
}

static inline void Show(Env *o, B8 b) {
    A16 h;
    u16 *ph;
    S16 bg;
    ph    = (u16 *) &h;
    ph[0] = 0;
    ph[1] = 0;
    bg    = data_021224d4;
    Bg_LoadFileWithControl(bg, o->id, 1, 0, 0xf0, 0, 0x10, h, b, 0x100);
    Bg_SetControl(3, bg);
}

static inline void Load(Env *o, u8 idx) {
    o->id    = data_02132f88[idx].id;
    o->delay = data_02132f88[idx].delay;
    o->frame = 0;
    o->count = o->delay;
    if (o->id == 0xffff) {
        Bg_HideLayer(3);
        o->alpha = 0;
    } else {
        B8 b;
        Bg_HideLayer(3);
        Screen_SetBlendPlanes(8, 1);
        Screen_SetBlendAlpha(0, 0x10);
        b.a = 0;
        b.b = 0;
        b.c = 0x20;
        b.d = 0x20;
        Show(o, b);
    }
}

static inline void Apply(Env *o, u8 idx) {
    u8 k;

    Load(o, idx);
    k = data_02132f8c[idx * 16];
    if (k == o->kind) {
        return;
    }
    if (o->obj != 0) {
        Release(o->obj);
        o->obj = 0;
    }
    switch (k) {
        case 0: {
            void *p = Mem_New(0x308, 3, 4);
            if (p != 0) {
                p = CHBlankHeatWave_Ctor(p);
            }
            o->obj = (VObj *) p;
        } break;
        case 1:
            break;
    }
    o->kind = k;
}

static inline void Start(Env *o, u8 idx, Fx32 s) {
    o->prev  = o->cur;
    o->cur   = idx;
    o->t     = Fx32(0);
    o->speed = s;
    if (o->id == 0xffff || o->alpha == 0) {
        Load(o, idx);
    }
}

/* Requests ambience preset (0 to 11, table gWeatherTable of 16 bytes) with transition speed rate; the special
 * value data_0213e0ac applies it at once. */
extern "C" void Weather_Set(Env *weather, u8 preset, Fx32 rate) {
    if (rate == data_0213e0ac) {
        if (preset == weather->prev) {
            return;
        }
        weather->prev = preset;
        weather->cur  = preset;
        weather->next = preset;
        weather->t    = Fx32(0x1000);
        Apply(weather, preset);
    } else {
        if (weather->t < Fx32(0x1000)) {
            weather->next   = preset;
            weather->speed0 = rate;
            return;
        }
        Start(weather, preset, rate);
    }
}
