/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern s32 gAspirationMoods[];
extern s32 gAspirationPointsNeeded[];
extern s32 gAspirationSanityMax[];
extern GameState *gState;

/* Adds a point if mood mood matches aspiration +0x50; beyond 6, 18 or 30 points, levels up and raises the maximum
 * Sanity to 150, 225 or 300. */
void Player_AddAspirationPoint(PlayerData *player, s32 mood) {
    s32 cnt;
    s32 level;
    s32 *sanityPtr;
    s32 value;
    volatile s32 sp0;
    volatile s32 sp4;

    if (mood != gAspirationMoods[player->aspiration]) {
        return;
    }
    if (player->aspirationLevel >= 3) {
        return;
    }
    player->aspirationPoints = player->aspirationPoints + 1;
    level                    = player->aspirationLevel;
    cnt                      = player->aspirationPoints;
    if (cnt <= gAspirationPointsNeeded[level]) {
        return;
    }
    player->aspirationLevel  = player->aspirationLevel + 1;
    player->aspirationPoints = 0;
    sanityPtr                = (s32 *) &gState->sanity;
    value                    = sanityPtr[2] + 1;
    if (value >= 4) {
        return;
    }
    sanityPtr[2] = value;
    value        = gAspirationSanityMax[sanityPtr[2]] << 12;
    sp0          = value;
    sp4          = value;
    sanityPtr[1] = value;
}
