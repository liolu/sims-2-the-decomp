/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    u8 p0[4];
    s32 f4;
    u8 c[0x24];
    s32 t[0x21];
    s32 last;
} Q;

extern GameState *gState;
extern u8 gDustRooms[];

s32 Hotel_IsRoomBuilt(u32, s32);

/* Catches up the time spent with the console off: adds one pile per elapsed day (10 at most, total 9) to each
 * built room that gets dirty; time = current time. */
void Dust_CatchUp(Q *self, s32 *time) {
    s32 elapsed;
    s32 minusOne;
    u8 i;
    s32 days;
    u8 added;
    s32 zero;
    s32 maxDays;
    s32 roomElapsed;
    s32 maxPiles;
    u8 *pd;
    u8 *ps;

    elapsed  = (s32) ((s64) self->last - *time);
    minusOne = -1;
    if (elapsed < 0) {
        elapsed = elapsed * minusOne;
    }
    if (elapsed < 0x12C) {
        return;
    }
    zero     = 0;
    maxDays  = 10;
    maxPiles = 9;
    for (i = 0; i < 0x21; i++) {
        if (gDustRooms[i] == 0) {
            continue;
        }
        if (i == self->f4) {
            continue;
        }
        roomElapsed = *time - self->t[i];
        if (roomElapsed < 0) {
            roomElapsed = roomElapsed * minusOne;
        }
        days = roomElapsed / 86400;
        if (days > 10) {
            days = maxDays;
        }
        added = zero;
        if (days > 0) {
            ps = (u8 *) self + i;
            pd = (u8 *) ((u32) gDustRooms + i);
            do {
                if (*(volatile u8 *) pd != 0) {
                    if (Hotel_IsRoomBuilt(((u32) gState) + 0x41F8, i) != 0) {
                        ps[8] += 1;
                        if (ps[8] > 9) {
                            ps[8] = maxPiles;
                        }
                    }
                }
                added++;
            } while (added < days);
        }
        self->t[i] = *time;
        self->last = *time;
    }
}
