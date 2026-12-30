/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 a;
} U16One;

void Text_SetLayer(U16One);
void Text_SetFont(s32, s32, s32);
void Text_SetLineHeight(s32);
void Menu_DrawWindowFrame(s32, s32, s32, s32);
u8 *Text_GetString(s32);
void Text_DrawLine(s32, s32, s32, u8 *, s32);
u8 *Text_FormatNumber(s32, s32 *);
extern u8 data_ov010_021529d4[];

/* Shows the window to choose the number of players (text 0x6DD) with 1, 2 and 3; the current choice (+0x1E7) is
 * drawn in another color. */
void CMooGooMonkey_DrawPlayerCountMenu(CMooGooMonkey *self) {
    s32 b1[4];
    s32 b2[4];
    s32 b3[4];

    Text_SetLayer(*(U16One *) &data_ov010_021529d4);
    Text_SetFont(3, 0, -1);
    Text_SetLineHeight(0xC);
    self->windowX      = 3;
    self->windowY      = 6;
    self->windowWidth  = 0x1A;
    self->windowHeight = 8;
    Menu_DrawWindowFrame(self->windowX, self->windowY, self->windowWidth, self->windowHeight);
    Text_DrawLine(0x3E, 0x80, 0x3B, Text_GetString(0x6DD), 1);
    Text_SetFont(3, self->playerChoice == 0 ? 3 : 0, -1);
    Text_SetLineHeight(0xC);
    Text_DrawLine(0x32, 0x68, 0x53, Text_FormatNumber(1, b1), 1);
    Text_SetFont(3, self->playerChoice == 1 ? 3 : 0, -1);
    Text_SetLineHeight(0xC);
    Text_DrawLine(0x36, 0x80, 0x53, Text_FormatNumber(2, b2), 1);
    Text_SetFont(3, self->playerChoice == 2 ? 3 : 0, -1);
    Text_SetLineHeight(0xC);
    Text_DrawLine(0x3A, 0x98, 0x53, Text_FormatNumber(3, b3), 1);
}
