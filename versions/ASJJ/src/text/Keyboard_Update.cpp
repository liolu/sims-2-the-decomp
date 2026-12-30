/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Pt {
    u16 x;
    u16 y;
};

struct SPt {
    s16 x;
    s16 y;
};

struct Grid {
    s16 x, y;
    s16 w, h;
    s16 cw, ch;
    s16 nx, ny;
};

struct BgCnt {
    u16 priority : 2;
    u16 charBase : 3;
    u16 unk5 : 2;
    u16 colorMode : 1;
    u16 screenBase : 5;
    u16 ext : 1;
    u16 size : 2;
};

struct V {
    virtual void f0();
    virtual void f1();
};

struct Touch {
    u8 flags;
    u8 pad[0x29];
    Pt p;
};

struct Tbl {
    u8 n;
    u8 pad[3];
    s32 base;
};

struct O {
    void *rects;
    Grid g;
    BgCnt bg;
    u16 pad16;
    V *items[16];
    u8 *x58;
    u16 x5c[0x13];
    s16 x82;
    s16 x84;
    u16 ids[0x1b];
    u8 xac[0x10];
    u8 count;
    u8 max;
    u8 page;
    s8 sel;
    u8 xc0;
    u8 xc1;
    u16 baseId;
};

extern "C" {
extern Touch *gStylus;
extern s32 gScreen;
extern Tbl data_021224bc[];
s32 Stylus_FindRect(Touch *, Pt, void *, s32, s32 *);
s32 Stylus_GetGridCell(Touch *, Pt, Grid *, SPt *);
void Bg_FillMapRectAt(u8 *, s32, s32, s32, s32, u16);
void Text_SetLayer(BgCnt);
void Text_SetFont(s32, s32, s32);
u8 *Text_GetString(s32);
s32 Text_DrawLine(s32, s32, s32, u8 *, s32);
void Sound_Play(s32);
void Keyboard_TypeChar(void *, u8 *);
void CActorSprite_SetFrame(u8 *, s32);

static inline void DrawCell(O *o, s32 i, s32 color) {
    u8 *name;
    s32 x;
    s32 y;

    name = Text_GetString(i + data_021224bc[o->page].base);
    x    = o->g.x + o->g.cw * (i % 9) + 8;
    y    = o->g.y + o->g.ch * (i / 9) + 4;
    Text_SetLayer(o->bg);
    Text_SetFont(4, color, -1);
    Text_DrawLine(o->ids[i], x, y, name, 1);
}

static inline s32 InRect(u16 px, u16 py, u16 x, u16 y, u16 w, u16 h) {
    s32 hit;
    if (px >= x && px < x + w && py >= y && py < y + h) {
        hit = 1;
    } else {
        hit = 0;
    }
    return hit;
}

static inline void Backspace(O *o) {
    if (o->count != 0) {
        o->count--;
        if (o->items[o->count] != 0) {
            o->items[o->count]->f1();
        }
        o->items[o->count] = 0;
        o->x82 -= o->xac[o->count];
        o->x5c[o->count] = 0;
    }
}

/* Handles the stylus on the keyboard (tabs, letters, erase). Returns the text id of the letter, 0xC37 + page,
 * 0xC3A = erase, 0xC3B = nothing. */
s32 Keyboard_Update(O *keyboard) {
    Touch *touch;
    Pt pen;
    SPt cell;
    s32 tab;
    u32 keyIndex;
    s32 textId;
    u8 *label;
    s32 i;
    s32 nextTile;
    s32 x;
    s32 y;

    touch = gStylus;
    if ((((u32) (touch->flags << 27)) >> 31) != 0) {
        pen = touch->p;
        if (Stylus_FindRect(touch, pen, keyboard->rects, 3, &tab) != 0) {
            if (tab != keyboard->page) {
                nextTile       = keyboard->baseId + 1;
                keyboard->page = tab;
                Bg_FillMapRectAt((u8 *) ((gScreen << 21) + 0x6000000 + (keyboard->bg.screenBase << 11)), keyboard->g.x >> 3,
                                 keyboard->g.y >> 3, (keyboard->g.nx * 19 + 7) >> 3, (keyboard->g.ny * 30 + 7) >> 3,
                                 keyboard->baseId);
                Text_SetLayer(keyboard->bg);
                Text_SetFont(4, 6, -1);
                for (i = 0; i < data_021224bc[keyboard->page].n; i++) {
                    label            = Text_GetString(i + data_021224bc[keyboard->page].base);
                    x                = keyboard->g.x + keyboard->g.cw * (i % 9) + 8;
                    y                = keyboard->g.y + keyboard->g.ch * (i / 9) + 4;
                    keyboard->ids[i] = nextTile;
                    nextTile         = Text_DrawLine(nextTile, x, y, label, 1);
                }
                Sound_Play(0x15a);
                return tab + 0xc37;
            }
        } else if (Stylus_GetGridCell(gStylus, pen, &keyboard->g, &cell) != 0) {
            keyIndex = cell.y * 9 + cell.x;
            if (keyIndex >= data_021224bc[keyboard->page].n) {
                return 0xc3b;
            }
            textId        = keyIndex + data_021224bc[keyboard->page].base;
            label         = Text_GetString(textId);
            keyboard->sel = keyIndex;
            DrawCell(keyboard, keyboard->sel, 9);
            Keyboard_TypeChar(keyboard, label);
            Sound_Play(0x16b);
            return textId;
        } else {
            if (InRect(pen.x, pen.y, keyboard->g.x + 0x45, keyboard->g.y + 0x51, 0x20, 0x18) != 0) {
                keyboard->sel = 0x1a;
                CActorSprite_SetFrame(keyboard->x58, 1);
                Backspace(keyboard);
                Sound_Play(0x160);
                return 0xc3a;
            }
        }
    } else if ((((u32) (touch->flags << 26)) >> 31) != 0) {
        i = keyboard->sel;
        if (i != -1) {
            if (i == 0x1a) {
                CActorSprite_SetFrame(keyboard->x58, 0);
            } else {
                DrawCell(keyboard, i, 6);
            }
            keyboard->sel = -1;
        }
    }
    return 0xc3b;
}
}
