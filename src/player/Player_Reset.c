/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s64 OS_GetOwnerRtcOffset(void);
typedef struct Func02083e18Obj {
    u8 unk_00[0x5c];
    s32 a[5];
} Func02083e18Obj;

typedef struct Func02083e18Fx {
    s32 v;
} Func02083e18Fx;

static inline void Func02083e18Init(Func02083e18Fx *p, s32 v) {
    p->v = v;
}

static inline s32 Func02083e18Get(Func02083e18Fx b) {
    return b.v;
}

/* Resets the player data for a new game: pockets, picked up objects, skills and aspiration; the two gauges +0 and
 * +4 are set to 100. */
void Player_Reset(u8 *player) {
    s32 r2, skill, mood, slot;
    Func02083e18Fx gauge;
    Func02083e18Fx maxGauge;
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
    rtcOffset                = OS_GetOwnerRtcOffset();
    *(s32 *) (player + 0x1c) = (s32) rtcOffset;
    *(s32 *) (player + 0x20) = (s32) (rtcOffset >> 32);
    for (slot = 0; slot < 5; slot++) {
        ((Func02083e18Obj *) player)->a[slot] = 0;
    }
    r2                         = 0;
    *(u32 *) (player + 0x28)   = 0x80000000;
    *(u32 *) (player + 0x24)   = 0x80000000;
    *(u32 *) (player + 0x2148) = 0x80000000;
    *(s32 *) (player + 8)      = r2;
    player[0x39]               = r2;
    player[0x3a]               = r2;
    *(s32 *) (player + 0x54)   = r2;
    *(s32 *) (player + 0x58)   = r2;
    *(s32 *) (player + 0x2144) = r2;
    player[0x2141]             = r2;
    player[0x2140]             = r2;
    Func02083e18Init(&gauge, 0x64000);
    *(s32 *) player = Func02083e18Get(gauge);
    Func02083e18Init(&maxGauge, 0x64000);
    *(s32 *) (player + 4) = Func02083e18Get(maxGauge);
}
