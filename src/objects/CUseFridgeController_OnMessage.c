/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Actor_PlayAnim(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32);
M2C_UNK Sanity_ClearUrge(s32, M2C_UNK);
extern CPopupManager *gGame;
extern GameState *gState;
extern GameWorld *gWorld;

/* 0x2C: clears the urge given by urgeIndex in the block State+0x2164; 0x2D: end of fridge use, animation 0 and the
 * menu display is restored. */
s32 CUseFridgeController_OnMessage(CUseFridgeController *self, s32 message, M2C_UNK urgeIndex) {
    switch (message) {                                 /* irregular */
        case 44:
            Sanity_ClearUrge(((s32) gState) + 0x2164, urgeIndex);
            return 2;
        case 45:
            Actor_PlayAnim((s32) self->actor, 0, 1, 1, 0);
            self->finished = 1;
            if ((s32) self->actor == (s32) gWorld->player) {
                M2C_FIELD(gGame->menuBottom, s32 *, 0x6C) = 0;
            }
            return 2;
        default:
            return 0;
    }
}
