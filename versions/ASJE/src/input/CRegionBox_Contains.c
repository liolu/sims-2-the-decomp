/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
typedef struct Pt {
    s32 x;
    s32 y;
} Pt;
typedef struct R4 {
    s32 l;
    s32 r;
    s32 t;
    s32 b;
} R4;

/* Tests whether the touched point is inside the rectangle left +8, top +0xC, right +0x10, bottom +0x14, relative
 * to the element. */
s32 CRegionBox_Contains(CRegionBox *self, u8 *o, Pt p) {
    volatile R4 scratch;
    s32 l, r, t, b;
    s32 ox, oy;
    s32 x0, x1, y0, y1;
    l         = self->left;
    scratch.l = l;
    ox        = *(s32 *) (o + 0x50);
    x0        = ox + l;
    r         = self->right;
    scratch.r = r;
    x1        = ox + r;
    t         = self->top;
    scratch.t = t;
    oy        = *(s32 *) (o + 0x54);
    y0        = oy + t;
    b         = self->bottom;
    scratch.b = b;
    y1        = oy + b;
    if (p.x >= x0 && p.x <= x1 && ((s32 *) &p)[1] >= y0 && ((s32 *) &p)[1] <= y1) {
        return 1;
    }
    return 0;
}
