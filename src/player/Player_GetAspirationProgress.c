/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
s32 FX_Div(s32, s32, s32);
extern M2C_UNK gAspirationPointsNeeded;

/* Writes into *outProgress the progress (0 to 1, Fx32) toward the next aspiration level: points +0x58 divided by
 * 6, 18 or 30 depending on level +0x54. */
void Player_GetAspirationProgress(s32 *outProgress, PlayerData *data) {
    volatile s32 scratch[2];
    s32 needed;

    needed       = ((s32 *) &gAspirationPointsNeeded)[data->aspirationLevel] << 12;
    scratch[0]   = needed;
    scratch[1]   = needed;
    *outProgress = FX_Div(data->aspirationPoints << 12, needed, needed);
}
