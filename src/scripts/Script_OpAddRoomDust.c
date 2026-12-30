/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK Dust_Add(s32, s32, M2C_UNK);
extern s32 gState;
extern GameWorld *gWorld;

/* Script command 0x24: adds 5 ick piles (9 at most) to the current room, counters at State+0x4538. */
void Script_OpAddRoomDust(void) {
    Dust_Add(gState + 0x4530, gWorld->roomId, 5);
}
