/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Places the perspective background eye at x = eyeX, y = eyeY and moves the target point along. */
void Bg_SetPerspectivePosition(s32 *view, volatile s32 eyeX, volatile s32 eyeY, ...) {
    volatile s32 tmp[8];
    s32 o0;
    s32 o1;
    s32 delta;
    s32 x;
    o0      = view[0];
    delta   = eyeX - o0;
    tmp[6]  = o0;
    tmp[0]  = delta;
    tmp[2]  = delta;
    view[2] = view[2] + delta;
    o1      = view[1];
    delta   = eyeY - o1;
    tmp[7]  = o1;
    tmp[1]  = delta;
    tmp[3]  = delta;
    view[3] = view[3] + delta;
    x       = eyeX;
    tmp[4]  = x;
    view[0] = x;
    x       = eyeY;
    tmp[5]  = x;
    view[1] = x;
}
