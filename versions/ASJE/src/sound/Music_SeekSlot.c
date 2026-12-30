/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct O {
    u8 pad0[8];
    u8 *t8;
    u8 **tc;
    u8 pad10[4];
    u8 *cur;
    u8 pad18[0xa];
    u16 cnt;
    u8 pad24[6];
    u8 b2a;
    u8 b2b;
    u8 pad2c[2];
    u8 b2e;
    u8 pad2f[5];
    u8 b34;
    u8 b35;
    u8 b36;
    u8 b37;
} O;

extern O *gMusicModule;
extern O *gMusicPlayers[];

/* Places player arg0 at position position of the order list and skips arg2 rows of the pattern, then resets the
 * tick counters. */
void Music_SeekSlot(s32 arg0, s8 position, u32 arg2) {
    O *o;
    u32 i;
    u8 *p;
    u8 c;
    o = gMusicPlayers[arg0];
    if (o == 0) {
        return;
    }
    i                 = 0;
    gMusicModule      = o;
    o->b2b            = position;
    p                 = gMusicModule->tc[gMusicModule->t8[gMusicModule->b2b]];
    gMusicModule->cnt = *p++ + 1;
    gMusicModule->cur = p;
    goto test;
body: {
    p = gMusicModule->cur;
    while (*p != 0) {
        gMusicModule->cur = gMusicModule->cur + 1;
        switch (*p >> 6) {
            case 0:
                break;
            case 1:
                gMusicModule->cur = gMusicModule->cur + 1;
                break;
            case 2:
                p = gMusicModule->cur;
                if (*p & 0x80) {
                    gMusicModule->cur = p + 1;
                }
                gMusicModule->cur = gMusicModule->cur + 2;
                break;
            case 3:
                p = gMusicModule->cur;
                c = *p;
                p += 2;
                gMusicModule->cur = p;
                if (c & 0x20) {
                    gMusicModule->cur = gMusicModule->cur + 1;
                }
                if (c & 0x40) {
                    gMusicModule->cur = gMusicModule->cur + 1;
                }
                if (c & 0x80) {
                    gMusicModule->cur = gMusicModule->cur + 1;
                }
                break;
        }
        p = gMusicModule->cur;
    }
    gMusicModule->cur = gMusicModule->cur + 1;
    gMusicModule->cnt = gMusicModule->cnt - 1;
    i++;
}
test:
    if (i < arg2) {
        goto body;
    }
    gMusicModule->b2a = gMusicModule->b2e;
    gMusicModule->b34 = 0;
    gMusicModule->b35 = gMusicModule->b2b + 1;
    gMusicModule->b36 = 0;
    gMusicModule->b37 = 0;
}
