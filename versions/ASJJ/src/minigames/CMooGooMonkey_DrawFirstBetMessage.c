/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 v;
} H16;

void Text_SetLayer(H16);
void Text_SetFont(s32, s32, s32);
void Text_SetLineHeight(s32);
void *Text_GetString(s32);
void Menu_FitWindowToText(u8 *, u8 *, s32 *, void *, s32, s32);
void Menu_CenterWindow(u8 *, u8 *, s32, s32);
void Menu_DrawWindowFrame(s32, s32, s32, s32);
s32 Text_DrawWrappedAdvance(s32, s32, u8 *, s32, void *, s32);
void Bg_ClearMapRect(s32, s32, s32, s32, s32);
void Text_DrawLine(s32, s32, s32, void *, s32);
extern GameState *gState;
extern u16 data_ov010_02152634;
extern u8 data_ov010_02152a00;

/* Shows the current player's name and the invitation to bet on the surviving monkey (text 0x6B4), with the betting
 * instruction 0x6CF at the top. */
void CMooGooMonkey_DrawFirstBetMessage(CMooGooMonkey *self) {
    H16 h;
    s32 lineCount;
    u8 curPlayer;
    s32 r5;
    u8 *playerRec;
    void *nameText;
    s32 r4s;

    curPlayer = self->currentPlayer;
    lineCount = 0;
    h.v       = data_ov010_02152634;
    Text_SetLayer(*(H16 *) &data_ov010_02152634);
    Text_SetFont(3, 0, -1);
    Text_SetLineHeight(0xc);
    self->windowWidth  = 0;
    r5                 = curPlayer * 0x28;
    playerRec          = (u8 *) self + 0x15b + r5;
    self->windowHeight = 0;
    if (!(playerRec[0] & 1)) {
        if (self->gameFlags & 1) {
            nameText = Text_GetString(*(s32 *) ((u8 *) self + r5 + 0x150));
        } else if (data_ov010_02152a00 != 0) {
            nameText = (u8 *) self + 0x1f7 + curPlayer * 0x10;
        } else {
            nameText = (void *) gState->playerName;
        }
    } else {
        nameText = Text_GetString(*(s32 *) ((u8 *) self + r5 + 0x150));
    }
    Menu_FitWindowToText((u8 *) &self->windowWidth, (u8 *) &self->windowHeight, &lineCount, nameText, 0, 0);
    Menu_CenterWindow((u8 *) &self->windowX, (u8 *) &self->windowY, self->windowWidth, self->windowHeight);
    self->textCenterX = self->windowX * 8 + ((self->windowWidth * 8) / 2);
    self->textWidth   = (self->windowWidth - 2) * 8;
    self->textY       = (self->windowY + 1) * 8 + 3;
    lineCount += 1;
    Menu_FitWindowToText((u8 *) &self->windowWidth, (u8 *) &self->windowHeight, &lineCount, Text_GetString(0x6b4), 0, 0);
    Menu_CenterWindow((u8 *) &self->windowX, (u8 *) &self->windowY, self->windowWidth, self->windowHeight);
    self->textCenterX = self->windowX * 8 + ((self->windowWidth * 8) / 2);
    self->textWidth   = (self->windowWidth - 2) * 8;
    self->textY       = (self->windowY + 1) * 8 + 3;
    Menu_DrawWindowFrame(self->windowX, self->windowY, self->windowWidth, self->windowHeight);
    if (!(playerRec[0] & 1)) {
        if (self->gameFlags & 1) {
            nameText = Text_GetString(*(s32 *) ((u8 *) self + r5 + 0x150));
        } else if (data_ov010_02152a00 != 0) {
            nameText = (u8 *) self + 0x1f7 + curPlayer * 0x10;
        } else {
            nameText = (void *) gState->playerName;
        }
    } else {
        nameText = Text_GetString(*(s32 *) ((u8 *) self + r5 + 0x150));
    }
    r4s = Text_DrawWrappedAdvance(0x3e, self->textCenterX, (u8 *) &self->textY, self->textWidth, nameText, 1);
    self->textY += 0xc;
    Text_DrawWrappedAdvance(r4s, self->textCenterX, (u8 *) &self->textY, self->textWidth, Text_GetString(0x6b4), 1);
    Text_SetLayer(h);
    Text_SetFont(3, 0, -1);
    Text_SetLineHeight(0xc);
    Bg_ClearMapRect(0, 0, 0, 0x20, 2);
    Text_DrawLine(0xa, 0x80, 2, Text_GetString(0x6cf), 1);
}
