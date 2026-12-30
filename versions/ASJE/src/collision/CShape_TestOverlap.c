/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

s32 CShape_OverlapCylinderCylinder(u8 *, u8 *);
s32 CShape_OverlapCubeCylinder(s32, s32);
s32 CShape_OverlapCubeCube(s32 *, s32 *);
s32 CShape_OverlapSphereCylinder(s32, s32);
s32 CShape_OverlapSphereCube(s32, s32);
s32 CShape_OverlapSphereSphere(s32, s32);

/* Tests whether two shapes overlap, picking the routine from the pair of types (+0x13); returns true or false. */
s32 CShape_TestOverlap(void *self, void *other) {
    s32 typePair;

    typePair = (((CShape *) self)->type * 6) + M2C_FIELD(other, s8 *, 0x13);
    switch (typePair) {
        case 0:
            return CShape_OverlapSphereSphere((s32) self, (s32) other);
        case 5:
            return CShape_OverlapSphereCube((s32) self, (s32) other);
        case 3:
            return CShape_OverlapSphereCylinder((s32) self, (s32) other);
        case 30:
            return CShape_OverlapSphereCube((s32) other, (s32) self);
        case 35:
            return CShape_OverlapCubeCube(self, other);
        case 33:
            return CShape_OverlapCubeCylinder((s32) self, (s32) other);
        case 18:
            return CShape_OverlapSphereCylinder((s32) other, (s32) self);
        case 23:
            return CShape_OverlapCubeCylinder((s32) other, (s32) self);
        case 21:
            return CShape_OverlapCylinderCylinder(self, other);
        case 4:
        case 22:
        case 24:
        case 27:
        case 28:
        case 29:
        case 34:
            return 0;
        default:
        case 1:
        case 2:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 19:
        case 20:
        case 25:
        case 26:
        case 31:
        case 32:
            return 0;
    }
}
