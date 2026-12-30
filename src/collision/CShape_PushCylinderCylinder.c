/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

void Vec3_GetNormalized(void *, s32 *, s32, s32);

/* Contact direction between two cylinders: horizontal or vertical unit vector depending on their relative
 * position. */
void CShape_PushCylinderCylinder(void *out, void *shapeA, void *shapeB) {
    volatile s32 st[16];
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 g;
    s32 p;
    s32 ip2;
    s32 c2;
    s32 q;
    s32 z;

    a      = *(s32 *) ((u8 *) shapeB + 0x18);
    st[10] = a;
    st[4]  = a;
    b      = *(s32 *) ((u8 *) shapeB + 8);
    e      = b - a;
    st[0]  = e;
    st[2]  = e;
    c      = *(s32 *) ((u8 *) shapeA + 0x18);
    st[11] = c;
    st[5]  = c;
    d      = *(s32 *) ((u8 *) shapeA + 8);
    if ((d + c) <= e) {
        *(s32 *) out           = 0;
        ((CShape *) out)->posX = -0x1000;
        ((CShape *) out)->posY = 0;
        return;
    }
    f     = b + a;
    g     = d - c;
    st[6] = a;
    st[1] = f;
    st[3] = f;
    st[7] = c;
    if (g >= f) {
        *(s32 *) out           = 0;
        ((CShape *) out)->posX = 0x1000;
        ((CShape *) out)->posY = 0;
        return;
    }
    p      = *(s32 *) ((u8 *) shapeB + 0xC);
    z      = 0;
    st[8]  = p;
    c2     = *(s32 *) ((u8 *) shapeA + 0xC) - p;
    ip2    = *(s32 *) ((u8 *) shapeB + 4);
    st[9]  = ip2;
    q      = *(s32 *) ((u8 *) shapeA + 4) - ip2;
    st[12] = q;
    st[13] = z;
    st[14] = c2;
    Vec3_GetNormalized(out, (s32 *) &st[12], q, z);
}
