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
extern H data_ov011_02149b18;
extern H data_ov011_02149b1c;
extern H data_ov011_02149b20;
extern GameState *gState;
extern u8 CActorStylusPushbutton_vtable[];
extern u8 data_ov011_02149b24[];

void Screen_SetVideoModeAndReset(s32);
void Screen_SetDisplayBits(s32);
void Bg_SetControl(s32, H);
void Bg_ClearLayerWithTile(s32, s32);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, HH, B4, s32);
void Text_SetLayer(H);
void Text_SetFont(s32, s32, s32);
void Text_SetStringParam(u8 *, s32);
s32 Text_GetString(u32);
void Text_DrawWrapped(s32, s32, s32, s32, s32, s32);
u8 *Mem_New(s32, s32, s32);
void IActorStylus_Ctor(u8 *, s32);
void IActorStylus_SetRegionCircle(u8 *, W);

/* Shows the note: backgrounds 0x1042 and 0x1041, then the text whose number is at +0x2C; texts 0x4A8, 0x509 and
 * 0x657 receive the player name. */
void CNoteMenu_Start(CNoteMenu *self) {
    u8 *button;
    u8 *pp;
    u16 textId;
    s32 x, y;
    struct {
        H h14;
        volatile s32 v18;
        volatile s32 v1c;
        W w20;
        volatile s32 v24;
        volatile s32 v28;
        HH hh1;
        B4 bb1;
        HH hh2;
        B4 bb2;
    } fr;

    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(3, data_ov011_02149b18);
    pp                = (u8 *) &fr.bb1;
    pp[0]             = 0;
    pp[1]             = 0;
    pp[2]             = 0;
    pp[3]             = 0;
    pp                = (u8 *) &fr.hh1;
    *(u16 *) pp       = 0;
    *(u16 *) (pp + 2) = 0;
    Bg_LoadFile(3, 0x1042, 1, 0, 0, 0, fr.hh1, fr.bb1, 0);
    Bg_SetControl(2, data_ov011_02149b1c);
    pp                = (u8 *) &fr.bb2;
    pp[0]             = 0;
    pp[1]             = 0;
    pp[2]             = 0;
    pp[3]             = 0;
    pp                = (u8 *) &fr.hh2;
    *(u16 *) pp       = 0;
    *(u16 *) (pp + 2) = 0;
    Bg_LoadFile(2, 0x1041, 1, 0, 0, 0, fr.hh2, fr.bb2, 0);
    fr.h14 = data_ov011_02149b20;
    Bg_SetControl(0, fr.h14);
    Bg_ClearLayerWithTile(0, 0);
    Text_SetLayer(fr.h14);
    Text_SetFont(7, 0, -1);
    textId = self->textId;
    if (textId == 0x4a8 || textId == 0x509 || textId == 0x657) {
        Text_SetStringParam(gState->playerName, 0);
    }
    Text_DrawWrapped(0x80, 0x80, 0xa, 0xe3, Text_GetString(self->textId), 1);
    button = Mem_New(0xa0, 0, 4);
    if (button != NULL) {
        IActorStylus_Ctor(button, 0);
        *(u8 **) button          = CActorStylusPushbutton_vtable;
        *(u8 **) (button + 0x90) = data_ov011_02149b24;
        *(s32 *) (button + 0x94) = 1;
        *(s32 *) (button + 0x98) = 0;
        button[0x9c]             = 1;
        button[0x9d]             = 0;
        ((VA *) button)->f9(button[0x9d]);
    }
    self->button                   = button;
    x                              = 0xea000;
    fr.v18                         = x;
    fr.v24                         = x;
    *(s32 *) (self->button + 0x50) = x;
    y                              = 0xab000;
    fr.v1c                         = y;
    fr.v28                         = y;
    *(s32 *) (self->button + 0x54) = y;
    fr.w20.v                       = 0x1c000;
    IActorStylus_SetRegionCircle(self->button, fr.w20);
}
}
