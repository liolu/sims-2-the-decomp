/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

s64 OS_GetOwnerRtcOffset(void);
typedef struct {
    u8 pad[0x5c];
    s32 a[5];
} TS;

/* Resets the player data for a new game: pockets, picked up objects, skills and aspiration; the two gauges +0 and
 * +4 are set to 100. */
void Player_Reset(u8 *player) {
    s32 r2, skill, mood, slot;
    u8 *t0, *t1, *t2, *t3;
    volatile s32 f[4];
    s64 rtcOffset;

    for (r2 = 0; r2 < 4; r2++) {
        player[r2 + 0xc] = 0;
    }
    for (skill = 0; skill < 5; skill++) {
        player[skill + 0x43] = 0;
        player[skill + 0x48] = 0;
    }
    for (mood = 0; mood < 5; mood++) {
        (player + 0x2000)[mood + 0x128] = 0;
    }
    rtcOffset                       = OS_GetOwnerRtcOffset();
    ((PlayerData *) player)->unk_1C = (s32) rtcOffset;
    ((PlayerData *) player)->unk_20 = (s32) (rtcOffset >> 32);
    for (slot = 0; slot < 5; slot++) {
        ((TS *) player)->a[slot] = 0;
    }
    r2                                        = 0;
    ((PlayerData *) player)->unk_28           = 0x80000000;
    ((PlayerData *) player)->unk_24           = 0x80000000;
    ((PlayerData *) player)->plateCooldownEnd = 0x80000000;
    ((PlayerData *) player)->unk_8            = r2;
    ((PlayerData *) player)->dustCleaned      = r2;
    ((PlayerData *) player)->unk_3A           = r2;
    ((PlayerData *) player)->aspirationLevel  = r2;
    ((PlayerData *) player)->aspirationPoints = r2;
    ((PlayerData *) player)->pocketCount      = r2;
    player[0x2141]                            = r2;
    player[0x2140]                            = r2;
    f[0]                                      = 0x64000;
    f[2]                                      = 0x64000;
    *(s32 *) player                           = 0x64000;
    f[1]                                      = 0x64000;
    f[3]                                      = 0x64000;
    ((PlayerData *) player)->unk_4            = 0x64000;
}
