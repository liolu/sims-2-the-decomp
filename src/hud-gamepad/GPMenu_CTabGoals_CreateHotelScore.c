/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CActorSprite_SetTextPosition(s32, s32, M2C_UNK, M2C_UNK, s32);
s32 CActorSprite_CreateText(s32 *);
M2C_UNK Text_SetNumberParam(s32, M2C_UNK);
s32 Text_GetString(s32);
s32 State_GetFlag(s32, M2C_UNK);
s32 Hotel_GetScore(s32);
extern GameState *gState;

/* If flag 0x11 is set, creates the hotel score texts: "Score: @1%" and a message that depends on whether the score
 * is 100. */
void GPMenu_CTabGoals_CreateHotelScore(GPMenu_CTabGoals *self) {
    s32 textPtr;
    s32 var_r0;

    if (State_GetFlag(((s32) gState), 0x11) == 0) {
        self->scoreMessageText = 0;
        self->scoreValueText   = 0;
        return;
    }
    if (Hotel_GetScore(((s32) gState) + 0x41F8) == 0x64) {
        var_r0 = Text_GetString(0x733);
    } else {
        var_r0 = Text_GetString(0x731);
    }
    textPtr                = var_r0;
    self->scoreMessageText = CActorSprite_CreateText(&textPtr);
    CActorSprite_SetTextPosition(self->scoreMessageText, textPtr, 0x2F, 0xAD, 0);
    Text_SetNumberParam(Hotel_GetScore(((s32) gState) + 0x41F8), 0);
    textPtr              = Text_GetString(0x732);
    self->scoreValueText = CActorSprite_CreateText(&textPtr);
    textPtr              = Text_GetString(0x732);
    CActorSprite_SetTextPosition(self->scoreValueText, textPtr, 0xF6, 0xAD, 2);
}
