/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 v;
} S16;
typedef struct {
    u16 a, b;
} A16;
typedef struct {
    u8 a, b, c, d;
} B8;

extern u16 data_0211f9c4[];
void Bg_SetControl(s32, S16);
void Bg_ClearLayerWithTile(s32, s32);
void Bg_LoadFileWithControl(S16, u16, u16, s32, s32, s32, s32, A16, B8, s32);
void Bg_DrawTileFrame(s32, s32, s32, s32, s32, s32, s32);
void Text_SetFont(s32, s32, s32);
void Text_SetLayer(S16);
void Text_SetLineHeight(s32);
s32 Text_GetString(s32);
void Text_SetStringParam(s32, s32);
void Text_DrawWrapped(s32, s32, s32, s32, s32, s32);
void Bg_SetScrollX(s32, s32);
void Bg_SetScrollY(s32, s32);
void Bg_ScrollTo(s32, s32, s32, s32);

/* Slides down destPos banner with textId textId, where @1 is replaced by textId paramTextId, for 120 frames.
 * Ignored if destPos banner is already visible. */
void CHudDisplay_ShowNotification(CHudDisplay *self, s32 textId, s32 paramTextId) {
    S16 layerControl;
    A16 destPos;
    B8 srcRect;
    u8 *rectBytes;
    u16 *posWords;

    if (self->notificationVisible != 0) {
        return;
    }
    layerControl.v = data_0211f9c4[0];
    Bg_SetControl(1, layerControl);
    Bg_ClearLayerWithTile(1, 0x30);
    rectBytes    = (u8 *) &srcRect;
    rectBytes[0] = 0;
    rectBytes[1] = 0;
    rectBytes[2] = 0;
    rectBytes[3] = 0;
    posWords     = (u16 *) &destPos;
    posWords[0]  = 0;
    posWords[1]  = 0;
    Bg_LoadFileWithControl(layerControl, 0x1A70, 0xF3, 0, 0xE0, 0, 0x10, destPos, srcRect, 0x102);
    Bg_DrawTileFrame(1, 0xF3, 0xE, 0, 0, 0x12, 8);
    Text_SetFont(3, 0, -1);
    Text_SetLayer(layerControl);
    Text_SetLineHeight(0xC);
    Text_SetStringParam(Text_GetString(paramTextId), 0);
    Text_DrawWrapped(0xFC, 8, 8, 0x80, Text_GetString(textId), 0);
    Bg_SetScrollX(1, -0x380000);
    Bg_SetScrollY(1, 0x400000);
    Bg_ScrollTo(1, -0x380000, 0, 0x3C);
    self->notificationTimer   = 0x78;
    self->notificationVisible = 1;
}
