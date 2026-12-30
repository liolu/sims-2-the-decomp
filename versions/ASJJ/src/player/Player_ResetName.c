/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Resets the player name (player+0x3B) to the default "Sim". */
void Player_ResetName(s8 *player) {
    player[0x3B] = -0x10;
    player[0x3C] = -0x71;
    player[0x3D] = -0x10;
    player[0x3E] = -0x4A;
    player[0x3F] = 0;
}
