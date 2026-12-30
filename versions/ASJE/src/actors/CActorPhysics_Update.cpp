/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern "C" void *CObjBgCollision_GetMainShape(void *);
extern s32 data_02139140[];
extern void *data_021391bc[][32];
extern s32 gScreen;

typedef struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
} VA;

extern "C" {

/* Actor physics: queues moving solid actors (32 max per screen), otherwise applies velocity +0x10, then
 * repositions its collisions. */
void CActorPhysics_Update(u8 *self) {
    volatile s32 fr[18];
    s32 a, b, c, d, e, f;
    s32 z;
    s32 t0, t1, t2;

    if ((((u32) ((CActorPhysics *) self)->flags & 4) == 4) && (CObjBgCollision_GetMainShape(self + 0x24) != 0) &&
        (((u8 *) CObjBgCollision_GetMainShape(self + 0x24))[0x12] != 0)) {
        s32 idx               = gScreen;
        s32 o                 = data_02139140[idx];
        s32 n                 = ((volatile s32 *) data_02139140)[idx];
        data_02139140[idx]    = o + 1;
        data_021391bc[idx][n] = self;
    } else {
        s32 *posWords = (s32 *) &((CActorPhysics *) self)->pos.x;
        fr[6]         = ((CActorPhysics *) self)->velocity.z;
        fr[7]         = ((CActorPhysics *) self)->velocity.y;
        fr[8]         = ((CActorPhysics *) self)->velocity.x;
        a             = ((CActorPhysics *) self)->pos.x + ((CActorPhysics *) self)->velocity.x;
        fr[14]        = a;
        b             = posWords[1] + ((CActorPhysics *) self)->velocity.y;
        fr[15]        = b;
        c             = posWords[2] + ((CActorPhysics *) self)->velocity.z;
        fr[16]        = c;
        t0            = *(volatile s32 *) ((u8 *) &((CActorPhysics *) self)->pos.x);
        fr[9]         = t0;
        if (a != t0 || (t1 = ((CActorPhysics *) self)->pos.y, fr[10] = t1, b != t1) ||
            (t2 = ((CActorPhysics *) self)->pos.z, fr[11] = t2, c != t2)) {
            d = 1;
        } else {
            d = 0;
        }
        if (d != 0) {
            ((CActorPhysics *) self)->pos.x          = fr[14];
            t1                                       = fr[15];
            fr[12]                                   = t1;
            ((CActorPhysics *) self)->pos.y          = t1;
            t2                                       = fr[16];
            fr[13]                                   = t2;
            ((CActorPhysics *) self)->pos.z          = t2;
            ((CActorPhysics *) self)->transformDirty = 1;
        }
        z                                    = 0;
        fr[2]                                = z;
        fr[1]                                = z;
        fr[0]                                = z;
        fr[3]                                = z;
        ((CActorPhysics *) self)->velocity.x = z;
        z                                    = fr[1];
        fr[4]                                = z;
        ((CActorPhysics *) self)->velocity.y = z;
        z                                    = fr[2];
        fr[5]                                = z;
        ((CActorPhysics *) self)->velocity.z = z;
    }
    if (((u32) ((CActorPhysics *) self)->flags & 0x20040) == 0x20040) {
        return;
    }
    ((VA *) self)->f5();
}
}
