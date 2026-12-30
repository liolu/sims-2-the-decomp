/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 v;
} Fx32;
typedef struct {
    u16 v;
} S16;
typedef struct {
    u16 a;
    u16 b;
} A16;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} B8;

typedef struct VObj VObj;
typedef struct {
    void (*f0)(VObj *);
    void (*f1)(VObj *);
    void (*f2)(VObj *);
    void (*f3)(VObj *);
} VTbl;
struct VObj {
    VTbl *vt;
};

typedef struct {
    Fx32 x0;
    s32 x4;
    u16 id;
    u8 xa;
    u8 delay;
    u8 kind;
    u8 pad[3];
} Entry;

typedef struct {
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
    s32 speed0;
} Env;

typedef struct {
    u8 pad[0x10];
    s32 x10;
} Cam;

extern Entry gWeatherTable[];
extern s32 data_0213e588;
extern S16 data_021229a8;
extern Cam gCamera;
extern s32 gAngle360Deg;
extern s32 gAngle180Deg;

void Screen_DisableBlend(void);
void Bg_HideLayer(s32);
void *Mem_New(s32, s32, s32);
VObj *CHBlankHeatWave_Ctor(void *);
void Screen_SetBlendPlanes(s32, s32);
void Screen_SetBlendAlpha(u16, u16);
void Bg_LoadFileWithControl(S16, s32, s32, s32, s32, s32, s32, A16, B8, s32);
void Bg_SetControl(s32, S16);
void G3X_SetFog(s32, s32, s32, s32);
void Weather_SampleTrack(Env *, Entry *, Fx32, s32 *, s32 *, s32 *, s32 *, s32 *, u16 *);
void G3X_SetFogTable(u8 *);
void Bg_SetScrollXPixels(s32, s32);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, A16, B8, s32);

static inline void Release(VObj *p) {
    if (p != 0) {
        p->vt->f1(p);
    }
}

/* Fog/environment transition update. The stack frame is spelled out explicitly: c0..c14 cover
   sp+0x18..sp+0x1bb in 0x1c-byte chunks (the original's Fx32 temporaries and by-value copies; each
   chunk is smaller than buf so mwcc places them below it), buf is the fog table at sp+0x1bc. */

/* Updates the outdoor ambience (State+0x4648): transition between two ambiences, 3D fog, animated background
 * picture on layer 3 and heat effect. */
void Weather_Update(Env *weather) {
    s32 dr;
    s32 dg;
    u8 c0[0x1c];
    u8 c1[0x1c];
    u8 c2[0x1c];
    u8 c3[0x1c];
    u8 c4[0x1c];
    u8 c5[0x1c];
    u8 c6[0x1c];
    u8 c7[0x1c];
    u8 c8[0x1c];
    u8 c9[0x1c];
    u8 c10[0x1c];
    u8 c11[0x1c];
    u8 c12[0x1c];
    u8 c13[0x1c];
    u8 c14[0x1c];
    u8 fogTable[32];
    s32 t;
    s32 a0;
    s32 tt;
    s32 r;
    s32 w;
    s32 x;
    s32 m;
    s32 d;
    s32 bq;
    s32 inv;
    u8 effectKind;
    u8 preset;
    u8 nextPreset;
    Entry *fromPreset;
    Entry *toPreset;
    s32 i;
    u16 h;
    s64 ii;

    *(s32 *) (c2 + 0x0)  = 0;
    *(s32 *) (c5 + 0x10) = 0;
    if (weather->speed.v > *(s32 *) (c5 + 0x10)) {
        *(Fx32 *) (c5 + 0x14) = weather->speed;
        weather->t.v += *(s32 *) (c5 + 0x14);
        *(s32 *) (c2 + 0x4)  = 0x1000;
        *(s32 *) (c5 + 0x18) = 0x1000;
        if (weather->t.v >= *(s32 *) (c5 + 0x18)) {
            *(s32 *) (c2 + 0x8) = 0x1000;
            *(s32 *) (c6 + 0x0) = 0x1000;
            weather->t.v        = 0x1000;
            *(s32 *) (c2 + 0xc) = 0;
            *(s32 *) (c6 + 0x4) = 0;
            weather->speed.v    = 0;
            if (gWeatherTable[weather->cur].id == 0xffff) {
                weather->id    = 0xffff;
                weather->alpha = 0;
                Screen_DisableBlend();
                Bg_HideLayer(3);
            }
            effectKind = gWeatherTable[weather->cur].kind;
            if (effectKind != weather->kind) {
                if (weather->obj != 0) {
                    Release(weather->obj);
                    weather->obj = 0;
                }
                switch (effectKind) {
                    case 0: {
                        void *p = Mem_New(0x308, 3, 4);
                        if (p != 0) {
                            p = CHBlankHeatWave_Ctor(p);
                        }
                        weather->obj = p;
                    } break;
                    case 1:
                        break;
                }
                weather->kind = effectKind;
            }
            preset     = weather->cur;
            nextPreset = weather->next;
            if (nextPreset != preset && nextPreset != 0) {
                *(s32 *) (c6 + 0x8)  = weather->speed0;
                weather->prev        = preset;
                weather->cur         = nextPreset;
                *(s32 *) (c6 + 0xc)  = 0;
                *(s32 *) (c10 + 0xc) = 0;
                weather->t.v         = 0;
                weather->speed.v     = *(s32 *) (c6 + 0x8);
                if (weather->id == 0xffff || weather->alpha == 0) {
                    weather->id    = gWeatherTable[nextPreset].id;
                    weather->delay = gWeatherTable[nextPreset].delay;
                    weather->frame = 0;
                    weather->count = weather->delay;
                    if (weather->id == 0xffff) {
                        Bg_HideLayer(3);
                        weather->alpha = 0;
                    } else {
                        A16 *pa;
                        Bg_HideLayer(3);
                        Screen_SetBlendPlanes(8, 1);
                        Screen_SetBlendAlpha(0, 0x10);
                        *(u8 *) (c13 + 0x18) = 0;
                        *(u8 *) (c13 + 0x19) = 0;
                        *(u8 *) (c13 + 0x1a) = 0x20;
                        *(u8 *) (c13 + 0x1b) = 0x20;
                        pa                   = (A16 *) (c14 + 0x0);
                        pa->a                = 0;
                        pa->b                = 0;
                        *(u16 *) (c0 + 0x4)  = data_021229a8.v;
                        Bg_LoadFileWithControl(*(S16 *) (c0 + 0x4), weather->id, 1, 0, 0xf0, 0, 0x10, *(A16 *) (c14 + 0x0),
                                               *(B8 *) (c13 + 0x18), 0x100);
                        Bg_SetControl(3, *(S16 *) (c0 + 0x4));
                    }
                }
                weather->next = weather->cur;
            }
        }
    }
    preset = weather->cur;
    if ((preset == 1 && weather->prev == 1) || (preset == 1 && (*(s32 *) (c2 + 0x10) = 0x1000, *(s32 *) (c6 + 0x10) = 0x1000,
                                                                weather->t.v == *(s32 *) (c6 + 0x10)))) {
        Screen_DisableBlend();
        G3X_SetFog(0, 0, 4, 0);
        return;
    }
    fromPreset = &gWeatherTable[weather->prev];
    toPreset   = &gWeatherTable[preset];
    inv        = data_0213e588;
    if (fromPreset->x0.v == inv) {
        *(Fx32 *) (c6 + 0x14) = toPreset->x0;
        *(s32 *) (c0 + 0x8)   = *(s32 *) (c6 + 0x14);
    } else if (toPreset->x0.v == inv) {
        *(Fx32 *) (c6 + 0x18) = fromPreset->x0;
        *(s32 *) (c0 + 0x8)   = *(s32 *) (c6 + 0x18);
    } else {
        s32 bv                = toPreset->x0.v;
        *(Fx32 *) (c14 + 0x4) = fromPreset->x0;
        a0                    = *(s32 *) (c14 + 0x4);
        *(s32 *) (c10 + 0x18) = a0;
        d                     = bv - a0;
        tt                    = weather->t.v;
        m                     = (s32) (((s64) d * tt + 0x800) >> 12);
        *(s32 *) (c10 + 0x14) = tt;
        *(s32 *) (c10 + 0x10) = a0;
        r                     = m + *(s32 *) (c10 + 0x10);
        *(s32 *) (c2 + 0x14)  = r;
        *(s32 *) (c7 + 0x0)   = r;
        *(s32 *) (c0 + 0x8)   = r;
    }
    if (*(s32 *) (c0 + 0x8) == inv) {
        *(s32 *) (c2 + 0x18) = 0;
        *(s32 *) (c7 + 0x4)  = 0;
        *(s32 *) (c0 + 0x8)  = 0;
    }
    *(Fx32 *) (c11 + 0x0) = *(Fx32 *) (c0 + 0x8);
    x                     = gCamera.x10 - *(s32 *) (c11 + 0x0);
    x                     = x + gAngle180Deg;
    w                     = gAngle360Deg;
    *(s32 *) (c3 + 0x0)   = x;
    *(s32 *) (c7 + 0x8)   = x;
    *(s32 *) (c0 + 0xc)   = x;
    *(s32 *) (c3 + 0x4)   = -w;
    *(s32 *) (c7 + 0xc)   = -w;
    if (x <= *(s32 *) (c7 + 0xc)) {
        m                    = w * (x / w);
        t                    = *(s32 *) (c0 + 0xc);
        *(s32 *) (c3 + 0xc)  = m;
        *(s32 *) (c11 + 0x8) = m;
        *(s32 *) (c11 + 0x4) = t;
        r                    = w + t - m;
        *(s32 *) (c3 + 0x8)  = r;
        *(s32 *) (c7 + 0x10) = r;
        *(s32 *) (c0 + 0xc)  = r;
    } else if (x >= w) {
        m                    = w * (x / w);
        t                    = *(s32 *) (c0 + 0xc);
        *(s32 *) (c3 + 0x10) = m;
        *(s32 *) (c7 + 0x14) = m;
        *(s32 *) (c0 + 0xc)  = t - m;
    }
    *(s32 *) (c3 + 0x14) = 0;
    *(s32 *) (c7 + 0x18) = 0;
    tt                   = weather->t.v;
    if (tt == *(s32 *) (c7 + 0x18)) {
        Weather_SampleTrack(weather, fromPreset, *(Fx32 *) (c0 + 0xc), (s32 *) (c0 + 0x10), (s32 *) (c0 + 0x14),
                            (s32 *) (c0 + 0x18), (s32 *) (c1 + 0x0), (s32 *) (c1 + 0x4), (u16 *) (c0 + 0x0));
    } else {
        *(s32 *) (c3 + 0x18) = 0x1000;
        *(s32 *) (c8 + 0x0)  = 0x1000;
        if (tt == *(s32 *) (c8 + 0x0)) {
            Weather_SampleTrack(weather, toPreset, *(Fx32 *) (c0 + 0xc), (s32 *) (c0 + 0x10), (s32 *) (c0 + 0x14),
                                (s32 *) (c0 + 0x18), (s32 *) (c1 + 0x0), (s32 *) (c1 + 0x4), (u16 *) (c0 + 0x0));
        } else {
            Weather_SampleTrack(weather, fromPreset, *(Fx32 *) (c0 + 0xc), (s32 *) (c0 + 0x10), (s32 *) (c0 + 0x14),
                                (s32 *) (c0 + 0x18), (s32 *) (c1 + 0x0), (s32 *) (c1 + 0x4), (u16 *) (c0 + 0x0));
            Weather_SampleTrack(weather, toPreset, *(Fx32 *) (c0 + 0xc), (s32 *) (c1 + 0x8), (s32 *) (c1 + 0xc),
                                (s32 *) (c1 + 0x10), (s32 *) (c1 + 0x14), (s32 *) (c1 + 0x18), (u16 *) (c0 + 0x2));
            a0                    = *(s32 *) (c0 + 0x10);
            *(s32 *) (c14 + 0x8)  = a0;
            *(s32 *) (c11 + 0x14) = a0;
            d                     = *(s32 *) (c1 + 0x8) - a0;
            tt                    = weather->t.v;
            m                     = (s32) (((s64) d * tt + 0x800) >> 12);
            *(s32 *) (c11 + 0x10) = tt;
            *(s32 *) (c11 + 0xc)  = a0;
            r                     = m + *(s32 *) (c11 + 0xc);
            *(s32 *) (c4 + 0x0)   = r;
            *(s32 *) (c8 + 0x4)   = r;
            *(s32 *) (c0 + 0x10)  = r;
            a0                    = *(s32 *) (c0 + 0x14);
            *(s32 *) (c14 + 0xc)  = a0;
            *(s32 *) (c12 + 0x4)  = a0;
            d                     = *(s32 *) (c1 + 0xc) - a0;
            tt                    = weather->t.v;
            m                     = (s32) (((s64) d * tt + 0x800) >> 12);
            *(s32 *) (c12 + 0x0)  = tt;
            *(s32 *) (c11 + 0x18) = a0;
            r                     = m + *(s32 *) (c11 + 0x18);
            *(s32 *) (c4 + 0x4)   = r;
            *(s32 *) (c8 + 0x8)   = r;
            *(s32 *) (c0 + 0x14)  = r;
            *(s32 *) (c4 + 0x8)   = 0x8000000;
            *(s32 *) (c8 + 0xc)   = 0x8000000;
            if (*(s32 *) (c0 + 0x18) == *(s32 *) (c8 + 0xc)) {
                t                    = *(s32 *) (c1 + 0x10);
                *(s32 *) (c8 + 0x10) = t;
                *(s32 *) (c0 + 0x18) = t;
                t                    = *(s32 *) (c1 + 0x14);
                *(s32 *) (c8 + 0x14) = t;
                *(s32 *) (c1 + 0x0)  = t;
                t                    = *(s32 *) (c1 + 0x18);
                *(s32 *) (c8 + 0x18) = t;
                *(s32 *) (c1 + 0x4)  = t;
            } else {
                *(s32 *) (c4 + 0xc) = 0x8000000;
                *(s32 *) (c9 + 0x0) = 0x8000000;
                bq                  = *(volatile s32 *) (c1 + 0x10);
                if (*(s32 *) (c1 + 0x10) != *(s32 *) (c9 + 0x0)) {
                    *(Fx32 *) (c14 + 0x10) = *(Fx32 *) (c0 + 0x18);
                    a0                     = *(s32 *) (c14 + 0x10);
                    *(s32 *) (c12 + 0x10)  = a0;
                    dr                     = bq - a0;
                    tt                     = weather->t.v;
                    m                      = (s32) (((s64) dr * tt + 0x800) >> 12);
                    *(s32 *) (c12 + 0xc)   = tt;
                    *(s32 *) (c12 + 0x8)   = a0;
                    r                      = m + *(s32 *) (c12 + 0x8);
                    *(s32 *) (c4 + 0x10)   = r;
                    *(s32 *) (c9 + 0x4)    = r;
                    *(s32 *) (c0 + 0x18)   = r;
                    *(Fx32 *) (c14 + 0x14) = *(Fx32 *) (c1 + 0x0);
                    a0                     = *(s32 *) (c14 + 0x14);
                    *(s32 *) (c13 + 0x0)   = a0;
                    dg                     = *(s32 *) (c1 + 0x14) - a0;
                    tt                     = weather->t.v;
                    m                      = (s32) (((s64) dg * tt + 0x800) >> 12);
                    *(s32 *) (c12 + 0x18)  = tt;
                    *(s32 *) (c12 + 0x14)  = a0;
                    r                      = m + *(s32 *) (c12 + 0x14);
                    *(s32 *) (c4 + 0x14)   = r;
                    *(s32 *) (c9 + 0x8)    = r;
                    *(s32 *) (c1 + 0x0)    = r;
                    *(Fx32 *) (c14 + 0x18) = *(Fx32 *) (c1 + 0x4);
                    a0                     = *(s32 *) (c14 + 0x18);
                    *(s32 *) (c13 + 0xc)   = a0;
                    d                      = *(s32 *) (c1 + 0x18) - a0;
                    tt                     = weather->t.v;
                    m                      = (s32) (((s64) d * tt + 0x800) >> 12);
                    *(s32 *) (c13 + 0x8)   = tt;
                    *(s32 *) (c13 + 0x4)   = a0;
                    r                      = m + *(s32 *) (c13 + 0x4);
                    *(s32 *) (c4 + 0x18)   = r;
                    *(s32 *) (c9 + 0xc)    = r;
                    *(s32 *) (c1 + 0x4)    = r;
                }
            }
            h = *(u16 *) (c0 + 0x0);
            if (h == 0x8000) {
                *(u16 *) (c0 + 0x0) = *(u16 *) (c0 + 0x2);
            } else if (*(u16 *) (c0 + 0x2) != 0x8000) {
                d                    = *(u16 *) (c0 + 0x2) - h;
                tt                   = weather->t.v;
                *(s32 *) (c9 + 0x10) = tt;
                *(u16 *) (c0 + 0x0)  = h + (s32) (((s64) d * tt + 0x800) >> 12);
            }
        }
    }
    *(s32 *) (c5 + 0x0)  = 0x8000000;
    *(s32 *) (c9 + 0x14) = 0x8000000;
    if (*(s32 *) (c0 + 0x18) == *(s32 *) (c9 + 0x14)) {
        *(s32 *) (c5 + 0x4)  = 0;
        *(s32 *) (c9 + 0x18) = 0;
        *(s32 *) (c0 + 0x18) = 0;
        *(s32 *) (c5 + 0x8)  = 0;
        *(s32 *) (c10 + 0x0) = 0;
        *(s32 *) (c1 + 0x0)  = 0;
        *(s32 *) (c5 + 0xc)  = 0;
        *(s32 *) (c10 + 0x4) = 0;
        *(s32 *) (c1 + 0x4)  = 0;
    }
    if (*(u16 *) (c0 + 0x0) == 0x8000) {
        *(u16 *) (c0 + 0x0) = 0;
    }
    G3X_SetFog(1, 0, 6, *(u16 *) (c0 + 0x0));
    *(volatile u32 *) 0x4000358 =
        (u16) ((*(s32 *) (c0 + 0x18) >> 12) | ((*(s32 *) (c1 + 0x0) >> 12) << 5) | ((*(s32 *) (c1 + 0x4) >> 12) << 10)) |
        0x1f0000;
    t                    = *(s32 *) (c0 + 0x10);
    *(s32 *) (c10 + 0x8) = t;
    for (i = 0; i < 32; i++) {
        ii          = i * 4;
        fogTable[i] = (ii * t + 0x800) >> 12;
    }
    G3X_SetFogTable(fogTable);
    if (weather->id != 0xffff) {
        weather->alpha = *(s32 *) (c0 + 0x14) >> 12;
        Screen_SetBlendPlanes(8, 1);
        Screen_SetBlendAlpha(weather->alpha, 0x10 - weather->alpha);
        Bg_SetScrollXPixels(3, -(gCamera.x10 << 8) / gAngle360Deg);
        if (weather->count != 0) {
            weather->count--;
            if (weather->count == 0) {
                weather->count = weather->delay;
                weather->frame++;
                if (weather->frame >= 4) {
                    weather->frame = 0;
                }
                {
                    u16 id = weather->id;
                    s32 fr = weather->frame;
                    if (id != 0xffff && weather->alpha != 0) {
                        *(u8 *) (c13 + 0x14)  = (fr & 1) << 5;
                        *(u8 *) (c13 + 0x15)  = (fr >> 1) << 5;
                        *(u8 *) (c13 + 0x16)  = 0x20;
                        *(u8 *) (c13 + 0x17)  = 0x20;
                        *(u16 *) (c13 + 0x10) = 0;
                        *(u16 *) (c13 + 0x12) = 0;
                        Bg_LoadFile(3, id, 1, 0xf0, 0, 0, *(A16 *) (c13 + 0x10), *(B8 *) (c13 + 0x14), 0x105);
                    }
                }
            }
        }
    }
    if (weather->obj != 0) {
        weather->obj->vt->f3(weather->obj);
    }
}
