/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 v;
} U16One;

extern u16 data_ov010_02152b14;
void Text_SetLayer(U16One v);
void Text_SetFont(s32, s32, s32);
void Text_SetLineHeight(s32);
s32 Text_GetString(s32);
void Text_SetFirstNumber(s32);
void Menu_FitWindowToText(void *, void *, void *, s32, s32, s32);
void Menu_CenterWindow(void *, void *, s32, s32);
void Menu_DrawWindowFrame(s32, s32, s32, s32);
s32 Text_DrawWrapped();

/* Increments the round number +0x1E9 and shows it in a window: text 0x6CA, or 0x6CB for the third and last round. */
void CMooGooMonkey_DrawRoundMessage(CMooGooMonkey *self) {
    s32 lineCount;
    s32 message;

    lineCount          = 0;
    self->windowWidth  = 0;
    self->windowHeight = 0;
    self->roundNumber  = self->roundNumber + 1;
    Text_SetLayer(*(U16One *) &data_ov010_02152b14);
    Text_SetFont(3, 0, -1);
    Text_SetLineHeight(12);
    if (self->roundNumber == 3) {
        message = Text_GetString(0x6CB);
    } else {
        Text_SetFirstNumber(self->roundNumber);
        message = Text_GetString(0x6CA);
    }
    Menu_FitWindowToText((u8 *) &self->windowWidth, (u8 *) &self->windowHeight, &lineCount, message, 0, 0);
    Menu_CenterWindow((u8 *) &self->windowX, (u8 *) &self->windowY, self->windowWidth, self->windowHeight);
    self->textCenterX = (self->windowX * 8) + ((self->windowWidth * 8) / 2);
    self->textWidth   = (self->windowWidth - 2) * 8;
    self->textY       = ((self->windowY + 1) * 8) + 3;
    Menu_DrawWindowFrame(self->windowX, self->windowY, self->windowWidth, self->windowHeight);
    Text_DrawWrapped(62, self->textCenterX, self->textY, self->textWidth, message, 1);
}
