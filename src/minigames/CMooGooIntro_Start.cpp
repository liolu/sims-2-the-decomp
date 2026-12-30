/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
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
    virtual void f9(s32);
};
extern "C" {

typedef struct {
    u16 v;
} Fh;
typedef struct {
    s32 v;
} F32;
typedef struct {
    s32 x;
    s32 y;
} Vec;
typedef struct {
    u16 a;
    u16 b;
} S16;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} S8;

extern u8 data_ov010_02152d94;
extern u8 data_ov010_02152d90;
extern u8 data_ov010_02152d98;
extern u8 CActorStylusPushbutton_vtable;
extern CPopupManager *gGame;

void Bg_SetControl(s32, Fh);
void Bg_ClearLayerWithTile(s32, s32);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, S16, S8, s32);
void Text_SetLayer(Fh);
void Text_SetFont(s32, s32, s32);
u8 *Text_GetString(s32);
void Text_DrawWrapped(s32, s32, s32, s32, s32, s32);
void Palette_LoadObjFile(s32, s32, s32);
u8 *Mem_New(s32, s32, s32);
void IActorStylus_Ctor(u8 *, s32);
void IActorStylus_SetRegionCircle(u8 *, F32);

/* Shows the Moogoo Monkey rules (background 0x1040, text 0x6B3) and creates the start button only if the main
 * screen is menu 2. */
void CMooGooIntro_Start(CMooGooIntro *self) {
    Fh textControl;
    s32 scratch[8];
    S8 *quadPtr;
    S16 *pairPtr;
    u8 *topMenu;
    u8 *button;
    s32 menuId;

    Bg_SetControl(3, *(Fh *) &data_ov010_02152d94);
    textControl = *(Fh *) &data_ov010_02152d90;
    Bg_SetControl(0, textControl);
    Bg_ClearLayerWithTile(0, 0);
    quadPtr    = (S8 *) &scratch[6];
    quadPtr->a = 0;
    quadPtr->b = 0;
    quadPtr->c = 0;
    quadPtr->d = 0;
    pairPtr    = (S16 *) &scratch[5];
    pairPtr->a = 0;
    pairPtr->b = 0;
    Bg_LoadFile(3, 0x1040, 1, 0, 0, 0, *(S16 *) &scratch[5], *(S8 *) &scratch[6], 0);
    Text_SetLayer(textControl);
    Text_SetFont(3, 0, 0);
    Text_DrawWrapped(1, 0x80, 0x20, 0xf0, (s32) Text_GetString(0x6b3), 1);
    topMenu = (u8 *) gGame->menuTop;
    menuId  = topMenu ? *(s32 *) (topMenu + 4) : 0x32;
    if (menuId != 2) {
        return;
    }
    Palette_LoadObjFile(0x1a39, 0x10, 0x10);
    Palette_LoadObjFile(0x1a36, 0x20, 0x10);
    button = Mem_New(0xa0, 3, 4);
    if (button != 0) {
        IActorStylus_Ctor(button, 0);
        *(u8 **) button          = &CActorStylusPushbutton_vtable;
        *(u8 **) (button + 0x90) = &data_ov010_02152d98;
        *(s32 *) (button + 0x94) = 1;
        *(s32 *) (button + 0x98) = 0;
        button[0x9c]             = 1;
        button[0x9d]             = 0;
        ((VA *) button)->f9(button[0x9d]);
    }
    self->startButton          = button;
    ((F32 *) (&scratch[0]))->v = 0x20000;
    IActorStylus_SetRegionCircle(self->startButton, *(F32 *) (&scratch[0]));
    ((Vec *) (&scratch[1]))->x          = 0xee000;
    ((Vec *) (&scratch[3]))->x          = 0xee000;
    *(s32 *) (self->startButton + 0x50) = 0xee000;
    ((Vec *) (&scratch[1]))->y          = 0xae000;
    ((Vec *) (&scratch[3]))->y          = 0xae000;
    *(s32 *) (self->startButton + 0x54) = 0xae000;
}
}
