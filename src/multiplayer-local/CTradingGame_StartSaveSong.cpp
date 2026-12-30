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
    Row rows[5];
    u8 pad7c[0xc0 - 0x7c];
    s32 sel;
    s32 text;
};

struct Anim {
    u8 b[8];
};

struct Save {
    u8 pad[0xa4];
    s32 slot;
};

extern "C" {
extern Anim data_02127a98[];
extern Anim data_02127ac8[];
extern u8 gTradingTexts[];
extern u8 data_02127a28[];
extern u8 data_021279e0[];
extern u8 data_02127a18[];
extern u8 data_02127a20[];
extern u8 data_021279d0[];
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
s32 Card_ReadPagePart(s32, s32, s32, s32, void *, s32, s32, s32);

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

/* Shows step 7: the 3 saved songs with their names, the received song and the "Overwrite" button (0x80F). */
void CTradingGame_StartSaveSong(Obj *self) {
    s32 textTile;
    s32 i;
    u8 j;

    self->sel = -1;
    textTile  = Text_DrawLine(1, 0x7f, 0xc, Text_GetString(0x7ea), 1);

    const Vec2 pos[5] = {
        Vec2(0xd2000, 0x20000), Vec2(0xd2000, 0x3e000), Vec2(0xd2000, 0x5c000), Vec2(0xd2000, 0x7a000), Vec2(0xd2000, 0x98000),
    };
    u8 name[0x14];

    for (i = 0; i < 3; i++) {
        Make(&self->rows[i].icon, 0, gTradingTexts, pos[i].x, pos[i].y, 2);
        Make(&self->rows[i].cursor, 1, &data_02127a98[i], pos[i].x, pos[i].y, 1);
        self->rows[i].cursor->flags &= ~1;
        Make(&self->rows[i].frame, 3, &data_02127ac8[i], pos[i].x, pos[i].y, 1);
    }
    Make(&self->rows[3].icon, 0, gTradingTexts, pos[3].x, pos[3].y, 2);
    Make(&self->rows[3].cursor, 1, data_02127a28, pos[3].x, pos[3].y, 1);
    self->rows[3].cursor->flags &= ~1;
    Make(&self->rows[3].frame, 3, data_021279e0, pos[3].x, pos[3].y, 1);
    Make(&self->rows[4].icon, 0, gTradingTexts, pos[4].x, pos[4].y, 2);
    Make(&self->rows[4].cursor, 1, data_02127a18, pos[4].x, pos[4].y, 1);
    self->rows[4].cursor->flags &= ~1;
    Make(&self->rows[4].frame, 3, data_02127a20, pos[4].x, pos[4].y, 1);
    textTile = Text_DrawLine(textTile, 0x35, data_021279d0[4], Text_GetString(0x80f), 0);
    for (j = 0; j < 3; j++) {
        if (Card_HasPage(gCardPages, 2, gLoadSave.slot, j) != 0) {
            Card_ReadPagePart(gCardPages, 2, gLoadSave.slot, j, name, 0x10, 0, 0);
            textTile = Text_DrawLine(textTile, 0x35, data_021279d0[j], (s32) name, 0);
        }
    }
    Text_DrawLine(textTile, 0x35, data_021279d0[3], self->text, 0);
}
}
