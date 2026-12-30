/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void CControllerManager_SendMessage(void *, s32, void *, s32);

/* Sends message 0x11 to player player: non zero active draws the water gun (controller 17), 0 puts it away. */
void Player_SetWatergunActive(u8 *player, s32 active, s32 a2, s32 a3) {
    if (player != NULL) {
        CControllerManager_SendMessage(player + 0x128, 0x11, &active, 2);
    }
}
