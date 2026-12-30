/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
void Text_ClearMapRow(s32 a, s32 b, s32 c);
void Text_SetFont(s32 a, s32 b, s32 c);
void *Text_GetString(s32 a);
s32 Text_DrawLine(s32 a, s32 b, s32 c, void *d, s32 e);
s32 Text_DrawWrapped(s32 a, s32 b, s32 c, s32 d, void *e, s32 f);
void Palette_LoadObjFile(s32 a, s32 b, s32 c);
}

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

struct Spr {
    u8 pad0[4];
    s32 flags;
    u8 pad8[0x48];
    Vec2 pos;
};

struct Info {
    u8 pad0[4];
    s32 name;
    u16 desc;
};

struct Obj {
    u8 pad0[0x18];
    Spr *icons[6];
    Spr *f30;
    Spr *f34;
    u8 pad38[8];
    Info *f40[6];
    Info *f58[6];
    u8 pad70[4];
    s32 sel;
    s32 text;
};

/* Selects pocket cell idx: shows the item name, its description (text object number + 0x336) and the frame. */
extern "C" void GPMenu_CTabPockets_SelectItem(Obj *self, s32 idx) {
    u16 desc;

    Text_ClearMapRow(4, 1, 0x1B);
    Text_ClearMapRow(4, 2, 0x1B);
    Text_ClearMapRow(4, 4, 0x1B);
    Text_ClearMapRow(4, 5, 0x1B);
    Text_ClearMapRow(4, 6, 0x1F);
    Text_ClearMapRow(4, 7, 0x1F);
    Text_ClearMapRow(4, 8, 0x1F);
    desc = self->f58[idx]->desc;
    Text_SetFont(3, 0, 0);
    if (desc == 0) {
        self->text = Text_DrawLine(1, 0x80, 0xB, Text_GetString(0x72C), 1);
    } else {
        self->text = Text_DrawLine(1, 0x80, 0xB, Text_GetString(0x72C), 1);
        self->text = Text_DrawLine(self->text, 0x30, 0x22, Text_GetString(desc), 0);
    }
    Text_SetFont(0, 0, -1);
    self->text     = Text_DrawWrapped(self->text, 0x30, 0x30, 0xC7, Text_GetString(self->f40[idx]->name + 0x336), 0);
    self->f30->pos = self->icons[idx]->pos;
    self->f30->flags &= ~1;
    self->f34->flags &= ~1;
    Palette_LoadObjFile(0x8A5, 0x50, 0x10);
    self->sel = idx;
}
