/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 v;
} H;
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

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9(u8 v);
};

extern "C" {
typedef struct {
    u8 b[0x30];
} Entry;
typedef struct {
    Entry *cur;
    s32 x4;
    Entry e[3];
    u8 used[4];
    s32 curIdx;
    s32 xa0;
    s32 sel;
} Save;
extern Save gLoadSave;
extern H data_ov008_0214afbc;
extern H data_ov008_0214afb8;
extern u8 CActorStylusPushbutton_vtable[];
extern u8 data_ov008_0214afc0[];
extern u8 data_ov008_0214afd0[];
extern Pos data_ov008_0214b228[];
extern u8 *gGame;
extern u8 data_ov008_0214b208;

void Screen_SetVideoModeAndReset(s32);
void Screen_SetDisplayBits(s32);
void Bg_SetControl(s32, H);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, HH, B4, s32);
void Bg_ClearLayerWithTile(s32, s32);
void Text_SetLayer(H);
void Text_SetFont(s32, s32, s32);
void Text_LoadInkPalettes(s32, s32, s32, s32, s32);
u8 *Text_GetString(s32);
s32 Text_DrawLine(s32, s32, s32, u8 *, s32);
u8 *Mem_New(s32, s32, s32);
void IActorStylus_Ctor(u8 *, u16);
void IActorStylus_SetRegionBox(u8 *, W, W, W, W);
void ILoadSaveMenu_DrawSlot(u8 *, s32);
void CPopupManager_LoadGraphics(u8 *);

/* Opens the load or save menu: background 0x11E4, title (0xA or 0xC), three slot buttons with their line, and an
 * exit button. */
void ILoadSaveMenu_Start(u8 *self) {
    struct {
        H h;
        u16 pad;
        W a, b, c, d;
        s32 v2[2];
        W a2, b2, c2, d2;
        s32 t[2];
        s32 t2y;
        HH hh;
        B4 bb;
    } fr;
    s32 i;
    u8 *bytePtr;
    u8 *button;
    u8 *sprite;
    s32 *positionPtr;
    s32 x, y;
    u8 *game;

    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(3, data_ov008_0214afbc);
    bytePtr                = (u8 *) &fr.bb;
    bytePtr[0]             = 0;
    bytePtr[1]             = 0;
    bytePtr[2]             = 0;
    bytePtr[3]             = 0;
    bytePtr                = (u8 *) &fr.hh;
    *(u16 *) bytePtr       = 0;
    *(u16 *) (bytePtr + 2) = 0;
    Bg_LoadFile(3, 0x11E4, 0, 1, 1, 0x100, fr.hh, fr.bb, 0);
    fr.h = data_ov008_0214afb8;
    Bg_SetControl(1, fr.h);
    Text_SetLayer(fr.h);
    Bg_ClearLayerWithTile(1, 0);
    Text_LoadInkPalettes(0x20, 0x21, 6, 0x2E, 0);
    Text_SetFont(3, 0, -1);
    if (((ILoadSaveMenu *) self)->menuId == 0x1A) {
        ((ILoadSaveMenu *) self)->textCursor = Text_DrawLine(1, 0x80, 0x12, Text_GetString(0xC), 1);
    } else {
        ((ILoadSaveMenu *) self)->textCursor = Text_DrawLine(1, 0x80, 0x12, Text_GetString(0xA), 1);
    }
    fr.d.v = 0x10000;
    fr.c.v = 0x10000;
    fr.b.v = -0x10000;
    fr.a.v = -0x10000;
    for (i = 0; i < 3; i++) {
        button = Mem_New(0xA0, 0, 4);
        if (button != NULL) {
            IActorStylus_Ctor(button, i);
            *(u8 **) button          = CActorStylusPushbutton_vtable;
            *(u8 **) (button + 0x90) = data_ov008_0214afc0;
            *(s32 *) (button + 0x94) = 1;
            *(s32 *) (button + 0x98) = 0;
            button[0x9C]             = 1;
            button[0x9D]             = 0;
            ((VA *) button)->f9(button[0x9D]);
        }
        ((u8 **) (self + 0x28))[i] = button;
        sprite                     = ((u8 **) (self + 0x28))[i];
        *(s32 *) (sprite + 0x14)   = (*(s32 *) (sprite + 0x14) & ~0xC00) | 0x400;
        button                     = ((u8 **) (self + 0x28))[i];
        positionPtr                = (s32 *) (button + 0x50);
        x                          = data_ov008_0214b228[i].x;
        fr.t[0]                    = x;
        positionPtr[0]             = x;
        y                          = data_ov008_0214b228[i].y;
        fr.t[1]                    = y;
        positionPtr[1]             = y;
        IActorStylus_SetRegionBox(((u8 **) (self + 0x28))[i], fr.a, fr.b, fr.c, fr.d);
        sprite = ((u8 **) (self + 0x28))[i];
        if (gLoadSave.used[i] != 0) {
            *(s32 *) (sprite + 4) |= 1;
        } else {
            *(s32 *) (sprite + 4) &= ~1;
        }
        ILoadSaveMenu_DrawSlot(self, i);
    }
    button = Mem_New(0xA0, 0, 4);
    if (button != NULL) {
        IActorStylus_Ctor(button, 0);
        *(u8 **) button          = CActorStylusPushbutton_vtable;
        *(u8 **) (button + 0x90) = data_ov008_0214afd0;
        *(s32 *) (button + 0x94) = 1;
        *(s32 *) (button + 0x98) = 0;
        button[0x9C]             = 1;
        button[0x9D]             = 0;
        ((VA *) button)->f9(button[0x9D]);
    }
    ((ILoadSaveMenu *) self)->exitButton = button;
    sprite                               = ((ILoadSaveMenu *) self)->exitButton;
    *(s32 *) (sprite + 0x14)             = (*(s32 *) (sprite + 0x14) & ~0xC00) | 0x400;
    fr.v2[0]                             = 0xE7000;
    fr.v2[1]                             = 0x16000;
    button                               = ((ILoadSaveMenu *) self)->exitButton;
    positionPtr                          = (s32 *) (button + 0x50);
    x                                    = fr.v2[0];
    positionPtr[0]                       = x;
    y                                    = fr.v2[1];
    fr.t2y                               = y;
    positionPtr[1]                       = y;
    fr.d2.v                              = 0x10000;
    fr.c2.v                              = 0x10000;
    fr.b2.v                              = -0x10000;
    fr.a2.v                              = -0x10000;
    IActorStylus_SetRegionBox(((ILoadSaveMenu *) self)->exitButton, fr.a2, fr.b2, fr.c2, fr.d2);
    game                                 = gGame;
    ((CPopupManager *) game)->unk_D90    = 0;
    ((CPopupManager *) game)->unk_D94    = 2;
    ((CPopupManager *) game)->unk_D98    = 0x1D;
    ((CPopupManager *) game)->unk_DA0    = 0xF;
    ((CPopupManager *) game)->unk_D9C    = 0;
    ((CPopupManager *) game)->unk_DA4    = 1;
    ((CPopupManager *) game)->unk_DA5    = 0;
    ((CPopupManager *) game)->popupState = 0;
    CPopupManager_LoadGraphics(game);
    data_ov008_0214b208 = 0;
}
}
