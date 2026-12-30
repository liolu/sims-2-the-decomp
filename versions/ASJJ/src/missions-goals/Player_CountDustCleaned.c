/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK State_SetFlag(void *, M2C_UNK, M2C_UNK);
extern GameState *gState;

/* During the first mission, counts the dust piles vacuumed (+0x39) and sets game flag 5 on the fifth. */
void Player_CountDustCleaned(PlayerData *player) {
    if (gState->mission != 0) {
        return;
    }
    player->dustCleaned = (u8) (player->dustCleaned + 1);
    if (player->dustCleaned != 5) {
        return;
    }
    State_SetFlag(gState, 5, 1);
}
