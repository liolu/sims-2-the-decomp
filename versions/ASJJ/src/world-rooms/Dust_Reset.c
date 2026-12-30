/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
extern GameState *gState;

/* Resets the dirt for a new game: 33 clean rooms, times set to the game time (State+0x4814), no current room
 * (0x21). */
void Dust_Reset(void *dust) {
    s32 curTime;
    u8 roomIndex;
    roomIndex = 0;
    do {
        M2C_FIELD((dust + roomIndex), s8 *, 8)                = 0;
        curTime                                               = gState->now;
        M2C_FIELD((u8 *) dust + (roomIndex * 4), s32 *, 0x2C) = curTime;
        roomIndex += 1;
    } while ((u32) roomIndex < 0x21U);
    M2C_FIELD(dust, s32 *, 4)    = 0x21;
    M2C_FIELD(dust, s32 *, 0)    = 0x21;
    M2C_FIELD(dust, s32 *, 0xB0) = gState->now;
}
