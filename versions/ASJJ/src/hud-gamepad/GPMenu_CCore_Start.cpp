/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 a, b;
} HH;
typedef struct {
    u8 a, b, c, d;
} B4;
typedef struct {
    s32 v;
} W;
typedef struct {
    s32 x, y;
} Pos;
typedef struct {
    u16 a, b, c, d;
} Tbl;
typedef struct {
    u8 b[8];
} Anim;
typedef struct {
    u16 pri : 2;
    u16 chr : 3;
    u16 b5 : 1;
    u16 mos : 1;
    u16 col : 1;
    u16 scr : 5;
    u16 ext : 1;
    u16 size : 2;
} BgCnt;

struct Item {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
};

typedef struct {
    u8 raw[0x10];
    s32 f10;
    s32 f14;
    u8 f18;
    u8 pad[3];
} Blk;

typedef struct {
    u8 pad0[8];
    s32 x8;
    s32 xc;
    s32 x10;
    u8 pad14[0x2a - 0x14];
    BgCnt bg[5];
    Item *items[5];
    u8 *spr[5];
    u8 *spr2[2];
    s32 cur;
    s32 x68;
    s32 x6c;
    s32 x70;
    u8 x74;
    u8 pad75[3];
    s32 scr;
    s32 chr;
    u8 x80[0x40];
    BgCnt bg2[2];
    s32 xc4;
    u8 padc8[0xe4 - 0xc8];
    u8 xe4;
    u8 pade5[0x108 - 0xe5];
    u8 x108;
    u8 x109;
    u8 pad10a[2];
    u8 *x10c;
    u8 *x110;
} Obj;

extern "C" {
extern u8 GPMenu_IGPTab_vtable[];
extern u8 GPMenu_CTabInteract_vtable[];
extern u8 GPMenu_CTabPockets_vtable[];
extern u8 GPMenu_CTabGoals_vtable[];
extern u8 GPMenu_CTabRelations_vtable[];
extern u8 GPMenu_CTabOptions_vtable[];
extern u8 GPMenu_CTab_vtable[];
extern u8 GPMenu_CCellPhoneButton_vtable[];
extern u8 GPMenu_CRatarangButton_vtable[];
extern Tbl data_0211f3b4[];
extern BgCnt data_0211f35c;
extern BgCnt data_0211f360;
extern BgCnt data_0211f358;
extern u16 data_0211f364[];
extern Anim data_0211f384[];
extern Anim data_0211f38c;
extern Anim data_0211f394;
extern Anim data_0211f39c;
extern u8 *gGame;
extern u8 *gState;
extern Pos data_0213df60;
extern Pos data_0213df68[];
extern GameWorld *gWorld;
extern s32 gScreen;

void Screen_SetVideoModeAndReset(s32);
u8 *Mem_New(s32, s32, s32);
void CListManager_CtorStatic(void *);
void CListManager_SetBlockSize(void *, s32);
s32 Text_GetLanguage(void);
s32 RomBin_GetUnpacked(u16);
void Bg_SetControl(s32, BgCnt);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, HH, B4, s32);
void *Bg_GetMapBlockAddress(s32);
void *Mem_Copy(void *, void *, u32);
void Bg_CopyFilePalette(void *, s32, s32, s32);
void Text_SetLayer(BgCnt);
void Bg_FillTile(s32, s32, s32);
void CPopupManager_LoadGraphics(u8 *);
void Oam_LoadPaletteSlot(s32, u16 *);
void Text_LoadInkPalettes(s32, s32, s32, s32, s32);
void Text_SetFont(s32, s32, s32);
void IActorStylus_Ctor(u8 *, u16);
void CActorSprite_SetResource(u8 *, void *);
void CActorSprite_SetFrame(u8 *, u8);
void IActorStylus_SetRegionBox(u8 *, W, W, W, s32);
void Palette_LoadObjFile(u16, s32, s32);
u8 *Mem_NewDefault(s32);
u8 *CActorSprite_CtorAlloc(u8 *, s32);
void Palette_LoadBgData(s32, s32, s32);
void Screen_PushCurrent(s32);
void CFailureControllerParams_Ctor(Blk *);
void Actor_PushController(s32, s32, Blk *, s32);
void Screen_PopCurrent(void);
void ControllerParams_Dtor(Blk *);

/* Creates menu 12: the 5 tabs, their buttons, the cell phone, the Ratarang button and the markers, loads the
 * backgrounds for the language and opens tab 0. */
void GPMenu_CCore_Start(Obj *self) {
    struct {
        BgCnt h18;
        BgCnt h1a;
        BgCnt h1c;
        u16 pad;
        W a1, b1, c1, d1;
        W a2, b2, c2, d2;
        W a3, b3, c3, d3;
        s32 t3[2];
        s32 t1[2];
        s32 y2;
        s32 y3;
        HH hh;
        B4 bb;
        Blk blk;
    } fr;
    u8 *tab;
    u8 *rectBytes;
    u16 *posWords;
    u8 *mapData;
    s32 i;
    void *mapBlock;
    Item *tabItem;
    BgCnt *tabControl;
    s32 m;
    u8 *popup;
    s32 screenBlock;
    s32 x, y;
    s32 j;
    s32 n;
    u16 *palettePtr;
    u8 *sprite;
    s32 k;
    u8 *marker;
    s32 *markerPos;

    Screen_SetVideoModeAndReset(0);
    tab = Mem_New(0x320, 0, 4);
    if (tab != NULL) {
        *(u8 **) tab          = GPMenu_IGPTab_vtable;
        *(s32 *) (tab + 4)    = 1;
        tab[8]                = 0;
        *(Obj **) (tab + 0xc) = self;
        *(u8 **) tab          = GPMenu_CTabInteract_vtable;
        *(s32 *) (tab + 0x3c) = 0;
        *(s32 *) (tab + 0x40) = 0;
        CListManager_CtorStatic(tab + 0x298);
        CListManager_CtorStatic(tab + 0x2cc);
        CListManager_SetBlockSize(tab + 0x298, 10);
        CListManager_SetBlockSize(tab + 0x2cc, 10);
    }
    self->items[0] = (Item *) tab;
    tab            = Mem_New(0xe4, 0, 4);
    if (tab != NULL) {
        *(u8 **) tab          = GPMenu_IGPTab_vtable;
        *(s32 *) (tab + 4)    = 3;
        tab[8]                = 1;
        *(Obj **) (tab + 0xc) = self;
        *(u8 **) tab          = GPMenu_CTabPockets_vtable;
    }
    self->items[1] = (Item *) tab;
    tab            = Mem_New(0x638, 0, 4);
    if (tab != NULL) {
        *(u8 **) tab          = GPMenu_IGPTab_vtable;
        *(s32 *) (tab + 4)    = 3;
        tab[8]                = 1;
        *(Obj **) (tab + 0xc) = self;
        *(u8 **) tab          = GPMenu_CTabGoals_vtable;
    }
    self->items[2] = (Item *) tab;
    tab            = Mem_New(0xb4, 0, 4);
    if (tab != NULL) {
        *(u8 **) tab          = GPMenu_IGPTab_vtable;
        *(s32 *) (tab + 4)    = 3;
        tab[8]                = 1;
        *(Obj **) (tab + 0xc) = self;
        *(u8 **) tab          = GPMenu_CTabRelations_vtable;
    }
    self->items[3] = (Item *) tab;
    tab            = Mem_New(0x2c, 0, 4);
    if (tab != NULL) {
        *(u8 **) tab          = GPMenu_IGPTab_vtable;
        *(s32 *) (tab + 4)    = 3;
        tab[8]                = 1;
        *(Obj **) (tab + 0xc) = self;
        *(u8 **) tab          = GPMenu_CTabOptions_vtable;
    }
    self->items[4] = (Item *) tab;

    mapData   = (u8 *) RomBin_GetUnpacked(data_0211f3b4[Text_GetLanguage()].b);
    self->scr = 0;
    self->chr = 2;
    Bg_SetControl(2, data_0211f35c);
    rectBytes    = (u8 *) &fr.bb;
    rectBytes[0] = 0;
    rectBytes[1] = 0;
    rectBytes[2] = 0;
    rectBytes[3] = 0;
    posWords     = (u16 *) &fr.hh;
    posWords[0]  = 0;
    posWords[1]  = 0;
    Bg_LoadFile(2, data_0211f3b4[Text_GetLanguage()].a, 0, 0, 0, 0x100, fr.hh, fr.bb, 0);
    fr.h1a = data_0211f35c;
    for (i = 0; i < 5; i++) {
        tabItem         = self->items[i];
        mapBlock        = Bg_GetMapBlockAddress(i);
        tabControl      = &self->bg[i];
        *tabControl     = fr.h1a;
        tabControl->scr = i;
        tabControl->pri = *(s32 *) ((u8 *) tabItem + 4);
        Mem_Copy(mapBlock, mapData, 0x600);
        self->scr++;
        mapData += 0x600;
    }
    Bg_CopyFilePalette(self->x80, 0x8a9, 0x40, 0x20);
    self->chr += 2;
    fr.h18     = data_0211f360;
    fr.h18.chr = self->chr++;
    fr.h18.scr = self->scr++;
    Bg_SetControl(1, fr.h18);
    Text_SetLayer(fr.h18);
    Bg_FillTile(1, 0, 0);
    fr.h1c           = data_0211f358;
    self->bg2[0]     = fr.h1c;
    self->bg2[0].chr = self->chr;
    self->bg2[0].scr = self->scr++;
    self->bg2[1]     = fr.h1c;
    self->bg2[1].chr = self->chr++;
    self->bg2[1].scr = self->scr++;
    self->xe4        = 0;
    for (i = 0; i < 5; i++) {
        self->items[i]->f2();
    }
    self->scr++;
    popup                                 = gGame;
    screenBlock                           = self->scr;
    ((CPopupManager *) popup)->unk_D90    = 0;
    ((CPopupManager *) popup)->unk_D94    = 0;
    ((CPopupManager *) popup)->unk_D98    = screenBlock - 1;
    ((CPopupManager *) popup)->unk_DA0    = 0;
    ((CPopupManager *) popup)->unk_D9C    = (screenBlock + 1) * 0x40;
    ((CPopupManager *) popup)->unk_DA4    = 1;
    ((CPopupManager *) popup)->unk_DA5    = 1;
    ((CPopupManager *) popup)->popupState = 0;
    CPopupManager_LoadGraphics(popup);
    palettePtr = data_0211f364;
    for (j = 0; j < 6; j++) {
        Oam_LoadPaletteSlot(j + 1, palettePtr);
        palettePtr++;
    }
    Text_LoadInkPalettes(0x20, 0x21, 6, 5, 0);
    Text_LoadInkPalettes(0x20, 0x21, 6, 5, 1);
    Text_SetFont(3, 0, 0);

    for (m = 0; m < 5; m++) {
        sprite = Mem_New(0x94, 0, 4);
        if (sprite != NULL) {
            IActorStylus_Ctor(sprite, (u16) m);
            *(u8 **) sprite           = GPMenu_CTab_vtable;
            *(Obj **) (sprite + 0x90) = self;
            *(u32 *) (sprite + 0x14)  = (*(u32 *) (sprite + 0x14) & ~0xf000) | 0x1000;
            *(u32 *) (sprite + 0x14)  = (*(u32 *) (sprite + 0x14) & ~0xc00) | 0x400;
            *(u32 *) (sprite + 0x10) &= ~0xc00;
            *(u32 *) (sprite + 0x10) &= ~0x2000;
            CActorSprite_SetResource(sprite, data_0211f384);
            *(u32 *) (sprite + 4) |= 1;
            CActorSprite_SetFrame(sprite, (u16) m);
            fr.d1.v = 0x10000;
            fr.c1.v = 0x10000;
            fr.b1.v = -0x10000;
            fr.a1.v = -0x10000;
            IActorStylus_SetRegionBox(sprite, fr.a1, fr.b1, fr.c1, 0x10000);
            x                        = data_0213df68[(u16) m].x;
            fr.t1[0]                 = x;
            *(s32 *) (sprite + 0x50) = x;
            y                        = data_0213df68[(u16) m].y;
            fr.t1[1]                 = y;
            *(s32 *) (sprite + 0x54) = y;
        }
        self->spr[m] = sprite;
    }

    sprite = Mem_New(0x98, 0, 4);
    if (sprite != NULL) {
        IActorStylus_Ctor(sprite, 0);
        *(u8 **) sprite           = GPMenu_CCellPhoneButton_vtable;
        *(Obj **) (sprite + 0x90) = self;
        *(s32 *) (sprite + 0x94)  = 0;
        *(u32 *) (sprite + 0x14)  = (*(u32 *) (sprite + 0x14) & ~0xf000) | 0x3000;
        *(u32 *) (sprite + 0x14)  = (*(u32 *) (sprite + 0x14) & ~0xc00) | 0x400;
        *(u32 *) (sprite + 0x10) &= ~0xc00;
        *(u32 *) (sprite + 0x10) &= ~0x2000;
        CActorSprite_SetResource(sprite, &data_0211f394);
        if (((GameState *) gState)->unk_303D != 0) {
            *(u32 *) (sprite + 4) |= 1;
        } else {
            *(u32 *) (sprite + 4) &= ~1;
        }
        fr.d2.v = 0x10000;
        fr.c2.v = 0x10000;
        fr.b2.v = -0x10000;
        fr.a2.v = -0x10000;
        IActorStylus_SetRegionBox(sprite, fr.a2, fr.b2, fr.c2, 0x10000);
        x                        = data_0213df60.x;
        *(s32 *) (sprite + 0x50) = x;
        y                        = data_0213df60.y;
        fr.y2                    = y;
        *(s32 *) (sprite + 0x54) = y;
    }
    self->x10c = sprite;
    sprite     = Mem_New(0x98, 0, 4);
    if (sprite != NULL) {
        IActorStylus_Ctor(sprite, 0);
        *(u8 **) sprite           = GPMenu_CRatarangButton_vtable;
        *(Obj **) (sprite + 0x90) = self;
        *(u32 *) (sprite + 0x14)  = (*(u32 *) (sprite + 0x14) & ~0xf000) | 0x3000;
        *(u32 *) (sprite + 0x14)  = (*(u32 *) (sprite + 0x14) & ~0xc00) | 0x400;
        *(u32 *) (sprite + 0x10) &= ~0xc00;
        *(u32 *) (sprite + 0x10) &= ~0x2000;
        CActorSprite_SetResource(sprite, &data_0211f39c);
        if (*(u32 *) gState & 0x20) {
            *(u32 *) (sprite + 4) |= 1;
        } else {
            *(u32 *) (sprite + 4) &= ~1;
        }
        fr.d3.v = 0x10000;
        fr.c3.v = 0x10000;
        fr.b3.v = -0x10000;
        fr.a3.v = -0x10000;
        IActorStylus_SetRegionBox(sprite, fr.a3, fr.b3, fr.c3, 0x10000);
        x                        = data_0213df60.x;
        *(s32 *) (sprite + 0x50) = x;
        y                        = data_0213df60.y;
        fr.y3                    = y;
        *(s32 *) (sprite + 0x54) = y;
        sprite[0x94]             = 0;
    }
    self->x110 = sprite;
    *(u32 *) (self->x10c + 4) &= ~1;
    *(u32 *) (self->x110 + 4) &= ~1;
    self->x74 = (*(u32 *) gState & 0x20) == 0;
    Palette_LoadObjFile(data_0211f364[4], 0x40, 0x10);
    for (n = 0, k = 0; n < 2; n++, k += 2) {
        sprite = Mem_NewDefault(0x74);
        if (sprite != NULL) {
            sprite = CActorSprite_CtorAlloc(sprite, (u16) n);
        }
        self->spr2[n]            = sprite;
        marker                   = self->spr2[n];
        *(u32 *) (marker + 0x14) = (*(u32 *) (marker + 0x14) & ~0xf000) | 0x4000;
        marker                   = self->spr2[n];
        *(u32 *) (marker + 0x14) = *(u32 *) (marker + 0x14) & ~0xc00;
        CActorSprite_SetResource(self->spr2[n], &data_0211f384[n + 4]);
        marker                = self->spr2[n];
        *(u32 *) (marker + 4) = *(u32 *) (marker + 4) | 0x10;
        marker                = self->spr2[n];
        markerPos             = (s32 *) (marker + 0x50);
        x                     = data_0213df68[k].x;
        fr.t3[0]              = x;
        markerPos[0]          = x;
        y                     = data_0213df68[k].y;
        fr.t3[1]              = y;
        markerPos[1]          = y;
        marker                = self->spr2[n];
        *(u32 *) (marker + 4) = *(u32 *) (marker + 4) & ~1;
    }
    self->x70 = -1;
    if (*(u32 *) gState & 0x80) {
        self->x6c = 2;
    } else {
        self->x6c = 0;
    }
    self->xc4  = 0;
    self->x108 = 0;
    self->x109 = 0;
    Palette_LoadBgData((gScreen << 10) + 0x5000038, 0, 1);
    self->x68 = 1;
    self->cur = 0;
    Bg_SetControl(2, self->bg[self->cur]);
    sprite                   = self->spr[self->cur];
    *(u32 *) (sprite + 0x14) = (*(u32 *) (sprite + 0x14) & ~0xf000) | 0x2000;
    CActorSprite_SetResource(sprite, &data_0211f38c);
    CActorSprite_SetFrame(sprite, *(u16 *) (sprite + 0xa));
    self->items[self->cur]->f4();
    if (self->x8 == 1) {
        Screen_PushCurrent(0);
        CFailureControllerParams_Ctor(&fr.blk);
        fr.blk.f10 = self->xc;
        fr.blk.f14 = self->x10;
        fr.blk.f18 = 0;
        Actor_PushController((s32) gWorld->player, 0x33, &fr.blk, 0);
        Screen_PopCurrent();
        ControllerParams_Dtor(&fr.blk);
    }
}
}
