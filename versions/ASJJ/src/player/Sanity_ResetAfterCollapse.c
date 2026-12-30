/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct S {
    s32 a;
    s32 b;
    s32 c;
} S;
typedef struct O {
    s32 x0;
    s32 x4;
    u8 pad8[8];
    S s[5];
    u8 pad4c[4];
    s32 x50;
} O;

/* After a collapse, resets the triggered urges and gives the player back one eighth of the maximum Sanity. */
void Sanity_ResetAfterCollapse(O *sanity) {
    volatile s32 scratch[2];
    s32 value;
    int i;
    S *urge = sanity->s;
    for (i = 0; i < 5; i++, urge++) {
        if (urge->c >= 3) {
            urge->c = 0;
            urge->a = 0;
            urge->b = 0x708;
        }
    }
    sanity->x50 = -1;
    value       = sanity->x4 >> 3;
    scratch[0]  = value;
    scratch[1]  = value;
    sanity->x0  = value;
}
