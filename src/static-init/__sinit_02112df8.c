/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
typedef struct Point {
    s32 x, y;
} Point;

extern Point data_0213e500[2];

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: fills data_0213e500 with two screen positions, (0x3D, 0x3D) and (0x3D, 0x90). */
__declspec(INIT) void __sinit_02112df8(void) {
    Point *p;

    p    = &data_0213e500[0];
    p->x = 0x3D000;
    p->y = 0x3D000;
    p    = &data_0213e500[1];
    p->x = 0x3D000;
    p->y = 0x90000;
}
