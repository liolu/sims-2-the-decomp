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

struct Pos {
    Fx32 x;
    Fx32 y;
    Pos() {}
    Pos(s32 a, s32 b) :
        x(a),
        y(b) {}
    Pos &operator=(const Pos &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
};

struct Screen;

struct Spr {
    void *vt;
    u32 flags;
    u8 pad8[0x14 - 8];
    u32 attr;
    u8 pad18[0x50 - 0x18];
    Pos pos;
    u8 pad58[0x90 - 0x58];
    Screen *owner;

    void SetPal(s32 p) {
        attr = (attr & ~0xf000) | ((p & 0xf) << 12);
    }
    void SetPrio(s32 p) {
        attr = (attr & ~0xc00) | ((p & 3) << 10);
    }
    void Hide() {
        flags &= ~1;
    }
};

struct Ent {
    u8 pad0[0x14];
    u32 x14;
    u8 pad18[0x2c - 0x18];
};

struct Game {
    u8 pad0[0x21e4];
    Ent ents[24];
};

struct Text {
    u8 pad0[8];
    s32 f8;
    u8 padc[0xd90 - 0xc];
    s32 fd90;
    s32 fd94;
    s32 fd98;
    s32 fd9c;
    s32 fda0;
    u8 fda4;
    u8 fda5;
};

struct Img {
    u8 pad0[8];
    u16 f8;
};

struct Screen {
    u8 pad0[0x24];
    Spr *list[15];
    Spr *x60;
    Spr *x64;
    Spr *x68;
    s32 x6c;
    s32 x70;
};

extern "C" {
extern C16 data_02122458;
extern C16 data_0212245c;
extern u8 data_02122460[];
extern u8 data_02122468[];
extern u8 data_02122470[];
extern s32 gSpamNpcs[];
extern u8 CNPCButton_vtable[];
extern u8 CActionButton_vtable[];
extern Text *gGame;
extern Game *gState;

void Screen_SetVideoModeAndReset(s32);
void Screen_SetDisplayBits(s32);
void Bg_SetControl(s32, C16);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void Text_SetLayer(C16);
void CPopupManager_LoadGraphics(Text *);
void Oam_ResetTiles(void);
Spr *Mem_New(s32, s32, s32);
void IActorStylus_Ctor(Spr *, u16);
Img *ObjectDef_GetNpc(s32);
void CActorSprite_SetResource(Spr *, void *);
void IActorStylus_SetRegionBox(Spr *, Fx32, Fx32, Fx32, Fx32);
Spr *CActorSprite_CtorAlloc(Spr *, s32);
void Text_SetFont(s32, s32, s32);
void Text_LoadInkPalette(s32, s32, s32);
void Bg_ClearLayerWithTile(s32, s32);
u8 *Text_GetString(s32);
s32 Text_DrawLine(s32, s32, s32, u8 *, s32);
void Game_ShowPopup(Text *, s32, s32, s32, s32, u8);

static inline void Show(s32 bg, s32 id, s32 fl) {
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
    Bg_LoadFile(bg, id, 0, 0, 0, 0x100, p, q, fl);
}

static inline void ShowZ(s32 bg, s32 id, s32 fl) {
    Show(bg, id, fl);
}

static inline void InitItem(Spr *e, u16 idx, Screen *o) {
    IActorStylus_Ctor(e, idx);
    e->vt    = CNPCButton_vtable;
    e->owner = o;
    e->SetPal(idx + 1);
    e->SetPrio(2);
    CActorSprite_SetResource(e, ObjectDef_GetNpc(gSpamNpcs[idx]));
    IActorStylus_SetRegionBox(e, Fx32(-0x10000), Fx32(-0x10000), Fx32(0x10000), Fx32(0x10000));
}

static inline void InitBtn(Spr *e, u16 idx, Screen *o) {
    IActorStylus_Ctor(e, idx);
    e->vt    = CActionButton_vtable;
    e->owner = o;
    e->SetPal(0);
    e->SetPrio(2);
}

static inline void ShowBg(s32 bg, s32 id) {
    ShowZ(bg, id, 0);
}

/* Opens the spam menu: shows the portraits of the already met NPCs among the 15 of gSpamNpcs, the cursor and both
 * buttons; text 0x986 if none. */
void CSpamMenu_Start(Screen *self) {
    C16 c;
    s32 firstNpc;
    s32 i;
    Spr *sprite;
    Text *popup;

    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(3, data_02122458);
    ShowBg(3, 0x1809);
    c = data_0212245c;
    Bg_SetControl(2, c);
    Text_SetLayer(c);
    popup       = gGame;
    popup->fd90 = 0;
    popup->fd94 = 4;
    popup->fd98 = 0x12;
    popup->fda0 = 0;
    popup->fd9c = 0;
    popup->fda4 = 1;
    popup->fda5 = 0;
    popup->f8   = 0;
    CPopupManager_LoadGraphics(popup);
    Oam_ResetTiles();
    firstNpc = -1;
    for (i = 0; i < 15; i++) {
        if (gState->ents[gSpamNpcs[i]].x14 & 1) {
            sprite = Mem_New(0x94, 0, 4);
            if (sprite != NULL) {
                InitItem(sprite, i, self);
            }
            self->list[i]      = sprite;
            self->list[i]->pos = Pos(((i % 5) * 0x29 + 0x2d) << 12, ((i / 5) * 0x27 + 0x50) << 12);
            if (firstNpc < 0) {
                firstNpc = i;
            }
        } else {
            self->list[i] = 0;
        }
    }
    sprite = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->x60 = sprite;
    self->x60->SetPal(0);
    self->x60->SetPrio(1);
    CActorSprite_SetResource(self->x60, data_02122460);

    sprite = Mem_New(0x94, 0, 4);
    if (sprite != NULL) {
        InitBtn(sprite, 1, self);
    }
    self->x64 = sprite;
    CActorSprite_SetResource(sprite, data_02122468);
    sprite->pos = Pos(0xc1000, 0x10000);
    IActorStylus_SetRegionBox(sprite, Fx32(0), Fx32(0), Fx32(0x20000), Fx32(0x20000));

    sprite = Mem_New(0x94, 0, 4);
    if (sprite != NULL) {
        InitBtn(sprite, 2, self);
    }
    self->x68 = sprite;
    CActorSprite_SetResource(sprite, data_02122470);
    sprite->pos = Pos(0x1d000, 0x25000);
    IActorStylus_SetRegionBox(sprite, Fx32(0), Fx32(0), Fx32(0x9c000), Fx32(0x18000));

    Text_SetFont(3, 0, 0);
    Text_LoadInkPalette(0x20, 0, 0);
    self->x70 = 0;
    if (firstNpc >= 0) {
        Bg_ClearLayerWithTile(2, 0);
        Text_DrawLine(1, 0x6b, 0x13, Text_GetString(ObjectDef_GetNpc(gSpamNpcs[firstNpc])->f8), 1);
        self->x6c      = firstNpc;
        self->x60->pos = self->list[firstNpc]->pos;
    } else {
        Bg_ClearLayerWithTile(2, 0);
        Game_ShowPopup(gGame, 0x986, -1, 0, 3, 1);
        self->x60->Hide();
        self->x68->Hide();
        self->x64->Hide();
    }
}
}
