/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void CControllerManager_SendMessage(void *, s32, void *, s32);

/* Sends message 1 to player player: relative = 1 for camera-relative movement, 0 to turn in place and walk. */
void Player_SetCameraRelativeMove(u8 *player, s32 relative, s32 a2, s32 a3) {
    if (player != NULL) {
        CControllerManager_SendMessage(player + 0x128, 0x1, &relative, 2);
    }
}
