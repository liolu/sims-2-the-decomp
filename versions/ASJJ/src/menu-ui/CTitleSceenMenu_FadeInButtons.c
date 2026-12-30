/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 v;
} U16One;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;

extern s32 gScreen;
extern s32 data_027e0004;
extern u16 data_ov016_0214a570;

extern void Text_SetFont(s32, s32, s32);
extern s32 Text_GetString(s32);
extern s32 Text_DrawLine(s32, s32, s32, s32, s32);
extern void Bg_SetControl(s32, U16One);
extern void Bg_LoadFile(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
extern void Bg_ShowLayer(s32);
extern void Screen_SetBlendAlpha(u16, u8);
extern void Bg_HideLayer(s32);
extern void Bg_SetPriority(s32, s32);

/* State 2 of the title screen: writes the names of the 4 buttons (texts 6, 7, 0x27 and 9), loads background 0x1EC0
 * and fades everything in over 16 frames. */
void CTitleSceenMenu_FadeInButtons(CTitleSceenMenu *self) {
    U16Pair p;
    U8Quad q;
    u8 *pp;
    u16 *ph;
    s32 textTile;

    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    if (data_027e0004 & 0x400000) {
        data_027e0004 &= ~0x400000;
        Text_SetFont(3, 0, 0);
        textTile = Text_DrawLine(1, 0x76, 0x27, Text_GetString(6), 1);
        textTile = Text_DrawLine(textTile, 0x76, 0x4e, Text_GetString(7), 1);
        textTile = Text_DrawLine(textTile, 0x76, 0x76, Text_GetString(0x27), 1);
        Text_DrawLine(textTile, 0x76, 0x9f, Text_GetString(9), 1);
        Bg_SetControl(2, *(U16One *) &data_ov016_0214a570);
        pp    = (u8 *) &q;
        pp[0] = 0;
        pp[1] = 0;
        pp[2] = 0;
        pp[3] = 0;
        ph    = (u16 *) &p;
        ph[0] = 0;
        ph[1] = 0;
        Bg_LoadFile(2, 0x1ec0, 1, 0, 0, 0x100, p, q, 0);
        Bg_ShowLayer(2);
    }
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    if (self->timer < 0x10) {
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
        Screen_SetBlendAlpha(0x10 - self->timer, self->timer);
        if (gScreen == 0) {
            gScreen = 1;
        } else {
            gScreen = 0;
        }
        self->timer++;
        return;
    }
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    Bg_HideLayer(1);
    Bg_SetPriority(0, 0);
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    self->state++;
}
