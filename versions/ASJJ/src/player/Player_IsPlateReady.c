#include "game.h"
#include "m2c.h"

extern GameState *gState;

/* Returns 1 if the 300 second delay since the last license plate has passed. */
s32 Player_IsPlateReady(PlayerData *player) {
    if (player->plateCooldownEnd < gState->now) {
        return 1;
    }
    return 0;
}
