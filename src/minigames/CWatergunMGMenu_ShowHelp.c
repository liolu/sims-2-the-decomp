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
extern S16 data_ov018_0214b828;

/* Shows a help bubble with text text (0x67D to 0x682); redraws nothing if a bubble is already open (+0x79). */
void CWatergunMGMenu_ShowHelp(CWatergunMGMenu *self, s32 text) {
    S16 bgControl;
    A16 offset;
    B8 flags;
    u8 *bytePtr;
    u16 *halfPtr;

    if (self->bubbleOpen == 0) {
        bgControl = data_ov018_0214b828;
        Bg_SetControl(0, bgControl);
        Bg_ClearLayerWithTile(0, 0);
        bytePtr    = (u8 *) &flags;
        bytePtr[0] = 0;
        bytePtr[1] = 0;
        bytePtr[2] = 0;
        bytePtr[3] = 0;
        halfPtr    = (u16 *) &offset;
        halfPtr[0] = 0;
        halfPtr[1] = 0;
        Bg_LoadFileWithControl(bgControl, 0x1A70, 1, 0, 0x10, 0, 0x10, offset, flags, 3);
        Bg_DrawTileFrame(0, 1, 1, 0, 0, 0x12, 0x12);
        Text_SetFont(3, 0, -1);
        Text_SetLayer(bgControl);
        Text_SetLineHeight(0xC);
        Text_DrawWrapped(0xA, 8, 8, 0x80, Text_GetString(text), 0);
        Bg_SetScrollX(0, -0x380000);
        Bg_SetScrollY(0, -0x200000);
    }
    self->helpMode        = 1;
    self->bubbleOpen      = 1;
    self->openedThisFrame = 1;
    self->unk_7A          = 1;
}
