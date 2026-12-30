/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
};

struct Ent {
    u8 pad0[4];
    s32 flags;
    u8 pad8[2];
    u16 id;
    u8 padC[8];
    u32 lo : 12;
    u32 state : 4;
    u32 hi : 16;
    u8 pad18[0x38];
    Vec2 pos;
    u8 pad58[0x3C];
    u8 on;
};

struct V {
    virtual s32 Test();
};

struct World {
    u8 pad[0x4678];
    V *objs[4];
};

struct Obj {
    u8 pad0[0x30];
    Ent *f30;
    Ent *f34;
    Ent *a;
    Ent *b;
    u8 pad40[0x34];
    s32 f74;
    s32 text;
    u8 pad7c[0x58];
    Ent *ents[3];
    s32 idx;
};

struct Anim {
    s32 a, b;
};

extern "C" {
extern World *gState;
extern Anim gActionButtonImages[];
void CActorSprite_SetResource(Ent *, Anim *);
void Text_ClearMapRow(s32 a, s32 b, s32 c);
void Text_SetFont(s32 a, s32 b, s32 c);
void *Text_GetString(s32 a);
s32 Text_DrawLine(s32 a, s32 b, s32 c, void *d, s32 e);
s32 Text_DrawWrapped(s32 a, s32 b, s32 c, s32 d, void *e, s32 f);
s32 GPMenu_IsToolOwned(V *);
void Palette_LoadObjFile(s32 a, s32 b, s32 c);

/* Selects tool idx (0 to 2): shows its name (text 0x7B0 + idx), its description (0x7B4 + idx) and the selection
 * frame. */
void GPMenu_CTabPockets_SelectTool(Obj *self, s32 idx) {
    Text_ClearMapRow(4, 1, 0x1B);
    Text_ClearMapRow(4, 2, 0x1B);
    Text_ClearMapRow(4, 4, 0x1B);
    Text_ClearMapRow(4, 5, 0x1B);
    Text_ClearMapRow(4, 6, 0x1F);
    Text_ClearMapRow(4, 7, 0x1F);
    Text_ClearMapRow(4, 8, 0x1F);
    Text_SetFont(3, 0, 0);
    if (idx + 0x7B0 == 0) {
        self->text = Text_DrawLine(1, 0x80, 0xB, Text_GetString(0x72C), 1);
    } else {
        self->text = Text_DrawLine(1, 0x80, 0xB, Text_GetString(0x72C), 1);
        self->text = Text_DrawLine(self->text, 0x30, 0x22, Text_GetString(idx + 0x7B0), 0);
    }
    Text_SetFont(0, 0, -1);
    self->text = Text_DrawWrapped(self->text, 0x30, 0x30, 0xC7, Text_GetString(idx + 0x7B4), 0);
    self->f30->flags &= ~1;
    self->f74 = -1;
    if (GPMenu_IsToolOwned(gState->objs[idx])) {
        self->f34->flags &= ~1;
        self->f34->pos = self->ents[idx]->pos;
        if (gState->objs[idx]->Test()) {
            Palette_LoadObjFile(0x8A5, 0x50, 0x10);
        } else {
            Palette_LoadObjFile(0x1799, 0x50, 0x10);
        }
    } else {
        self->f34->flags |= 1;
        self->f34->pos = self->ents[idx]->pos;
        Palette_LoadObjFile(0x1799, 0x50, 0x10);
    }
    Ent *useButton = self->a;
    if (useButton->on != 0) {
        useButton->state = 1;
        CActorSprite_SetResource(useButton, &gActionButtonImages[useButton->id * 2 + 2]);
        useButton->on = 0;
    }
    Ent *discardButton = self->b;
    if (discardButton->on != 0) {
        discardButton->state = 1;
        CActorSprite_SetResource(discardButton, &gActionButtonImages[discardButton->id * 2 + 2]);
        discardButton->on = 0;
    }
    self->idx = idx;
}
}
