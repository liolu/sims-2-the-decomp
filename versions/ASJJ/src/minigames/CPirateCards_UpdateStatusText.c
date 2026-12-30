/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK Screen_PopCurrent();
M2C_UNK Screen_PushCurrent(M2C_UNK);
M2C_UNK CActorSprite_CenterTextAt(s32, M2C_UNK, M2C_UNK);
M2C_UNK CActorSprite_SetText(s32, s32);
s32 Text_GetString(s32);
extern M2C_UNK gPirateStatusTexts;

/* Shows the instruction of the current state (table gPirateStatusTexts, texts 0x689-0x691) or "Other Player's
 * Turn" (0x692). */
void CPirateCards_UpdateStatusText(CPirateCards *self) {
    u8 curPlayer;

    Screen_PushCurrent(0);
    curPlayer = self->curPlayer;
    if (((curPlayer == 1) && (self->netRole == 1)) || ((curPlayer == 0) && (self->netRole == 2))) {
        CActorSprite_SetText(self->statusText, Text_GetString(M2C_FIELD(&gPirateStatusTexts, s32 *, 0x24)));
    } else if ((curPlayer == 0) || (self->opponentMode == 1) || (self->phase == 6) ||
               ((curPlayer == 1) && (self->netRole == 2))) {
        CActorSprite_SetText(self->statusText,
                             Text_GetString(*((M2C_UNK *) ((s8 *) &gPirateStatusTexts + (self->phase * 4)))));
    } else {
        CActorSprite_SetText(self->statusText, Text_GetString(M2C_FIELD(&gPirateStatusTexts, s32 *, 0x24)));
    }
    CActorSprite_CenterTextAt(self->statusText, 0x80, 0x16);
    Screen_PopCurrent();
}
