/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} C16;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Spr {
    u8 pad[4];
    u32 f4;
    u8 pad8[0x50 - 8];
    Fx32 x;
    Fx32 y;
};

typedef struct {
    u8 frame;
    u8 timer;
    u8 id;
    u8 active;
} Anim;

struct Sub20 {
    u8 pad[0xa];
    u16 fa;
};

struct Ctx {
    u8 pad[0x20];
    Sub20 *f20;
};

struct G {
    Ctx *f0;
    Anim a[3];
    u8 f10;
    u8 f11;
    u8 f12;
};

struct Ent {
    u8 f0;
    u8 pad[0x2b];
};

struct Big {
    u8 pad[0x2140];
    u8 tbl[0xb6];
    Ent ents[1];
};

struct P {
    u8 pad[0xc];
    Ctx *fc;
    u8 pad10[0x24 - 0x10];
    Spr **objs;
    u8 pad28[4];
    void *txt[3];
    void *f38;
};

typedef u16 Pal[16];

struct Def {
    u8 b[8];
};

extern "C" {
extern G *data_0213e70c;
extern C16 data_02125f5c;
extern Big *gState;
extern u8 data_02125f60[];
extern u8 data_02125f64[][2];
extern u8 data_02125f6c[][2];
extern Def data_02125f74;
extern Def data_02125f7c;
extern Def data_02125f84;
extern Def data_02125f8c;
extern C16 data_02125f94[];
extern u16 data_02125fb4[];
extern u16 data_02125fd4[][5];
extern Def data_02125ff4[];
extern s32 gScreen;
extern u8 data_02134fe8[];

G *Mem_New(s32, s32, s32);
void Mem_Set(void *, s32, s32);
void Screen_SetVideoModeAndReset(s32);
void Screen_SetDisplayBits(s32);
void Bg_SetControl(s32, C16);
void Bg_ClearLayerWithTile(s32, s32);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void Screen_SetBlendPlanes(s32, s32);
void Screen_SetBlendAlpha(s32, s32);
void Text_LoadInkPalettes(s32, s32, s32, s32, s32);
void Text_SetFont(s32, s32, s32);
void SpriteGroup_CreateAt(Spr ***, Def *, s32);
void CActorSprite_SetPaletteSlot(Spr *, s32);
void CActorSprite_SetPriority(Spr *, s32);
void Oam_LoadPaletteSlot(s32, u16 *);
s32 Text_GetString(s32);
void *CActorSprite_CreateText(s32 *);
void CActorSprite_CenterTextAt(void *, s32, s32);
void Bg_LoadFileWithControl(C16, u16, u16, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void Bg_SetControlHidden(s32, C16);
void Palette_LoadObjFile(s32, s32, s32);
s32 RomBin_Load(s32);
void *Palette_StartAnimation(void *, u16 *, s32, void *, Fx32);

static inline void Show(s32 bg, s32 id) {
    U16Pair p;
    U8Quad q;
    u8 *pb;
    u16 *ph;
    pb    = (u8 *) &q;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) &p;
    ph[0] = 0;
    ph[1] = 0;
    Bg_LoadFile(bg, id, 0, 0, 0, 0x100, p, q, 0);
}

static inline void Play2(s32 i, s32 fl, U16Pair ha) {
    U8Quad hb;
    u8 *pb;
    pb    = (u8 *) &hb;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    Bg_LoadFileWithControl(data_02125f94[data_0213e70c->f10], data_02125fd4[i][0], 1, 0, 0, 0, 0, ha, hb, fl | 1);
}

static inline void Play(s32 i, s32 fl) {
    U16Pair ha;
    ha.a = 0;
    ha.b = 0;
    Play2(i, fl, ha);
}

static inline void Show2(s32 bg, s32 id) {
    Show(bg, id);
}

/* Opens the social game screen: creates the three action buttons, their icons and names (text 0x7B7 + mood x 3 +
 * button). */
void CSocialScreen_Start(P *self) {
    s32 i;
    s32 moodIndex;
    s32 x;
    s32 y;
    s32 t;
    Anim *a;
    s32 loadFlags;
    u8 nameY;
    void *paletteAnim;
    s32 j3, j6, j9, j12, paletteSlot;
    u8 oldPlane;

    data_0213e70c = (G *) Mem_New(0x14, 3, 4);
    Mem_Set(data_0213e70c, 0, 0x14);
    data_0213e70c->f0 = self->fc;
    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(3, data_02125f5c);
    Bg_ClearLayerWithTile(3, 0);
    Show2(3, 0x88c);
    Screen_SetBlendPlanes(8, 0x20);
    Screen_SetBlendAlpha(6, 0);
    data_0213e70c->f10 = 3;
    moodIndex          = gState->ents[data_0213e70c->f0->f20->fa].f0;
    if (moodIndex > 4) {
        moodIndex = 0;
    }
    data_0213e70c->f11 = gState->tbl[moodIndex];
    data_0213e70c->f12 = 0xff;
    Text_LoadInkPalettes(0x20, 0x2e, 0x2e, 0x2e, 1);
    Text_SetFont(3, 0, 0);
    for (i = 0; i < 3; i++) {
        a = &data_0213e70c->a[i];
        Bg_SetControl(i, data_02125f94[i]);
        Bg_ClearLayerWithTile(i, 0);
        a->id = i;
        SpriteGroup_CreateAt(&self->objs, &data_02125f7c, i);
        CActorSprite_SetPaletteSlot(self->objs[i], 1);
        CActorSprite_SetPriority(self->objs[i], 3);
        x                = data_02125f6c[i][0] << 12;
        self->objs[i]->x = Fx32(x);
        y                = data_02125f6c[i][1] << 12;
        self->objs[i]->y = Fx32(y);
        j3               = i + 3;
        SpriteGroup_CreateAt(&self->objs, &data_02125f84, j3);
        CActorSprite_SetPaletteSlot(self->objs[j3], 2);
        CActorSprite_SetPriority(self->objs[j3], 2);
        self->objs[j3]->x = Fx32(x);
        self->objs[j3]->y = Fx32(y);
        j6                = i + 6;
        SpriteGroup_CreateAt(&self->objs, &data_02125f8c, j6);
        CActorSprite_SetPaletteSlot(self->objs[j6], 3);
        CActorSprite_SetPriority(self->objs[j6], 1);
        self->objs[j6]->x = Fx32(x);
        self->objs[j6]->y = Fx32(y);
        self->objs[j6]->f4 &= ~1;
        j9 = i + 9;
        SpriteGroup_CreateAt(&self->objs, &data_02125ff4[moodIndex * 3 + i], j9);
        paletteSlot = i + 6;
        Oam_LoadPaletteSlot(paletteSlot, &data_02125fb4[moodIndex * 3 + i]);
        CActorSprite_SetPaletteSlot(self->objs[j9], paletteSlot);
        CActorSprite_SetPriority(self->objs[j9], 0);
        self->objs[j9]->x = Fx32(x);
        self->objs[j9]->y = Fx32(y);
        j12               = i + 12;
        SpriteGroup_CreateAt(&self->objs, &data_02125f74, j12);
        CActorSprite_SetPaletteSlot(self->objs[j12], 5);
        CActorSprite_SetPriority(self->objs[j12], 1);
        self->objs[j12]->x = Fx32(data_02125f64[i][0] << 12);
        nameY              = data_02125f64[i][1];
        self->objs[j12]->y = Fx32(nameY << 12);
        t                  = Text_GetString(0x7b7 + moodIndex * 3 + i);
        self->txt[i]       = CActorSprite_CreateText(&t);
        CActorSprite_CenterTextAt(self->txt[i], data_02125f60[i], nameY);
        if (i == 2) {
            loadFlags = 0x200;
        } else {
            loadFlags = 0;
        }
        Play(i, loadFlags);
        Bg_SetControlHidden(i, data_02125f94[data_0213e70c->f10]);
        oldPlane               = data_0213e70c->a[i].id;
        data_0213e70c->a[i].id = data_0213e70c->f10;
        data_0213e70c->f10     = oldPlane;
    }
    Palette_LoadObjFile(0x3ee, 0x10, 0x10);
    Palette_LoadObjFile(0x3f7, 0x20, 0x10);
    Palette_LoadObjFile(0x3e8, 0x30, 0x10);
    Palette_LoadObjFile(0x1eba, 0x50, 0x10);
    paletteAnim = Mem_New(0x18, 3, 4);
    if (paletteAnim != 0) {
        paletteAnim = Palette_StartAnimation(paletteAnim, &((Pal *) (0x5000200 + (gScreen << 10)))[4][1],
                                             RomBin_Load(0x3f8) + 2, data_02134fe8, Fx32(0));
    }
    self->f38 = paletteAnim;
}
}
