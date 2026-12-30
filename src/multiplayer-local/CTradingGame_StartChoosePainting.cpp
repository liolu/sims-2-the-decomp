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
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(s32 ax, s32 ay) {
        x.v = ax;
        y.v = ay;
    }
};

struct Spr {
    u8 pad[4];
    u32 flags;
    u8 pad8[0x50 - 8];
    Fx32 x;
    Fx32 y;
};

struct Row {
    Spr *icon;
    Spr *frame;
    Spr *cursor;
};

struct Obj {
    u8 pad[0x40];
    Row rows[7];
    u8 pad94[0xc0 - 0x94];
    s32 sel;
    void *buf;
};

struct Anim {
    u8 b[8];
};

struct Save {
    u8 pad[0xa4];
    s32 slot;
};

struct Rect {
    s16 x, y, w, h;
};

extern "C" {
extern Anim data_02127a98[];
extern Anim data_02127ac8[];
extern u8 data_021279d8[];
extern u8 gTradingTexts[];
extern u8 data_021279e8[];
extern u8 data_02127a38[];
extern Rect data_02127af8[];
extern s32 gCardPages;
extern Save gLoadSave;

s32 Text_GetString(s32);
s32 Text_DrawLine(s32, s32, s32, s32, s32);
Spr *Mem_New(s32, s32, s32);
Spr *CActorSprite_CtorAlloc(Spr *, s32);
void CActorSprite_SetPaletteSlot(Spr *, s32);
void CActorSprite_SetResource(Spr *, void *);
void CActorSprite_SetPriority(Spr *, s32);
s32 Card_HasPage(s32, s32, s32, s32);
void *Mem_NewArray(s32, s32, s32);
void Mem_Set(void *, s32, s32);

static inline void Make(Spr **pp, s32 pal, void *anim, Fx32 px, Fx32 py, s32 prio) {
    Spr *s = Mem_New(0x74, 0, 4);
    if (s != 0) {
        s = CActorSprite_CtorAlloc(s, 0);
    }
    *pp = s;
    CActorSprite_SetPaletteSlot(*pp, pal);
    CActorSprite_SetResource(*pp, anim);
    (*pp)->x.v = px.v;
    (*pp)->y.v = py.v;
    CActorSprite_SetPriority(*pp, prio);
}

/* Shows step 2: the player's 6 painting slots and the "Send" button (0x80A), and reserves a 0x4400-byte read
 * buffer at +0xC4. */
void CTradingGame_StartChoosePainting(Obj *self) {
    s32 textTile;
    s32 i;
    u8 j;

    textTile  = Text_DrawLine(1, 0x7f, 0xc, Text_GetString(0x7ea), 1);
    self->sel = -1;

    const Vec2 pos[7] = {
        Vec2(0x7b000, 0x23000), Vec2(0x7b000, 0x4b000), Vec2(0x7b000, 0x73000), Vec2(0xf3000, 0x23000),
        Vec2(0xf3000, 0x4b000), Vec2(0xf3000, 0x73000), Vec2(0xcb000, 0x99000),
    };

    for (i = 0; i < 6; i++) {
        Make(&self->rows[i].icon, 0, data_021279d8, pos[i].x, pos[i].y, 2);
        Make(&self->rows[i].cursor, 1, &data_02127a98[i], pos[i].x, pos[i].y, 1);
        self->rows[i].cursor->flags &= ~1;
        Make(&self->rows[i].frame, 3, &data_02127ac8[i], pos[i].x, pos[i].y, 1);
    }
    Make(&self->rows[6].icon, 0, gTradingTexts, pos[6].x, pos[6].y, 2);
    Make(&self->rows[6].cursor, 1, data_021279e8, pos[6].x, pos[6].y, 1);
    self->rows[6].cursor->flags &= ~1;
    Make(&self->rows[6].frame, 3, data_02127a38, pos[6].x, pos[6].y, 1);
    textTile = Text_DrawLine(textTile, 0x28, 0xaa, Text_GetString(0x80a), 0);
    for (j = 0; j < 6; j++) {
        if (Card_HasPage(gCardPages, 1, gLoadSave.slot, j) != 0) {
            if (j < 3) {
                textTile = Text_DrawLine(textTile, 0x14, data_02127af8[j].y + 0x11, Text_GetString(0x1e0), 0);
            } else {
                textTile = Text_DrawLine(textTile, 0x8a, data_02127af8[j].y + 0x11, Text_GetString(0x1e0), 0);
            }
        }
    }
    self->buf = Mem_NewArray(0x4400, 3, 4);
    Mem_Set(self->buf, 0, 0x4400);
}
}
