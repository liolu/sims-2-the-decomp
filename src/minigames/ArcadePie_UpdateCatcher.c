/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    s16 x;
    s16 y;
    u8 act;
    u8 pad;
} Ent;
typedef struct {
    u8 *obj;
    s16 px;
    s16 pv;
    s16 cnt;
    Ent e[16];
    s16 pad6a;
    s16 g6c;
    s16 g6e;
    s16 g70;
    s32 s74;
    s32 s78;
    s32 s7c;
    s32 s80;
    s32 s84;
    u8 pad88[0x10];
    u8 f98;
} G;
typedef struct {
    u16 h0;
    u16 h2;
} Keys;
extern G *gArcadePie;
extern Keys *gPad;

/* Pie Factory: left/right move the trays (speed 8 at most); in demo mode (+0x98) they follow the lowest pie by
 * themselves. */
void ArcadePie_UpdateCatcher(void) {
    u8 lowestPie;
    s16 lowestY;
    u8 i;
    gArcadePie->g6c = gArcadePie->g6c + gArcadePie->g6e;
    if (gArcadePie->g6c < 0) {
        gArcadePie->g6c = 0;
        gArcadePie->g6e = 0;
    }
    if (gArcadePie->g6c > 0x70) {
        gArcadePie->g6c = 0x70;
        gArcadePie->g6e = 0;
    }
    if (gArcadePie->f98 == 0) {
        if (gPad->h2 & 0x20) {
            gArcadePie->g6e -= 3;
        }
        if (gPad->h2 & 0x10) {
            gArcadePie->g6e += 3;
        }
    } else {
        lowestPie = 0;
        lowestY   = 0;
        for (i = 0; i < 16; i++) {
            if (gArcadePie->e[i].act != 0 && gArcadePie->e[i].y > lowestY) {
                lowestPie = i;
                lowestY   = gArcadePie->e[i].y;
            }
        }
        if (lowestY != 0) {
            if (gArcadePie->e[lowestPie].x < gArcadePie->g6c + gArcadePie->g6e) {
                gArcadePie->g6e -= 3;
            } else if (gArcadePie->e[lowestPie].x > gArcadePie->g6c + gArcadePie->g6e) {
                gArcadePie->g6e += 3;
            }
        }
    }
    if (gArcadePie->g6e > 8) {
        gArcadePie->g6e = 8;
    }
    if (gArcadePie->g6e < -8) {
        gArcadePie->g6e = -8;
    }
    if (gArcadePie->g6e > 0) {
        gArcadePie->g6e--;
        if (gArcadePie->g6e < 0) {
            gArcadePie->g6e = 0;
        }
    } else if (gArcadePie->g6e < 0) {
        gArcadePie->g6e++;
        if (gArcadePie->g6e > 0) {
            gArcadePie->g6e = 0;
        }
    }
}
