/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 x, y, z;
} V3;
typedef struct {
    s32 s0;
    s32 s4;
    s32 s8;
    s32 sC;
    s32 s10;
    s32 *p14;
    s32 s18;
    s32 s1C;
    V3 v20;
    s32 o2c[0x18 / 4];
    V3 v44;
} Fr;

void Collision_SweepBox(s32, s32, V3 *, s32 **);
void Collision_GetPlaneHeightOffset(s32 *, s32, s32 *);
void Collision_TestActors(void *, s32, V3 *);

/* Looks for the ground under box box in scenery mesh and writes to outOffset the vertical offset to apply, or 0 if
 * the slope is too steep (minNormalY) or an actor (actor) is in the way. */
void Collision_GetGroundOffset(s32 *outOffset, s32 actor, s32 box, s32 mesh, s32 minNormalY, s32 probeDepth) {
    Fr f;
    s32 z = 0;
    typedef enum {
        K2 = 0x2000
    } KE2;
    KE2 k2;
    f.v20.x = z;
    f.v20.y = -probeDepth;
    f.v20.z = z;
    Collision_SweepBox(mesh, box, &f.v20, &f.p14);
    k2   = K2;
    f.s4 = k2;
    f.sC = k2;
    if (f.s1C < k2) {
        s32 w;
        typedef enum {
            K1 = 0x1000
        } KE1;
        KE1 k1;
        Collision_GetPlaneHeightOffset(&f.s0, box, f.p14 + 3);
        w       = 0;
        f.v44.x = w;
        f.v44.y = f.s0;
        f.v44.z = w;
        Collision_TestActors(f.o2c, actor, &f.v44);
        k1    = K1;
        f.s8  = k1;
        f.s10 = k1;
        if (*(s32 *) ((s32) f.o2c + 0x10) <= k1 || f.p14[4] < minNormalY) {
            *outOffset = 0;
            return;
        }
        *outOffset = f.s0;
        return;
    }
    *outOffset = 0;
}
