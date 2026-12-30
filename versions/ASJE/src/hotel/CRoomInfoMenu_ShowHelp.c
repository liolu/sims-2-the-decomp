/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 v;
} S16;
typedef struct {
    u16 a;
    u16 b;
} A16;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} B8;

M2C_UNK Bg_SetScrollY(s32, s32);
M2C_UNK Bg_SetScrollX(s32, s32);
M2C_UNK Bg_DrawTileFrame(s32, s32, s32, s32, s32, s32, s32);
M2C_UNK Bg_ClearLayerWithTile(s32, s32);
M2C_UNK Bg_SetControl(s32, S16);
M2C_UNK Bg_LoadFileWithControl(S16, s32, s32, s32, s32, s32, s32, A16, B8, s32);
M2C_UNK Text_DrawWrapped(s32, s32, s32, s32, s32, s32);
M2C_UNK Text_SetLineHeight(s32);
M2C_UNK Text_SetFont(s32, s32, s32);
M2C_UNK Text_SetLayer(S16);
s32 Text_GetString(s32);
extern S16 data_ov012_0214a824;

/* Shows over the sheet a help bubble with text textId; redraws nothing if a bubble is already open (+0x35). */
void CRoomInfoMenu_ShowHelp(CRoomInfoMenu *self, s32 textId) {
    S16 bgControl;
    A16 origin;
    B8 rect;
    u8 *pb;
    u16 *pa;

    if ((s8) self->helpShown == 0) {
        bgControl = data_ov012_0214a824;
        Bg_SetControl(2, bgControl);
        Bg_ClearLayerWithTile(2, 0);
        pb    = (u8 *) &rect;
        pb[0] = 0;
        pb[1] = 0;
        pb[2] = 0;
        pb[3] = 0;
        pa    = (u16 *) &origin;
        pa[0] = 0;
        pa[1] = 0;
        Bg_LoadFileWithControl(bgControl, 0x1A70, 1, 0, 0x20, 0, 0x10, origin, rect, 0);
        Bg_DrawTileFrame(2, 1, 2, 0, 0, 0x12, 0x12);
        Text_SetFont(3, 0, -1);
        Text_SetLayer(bgControl);
        Text_SetLineHeight(0xC);
        Text_DrawWrapped(0xA, 8, 8, 0x80, Text_GetString(textId), 0);
        Bg_SetScrollX(2, -0x380000);
        Bg_SetScrollY(2, -0x200000);
    }
    self->helpDismissable = 1;
    self->helpShown       = 1;
    self->helpJustOpened  = 1;
    self->helpBlocksInput = 1;
}
