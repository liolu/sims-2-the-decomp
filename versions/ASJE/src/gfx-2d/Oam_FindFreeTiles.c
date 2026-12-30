/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Searches bit table tileMap for a run of tileCount free sprite tiles starting at startTile; returns 0xFFFF if
 * none. */
u32 Oam_FindFreeTiles(u8 *tileMap, s32 tileCount, u32 startTile) {
    s32 remaining;
    u32 tile;
    u32 runStart;
    u32 r4;
    s32 lr;
    enum {
        ONE = 1
    } one;
    tile      = startTile;
    remaining = 1;
    one       = ONE;
    runStart  = 0;
    goto check;
start:
    runStart  = tile;
    remaining = tileCount;
    if (tileCount <= 0) {
        goto check;
    }
loop_a:
    r4 = tileMap[tile >> 3];
    if (r4 == 0xFF) {
        tile += 8;
        goto check;
    }
    if (r4 == 0) {
        tile += 8;
        remaining -= 8;
        goto tail;
    }
    lr = tile & 7;
loop_b:
    tile += 1;
    if (r4 & (one << lr)) {
        goto check;
    }
    lr += 1;
    remaining -= 1;
    if ((u32) lr >= 8) {
        goto tail;
    }
    if (remaining > 0) {
        goto loop_b;
    }
tail:
    if (remaining > 0) {
        goto loop_a;
    }
check:
    if (tile + tileCount <= 0x400 && remaining > 0) {
        goto start;
    }
    if (remaining <= 0) {
        return runStart;
    }
    return 0xFFFF;
}
