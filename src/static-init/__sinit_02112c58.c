/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
typedef struct Point {
    s32 x, y;
} Point;

extern Point data_0213e468[4];

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: fills data_0213e468 with four screen positions, x = 0xFB and y from 0x2E to 0x94 pixels. */
__declspec(INIT) void __sinit_02112c58(void) {
    Point *p;

    p    = &data_0213e468[0];
    p->x = 0xFB000;
    p->y = 0x2E000;
    p    = &data_0213e468[1];
    p->x = 0xFB000;
    p->y = 0x50000;
    p    = &data_0213e468[2];
    p->x = 0xFB000;
    p->y = 0x72000;
    p    = &data_0213e468[3];
    p->x = 0xFB000;
    p->y = 0x94000;
}
