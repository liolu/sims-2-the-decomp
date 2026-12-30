/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 v;
} U16One;

void Text_SetLayer(U16One a);
void Text_SetFont(s32 a, s32 b, s32 c);
void Text_SetLineHeight(s32 a);
s32 Text_GetString(s32 a);
void Menu_FitWindowToText(s32 *a, s32 *b, s32 *c, s32 d, s32 e, s32 f);
void Menu_CenterWindow(s32 *a, s32 *b, s32 c, s32 d);
void Menu_DrawWindowFrame(s32 a, s32 b, s32 c, s32 d);
s32 Text_DrawWrappedAdvance(s32 a, s32 b, s32 *c, s32 d, s32 e, s32 f);

extern u8 data_ov010_02152a04;
extern u8 gMooGooHelpPages[];
extern u8 data_ov010_02152634[];

/* Shows in a window help page arg1 of the current level: first text and number of texts are read from
 * gMooGooHelpPages (12 bytes per level). */
void CMooGooMonkey_DrawTutorialPage(CMooGooMonkey *self, s32 arg1) {
    s32 firstTextId;
    s32 textCount;
    s32 i;
    s32 n          = 0;
    s32 textCursor = 0x3e;
    s32 t;
    s32 message;
    u8 *pageTable = *(u8 **) (gMooGooHelpPages + data_ov010_02152a04 * 12);

    firstTextId = *(s32 *) (pageTable + arg1 * 8);
    textCount   = pageTable[arg1 * 8 + 4];

    Text_SetLayer(*(U16One *) data_ov010_02152634);
    Text_SetFont(3, 0, -1);
    Text_SetLineHeight(0xc);
    self->windowWidth  = 0;
    self->windowHeight = 0;
    for (i = 0; i < textCount; i++) {
        {
            n       = n + 1;
            message = Text_GetString(firstTextId + i);
            Menu_FitWindowToText((s32 *) &self->windowWidth, (s32 *) &self->windowHeight, &n, message, 0, 0);
            Menu_CenterWindow((s32 *) &self->windowX, (s32 *) &self->windowY, self->windowWidth, self->windowHeight);
            self->textCenterX = (self->windowX << 3) + (self->windowWidth << 3) / 2;
            self->textWidth   = (self->windowWidth - 2) << 3;
            self->textY       = ((self->windowY + 1) << 3) + 3;
        }
    }
    Menu_DrawWindowFrame(self->windowX, self->windowY, self->windowWidth, self->windowHeight);
    i = 0;
    if (textCount > 0) {
        do {
            message = Text_GetString(firstTextId + i);
            textCursor =
                Text_DrawWrappedAdvance(textCursor, self->textCenterX, (s32 *) &self->textY, self->textWidth, message, 1);
            self->textY = self->textY + 0xc;
            i           = i + 1;
        } while (i < textCount);
    }
}
