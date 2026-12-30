/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    u16 v;
} H16;

void Text_SetFirstString(u8 *);
void Text_DrawWrapped(s32, s32, s32, s32, void *, s32);
void Text_SetLineHeight(s32);
void Text_SetFont(s32, s32, s32);
void Text_SetLayer(H16);
void *Text_GetString(s32);
void Menu_CenterWindow(u8 *, u8 *, s32, s32);
void Menu_FitWindowToText(u8 *, u8 *, s32 *, void *, s32, s32);
void Menu_DrawWindowFrame(s32, s32, s32, s32);
s32 CMooGooMonkey_CreateTurnFruit(u8 *, u8);
extern GameState *gState;
extern u16 data_ov010_02152634;
extern u8 data_ov010_02152a00;

/* Shows the window announcing the turn of current player +0x1E6 (text 0x6CC with their name) and creates their
 * fruit icon at +0x1B8. */
void CMooGooMonkey_DrawTurnMessage(CMooGooMonkey *self) {
    s32 lineCount;
    u8 curPlayer;
    u8 *playerRec;
    void *nameText;
    void *message;

    curPlayer          = self->currentPlayer;
    lineCount          = 0;
    self->windowWidth  = 0;
    self->windowHeight = 0;
    Text_SetLayer(*(H16 *) &data_ov010_02152634);
    Text_SetFont(3, 0, -1);
    Text_SetLineHeight(0xc);
    playerRec = (u8 *) self + curPlayer * 0x28;
    if (!(playerRec[0x15b] & 1)) {
        if (self->gameFlags & 1) {
            nameText = Text_GetString(*(s32 *) (playerRec + 0x150));
        } else if (data_ov010_02152a00 != 0) {
            nameText = (u8 *) self + 0x1f7 + curPlayer * 0x10;
        } else {
            nameText = (void *) gState->playerName;
        }
    } else {
        nameText = Text_GetString(*(s32 *) (playerRec + 0x150));
    }
    Text_SetFirstString(nameText);
    message = Text_GetString(0x6cc);
    Menu_FitWindowToText((u8 *) &self->windowWidth, (u8 *) &self->windowHeight, &lineCount, message, 0xe, 0xc);
    Menu_CenterWindow((u8 *) &self->windowX, (u8 *) &self->windowY, self->windowWidth, self->windowHeight);
    self->textCenterX = self->windowX * 8 + 0xe + (self->windowWidth * 8 - 0xe) / 2;
    self->textWidth   = (self->windowWidth - 2) * 8 - 0xe;
    self->textY       = (self->windowY + 1) * 8 + 3;
    Menu_DrawWindowFrame(self->windowX, self->windowY, self->windowWidth, self->windowHeight);
    Text_DrawWrapped(0x3e, self->textCenterX, self->textY, self->textWidth, message, 1);
    *(s32 *) (((u8 *) self) + 0x1b8) = CMooGooMonkey_CreateTurnFruit(((u8 *) self), curPlayer);
}
