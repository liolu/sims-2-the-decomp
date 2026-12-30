/* compiler: 1.2/sp2p3  */
#include "m2c.h"

/* Increases, up to 2, the count of social wins against mood mood (State+0x2140 + mood). */
void Player_AddMoodWin(s32 player, s32 mood) {
    s32 wins;
    u8 count;

    wins  = player + 0x2128;
    count = *(s8 *) (wins + mood);
    if ((u32) count < 2U) {
        *(s8 *) (wins + mood) = count + 1;
    }
}