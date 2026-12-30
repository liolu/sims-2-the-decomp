#include "game.h"
#include "m2c.h"

extern GameState *gState;

/* Forbids a new license plate from appearing for 300 seconds (State+0x2160). */
void Player_StartPlateCooldown(PlayerData *player) {
    player->plateCooldownEnd = gState->now + 0x12C;
}
