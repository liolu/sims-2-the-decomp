/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "game.h"
#include "m2c.h"

void Npc_CheckStolenItemFound(M2C_UNK, M2C_UNK);

extern GameState *gState;

/* Adds object object at the end of the pockets, without checking the limit of six, and validates a possible stolen
 * object request. */
void Pocket_AddItem(s32 player, s32 object) {
    s32 count;

    count                                          = M2C_FIELD(player, s32 *, 0x214c);
    M2C_FIELD(player, s32 *, 0x214c)               = (s32) (count + 1);
    M2C_FIELD((player + (count * 2)), s16 *, 0x10) = (s16) object;
    Npc_CheckStolenItemFound(((s32) gState) + 0x21e4, object);
    M2C_FIELD(player, s8 *, 0x2149) = 1;
}
