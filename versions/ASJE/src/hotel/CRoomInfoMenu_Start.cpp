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

extern "C" {
extern H data_ov012_0214a840;
extern H data_ov012_0214a844;
extern H data_ov012_0214a828;
extern GameState *gState;
extern u8 data_ov012_0214a850[];
extern u8 data_ov012_0214a848[];

void Screen_SetVideoModeAndReset(s32);
void Screen_SetDisplayBits(s32);
u16 Npc_GetRoomOccupant(u8 *, u32);
u8 *ObjectDef_GetNpc(u32);
void Bg_SetControl(s32, H);
void Bg_ClearLayerWithTile(s32, s32);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, HH, B4, s32);
void Text_SetLayer(H);
void Text_LoadInkPalettes(s32, s32, s32, s32, s32);
void CRoomInfoMenu_DrawInfo(u8 *);
void CActorSprite_Create(u8 *, s32, void *, W, s32, s32);

/* Opens the sheet of room +0x30: looks up the lodged guest (0x2D if none), shows their portrait and background
 * 0x142B, then writes the information. */
void CRoomInfoMenu_Start(u8 *self) {
    u8 *npcDef;
    u8 *pp;
    s32 x, y;
    struct {
        H h14, h16, h18;
        W p1c;
        volatile s32 p20;
        W p24;
        volatile s32 p28;
        HH hh1;
        B4 bb1;
        HH hh2;
        B4 bb2;
    } fr;

    fr.h14 = data_ov012_0214a840;
    fr.h16 = data_ov012_0214a844;
    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    ((CRoomInfoMenu *) self)->guestNpcId = Npc_GetRoomOccupant(gState->npcs, ((CRoomInfoMenu *) self)->roomId);
    if (((CRoomInfoMenu *) self)->guestNpcId == 0x3f) {
        ((CRoomInfoMenu *) self)->guestNpcId = 0x2d;
    } else {
        ((CRoomInfoMenu *) self)->occupied = 1;
    }
    npcDef = ObjectDef_GetNpc(((CRoomInfoMenu *) self)->guestNpcId);
    Bg_SetControl(1, fr.h16);
    Bg_ClearLayerWithTile(1, 0);
    pp       = (u8 *) &fr.bb1;
    pp[0]    = 0;
    pp[1]    = 0;
    pp[2]    = 0;
    pp[3]    = 0;
    fr.hh1.a = 0x15;
    fr.hh1.b = 4;
    Bg_LoadFile(1, *(u16 *) (npcDef + 0xa), 1, 0, 0, 0x100, fr.hh1, fr.bb1, 0);
    Bg_SetControl(3, fr.h14);
    pp                = (u8 *) &fr.bb2;
    pp[0]             = 0;
    pp[1]             = 0;
    pp[2]             = 0;
    pp[3]             = 0;
    pp                = (u8 *) &fr.hh2;
    *(u16 *) pp       = 0;
    *(u16 *) (pp + 2) = 0;
    Bg_LoadFile(3, 0x142b, 1, 0x10, 0, 0x10, fr.hh2, fr.bb2, 0x100);
    fr.h18 = data_ov012_0214a828;
    Bg_SetControl(0, fr.h18);
    Text_SetLayer(fr.h18);
    Text_LoadInkPalettes(0x20, 0x21, 0x2e, 0x2e, 0);
    ((CRoomInfoMenu *) self)->needsRedraw = 1;
    CRoomInfoMenu_DrawInfo(self);
    y        = 0xaa000;
    x        = 0xea000;
    fr.p20   = y;
    fr.p1c.v = x;
    CActorSprite_Create((u8 *) &((CRoomInfoMenu *) self)->closePressedSprite, 1, data_ov012_0214a850, fr.p1c, y, 0);
    fr.p28   = y;
    fr.p24.v = x;
    CActorSprite_Create((u8 *) &((CRoomInfoMenu *) self)->closeSprite, 2, data_ov012_0214a848, fr.p24, y, 0);
    *(u32 *) (((CRoomInfoMenu *) self)->closePressedSprite + 4) &= ~1;
    ((CRoomInfoMenu *) self)->helpDismissable = 0;
    ((CRoomInfoMenu *) self)->helpShown       = 0;
    ((CRoomInfoMenu *) self)->helpJustOpened  = 0;
    ((CRoomInfoMenu *) self)->helpBlocksInput = 0;
}
}
