/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 priority : 2;
    u16 charBase : 3;
    u16 unk5 : 2;
    u16 colorMode : 1;
    u16 screenBase : 5;
    u16 ext : 1;
    u16 size : 2;
} BgCnt;

typedef struct {
    s16 x, y;
} Pt;

typedef struct {
    s32 x, y;
} V2;

typedef struct {
    u8 pad[0x50];
    s32 x;
    s32 y;
} Spr;

typedef struct {
    u8 count;
    u8 pad[3];
    s32 base;
} Ent;

typedef struct {
    u32 f0;
    Pt pos;
    Pt sz8;
    Pt cell;
    Pt grid;
    BgCnt bg;
    u16 pad16;
    u32 arr[16];
    Spr *spr;
    u8 f5c;
    u8 pad5d[0x21];
    Pt a;
    Pt b;
    u16 ids[0x23];
    u8 padbc;
    u8 fbd;
    u8 fbe;
    u8 padbf;
    u8 fc0;
    u8 padc1;
    u16 fc2;
    u8 fc4;
} Obj;

void Bg_FillTileByControl(BgCnt *, u16);
void Text_LoadInkPalettes(s32, s32, s32, s32, s32);
void *Mem_New(s32, s32, s32);
Spr *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_SetPaletteSlot(Spr *, u8);
void CActorSprite_SetResource(Spr *, void *);
void CActorSprite_SetPriority(Spr *, u8);
void Bg_FillMapRectAt(u8 *, s32, s32, s32, s32, u16);
void Text_SetLayer(BgCnt);
void Text_SetFont(s32, s32, s32);
s32 Text_GetString(s32);
s32 Text_DrawLine(s32, s32, s32, s32, s32);

extern s32 gScreen;
extern u8 data_021224b4[];
extern Ent data_021224bc[];

/* Sets up and draws the touch keyboard (9 columns, 19 x 30 cells): tabRects = tab rectangles, maxLength = maximum
 * length, inputPos = typed text position, boardPos = keyboard position. */
void Keyboard_Open(Obj *keyboard, u32 tabRects, u8 maxLength, Pt inputPos, Pt boardPos, BgCnt bg, u16 mapTile, u8 paletteSlot,
                   u8 drawPriority) {
    s32 i;
    s32 j;
    s32 nextTile;
    void *mem;
    s32 x;
    s32 y;
    volatile V2 v;
    volatile V2 t;
    s32 label;

    keyboard->fc4    = 1;
    keyboard->f0     = tabRects;
    keyboard->bg     = bg;
    keyboard->fc2    = mapTile;
    keyboard->fc0    = drawPriority;
    keyboard->fbd    = maxLength;
    keyboard->a.x    = inputPos.x;
    keyboard->a.y    = inputPos.y;
    keyboard->b.x    = inputPos.x;
    keyboard->b.y    = inputPos.y;
    keyboard->f5c    = 0;
    keyboard->pos.x  = boardPos.x;
    keyboard->pos.y  = boardPos.y;
    keyboard->cell.x = 19;
    keyboard->cell.y = 30;
    keyboard->sz8.x  = 19;
    keyboard->sz8.y  = 30;
    keyboard->grid.x = 9;
    keyboard->grid.y = 3;
    for (j = 0; j < 16; j++) {
        keyboard->arr[j] = 0;
    }
    Bg_FillTileByControl(&keyboard->bg, keyboard->fc2);
    Text_LoadInkPalettes(0x2e, 0x2e, 0x20, 0x21, 0);
    Text_LoadInkPalettes(0x2e, 0x2e, 0x20, 0x21, 1);
    mem = Mem_New(0x74, 0, 4);
    if (mem != NULL) {
        mem = CActorSprite_CtorAlloc(mem, 0);
    }
    keyboard->spr    = mem;
    x                = (boardPos.x + 0x55) << 12;
    y                = (boardPos.y + 0x61) << 12;
    v.x              = x;
    t.x              = x;
    keyboard->spr->x = x;
    v.y              = y;
    t.y              = y;
    keyboard->spr->y = y;
    CActorSprite_SetPaletteSlot(keyboard->spr, paletteSlot);
    CActorSprite_SetResource(keyboard->spr, data_021224b4);
    CActorSprite_SetPriority(keyboard->spr, keyboard->fc0);
    nextTile      = keyboard->fc2 + 1;
    keyboard->fbe = 0;
    Bg_FillMapRectAt((u8 *) ((gScreen << 21) + 0x6000000 + (keyboard->bg.screenBase << 11)), keyboard->pos.x >> 3,
                     keyboard->pos.y >> 3, (keyboard->grid.x * 19 + 7) >> 3, (keyboard->grid.y * 30 + 7) >> 3, keyboard->fc2);
    Text_SetLayer(keyboard->bg);
    Text_SetFont(4, 6, -1);
    for (i = 0; i < data_021224bc[keyboard->fbe].count; i++) {
        label            = Text_GetString(i + data_021224bc[keyboard->fbe].base);
        x                = keyboard->pos.x + keyboard->cell.x * (i % 9) + 8;
        y                = keyboard->pos.y + keyboard->cell.y * (i / 9) + 4;
        keyboard->ids[i] = nextTile;
        nextTile         = Text_DrawLine(nextTile, x, y, label, 1);
    }
}
