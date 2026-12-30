/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

M2C_UNK Mem_Set();

/* Resets the missions for a new game: mission 0, 0x22 goals cleared and counters +0x23 and +0x24 zero. */
void Goal_Reset(GoalData *goals) {
    Mem_Set(goals->goals, 0, 0x22);
    goals->unk_23  = 0;
    goals->unk_24  = 0;
    goals->mission = 0;
}
