/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
extern M2C_UNK gWorld;
M2C_UNK Player_SetWatergunActive(M2C_UNK, void *);

/* Sends controller message 0x11 to the player with value active; used by the water weapon, exact role unknown. */
void World_SendHeroMessage0x11(void *active) {
    s32 hero;
    hero = (s32) (*(GameWorld **) &gWorld)->player;
    if (hero != 0) {
        Player_SetWatergunActive(hero, active);
    }
}
