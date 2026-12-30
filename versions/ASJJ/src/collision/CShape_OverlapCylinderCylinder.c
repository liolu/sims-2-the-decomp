/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

/* Tests the overlap of two cylinders: horizontal distance against the sum of radii, then height overlap. */
s32 CShape_OverlapCylinderCylinder(CShape *self, CShapeCylinder *other) {
    volatile s32 sp[17];
    s32 t5;
    s32 t4;
    s32 t3;
    s32 t3b;
    s32 lr;
    s32 ip;
    s32 r0;
    s32 r1;
    s32 r2;
    s32 r3;

    t5     = other->halfHeight;
    sp[15] = t5;
    sp[10] = t5;
    t4     = other->centerY;
    t3     = t4 - t5;
    sp[0]  = t3;
    sp[4]  = t3;
    lr     = self->unk_18;
    sp[16] = lr;
    sp[11] = lr;
    ip     = self->posY;
    if ((ip + lr) <= t3) {
        goto done;
    }
    t3b    = t4 + t5;
    sp[12] = t5;
    sp[1]  = t3b;
    sp[5]  = t3b;
    sp[13] = lr;
    if ((ip - lr) < t3b) {
        goto main;
    }
done:
    return 0;
main:
    r2     = other->centerX;
    sp[6]  = r2;
    lr     = other->centerZ;
    sp[7]  = lr;
    r3     = other->radius;
    sp[8]  = r3;
    r1     = self->unk_1C;
    ip     = r1 + r3;
    r1     = (s32) (((s64) ip * ip) >> 13);
    sp[3]  = r1;
    sp[9]  = r1;
    r3     = self->posZ;
    lr     = r3 - lr;
    ip     = (s32) (((s64) lr * lr) >> 13);
    sp[2]  = ip;
    sp[14] = ip;
    r0     = self->posX;
    r3     = r0 - r2;
    r2     = (s32) (((s64) r3 * r3) >> 13);
    r0     = r2 + ip;
    return (r0 < r1);
}
