/* compiler: 1.2/sp2p3 */
#include "classes.h"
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
extern H data_ov015_0214a87c;
extern u16 data_ov015_0214a880[];
extern u8 data_ov015_0214a878[];
extern H data_ov015_0214a870;
extern H data_ov015_0214a874;
extern u8 CActorStylusPushbutton_vtable[];
extern u8 data_ov015_0214a884[];

void Screen_SetVideoModeAndReset(s32);
void Screen_SetDisplayBits(s32);
void Bg_SetControl(s32, H);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, HH, B4, s32);
void Bg_ClearLayerWithTile(s32, s32);
void Bg_SetScrollPixels(s32, s32, s32);
u8 *Mem_New(s32, s32, s32);
u8 *CActorSprite_CtorAlloc(u8 *, s32);
void CActorSprite_SetPaletteSlot(u8 *, s32);
void Text_LoadInkPalettes(s32, s32, s32, s32, s32);
void IActorStylus_Ctor(u8 *, s32);
void IActorStylus_SetRegionBox(u8 *, W, W, W, W);
void CTextConversationMenu_TakeMetalBars(u8 *);
void CTextConversationMenu_ShowNextLine(u8 *);

/* Opens the conversation, face to face or on the phone (+0x3F): background, portrait, next button, then the first
 * line. */
void CTextConversationMenu_Start(u8 *self) {
    u8 *widget;
    u8 *portraitSprite;
    s32 onPhone;
    struct {
        s32 v1[4];
        W a, b, c, d;
        s32 v2[4];
        HH hh;
        B4 bb;
    } fr;
    s32 posX, posY;
    u8 *bytes;

    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(3, data_ov015_0214a87c);

    bytes                = (u8 *) &fr.bb;
    bytes[0]             = 0;
    bytes[1]             = 0;
    bytes[2]             = 0;
    bytes[3]             = 0;
    bytes                = (u8 *) &fr.hh;
    *(u16 *) bytes       = 0;
    *(u16 *) (bytes + 2) = 0;
    onPhone              = ((CTextConversationMenu *) self)->onPhone;
    Bg_LoadFile(3, data_ov015_0214a880[onPhone], 1, data_ov015_0214a878[onPhone], 0, 0, fr.hh, fr.bb, 0x100);

    if (((CTextConversationMenu *) self)->onPhone == 0) {
        Bg_SetControl(2, data_ov015_0214a870);
        Bg_ClearLayerWithTile(2, 0);
        Bg_SetScrollPixels(2, -168, -32);
    } else {
        widget = Mem_New(0x74, 0, 4);
        if (widget != NULL) {
            widget = CActorSprite_CtorAlloc(widget, 0);
        }
        ((CTextConversationMenu *) self)->portrait = widget;
        CActorSprite_SetPaletteSlot(((CTextConversationMenu *) self)->portrait, 3);
        portraitSprite = ((CTextConversationMenu *) self)->portrait;
        *(s32 *) (portraitSprite + 4) &= ~1;
        posX                                                         = 0xcf000;
        fr.v1[0]                                                     = posX;
        fr.v2[0]                                                     = posX;
        *(s32 *) (((CTextConversationMenu *) self)->portrait + 0x50) = posX;
        posY                                                         = 0x29000;
        fr.v1[1]                                                     = posY;
        fr.v2[1]                                                     = posY;
        *(s32 *) (((CTextConversationMenu *) self)->portrait + 0x54) = posY;
    }

    Bg_SetControl(0, data_ov015_0214a874);
    Bg_ClearLayerWithTile(0, 0);
    Text_LoadInkPalettes(0x20, 4, 6, 0x2e, 0);

    widget = Mem_New(0xa0, 0, 4);
    if (widget != NULL) {
        IActorStylus_Ctor(widget, 0);
        *(u8 **) widget          = CActorStylusPushbutton_vtable;
        *(u8 **) (widget + 0x90) = data_ov015_0214a884;
        *(s32 *) (widget + 0x94) = 1;
        *(s32 *) (widget + 0x98) = 0;
        widget[0x9c]             = 1;
        widget[0x9d]             = 0;
        ((VA *) widget)->f9(widget[0x9d]);
    }
    ((CTextConversationMenu *) self)->nextButton                   = widget;
    posX                                                           = 0xea000;
    fr.v1[2]                                                       = posX;
    fr.v2[2]                                                       = posX;
    *(s32 *) (((CTextConversationMenu *) self)->nextButton + 0x50) = posX;
    posY                                                           = 0xaa000;
    fr.v1[3]                                                       = posY;
    fr.v2[3]                                                       = posY;
    *(s32 *) (((CTextConversationMenu *) self)->nextButton + 0x54) = posY;
    fr.d.v                                                         = 0x30000;
    fr.c.v                                                         = 0x30000;
    fr.b.v                                                         = -0x1a000;
    fr.a.v                                                         = -0x1a000;
    IActorStylus_SetRegionBox(((CTextConversationMenu *) self)->nextButton, fr.a, fr.b, fr.c, fr.d);
    CTextConversationMenu_TakeMetalBars(self);
    CTextConversationMenu_ShowNextLine(self);
}
}
