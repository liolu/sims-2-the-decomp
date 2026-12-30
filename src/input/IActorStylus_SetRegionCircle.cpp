/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" void *Mem_New(s32, s32, s32);
extern "C" u8 IActorStylusRegion_vtable[];
extern "C" u8 CRegionCircle_vtable[];

/* Gives the element a circular touch area of radius radius, stored squared at +8 of the area. */
extern "C" void IActorStylus_SetRegionCircle(IActorStylus *self, volatile s32 radius, s32 arg2, s32 arg3) {
    void *oldRegion;
    void *region;
    volatile s32 sp0;
    volatile s32 sp4;
    s32 t;
    u64 square;

    oldRegion = self->touchRegion;
    if (oldRegion != NULL) {
        *(s32 *) ((u8 *) oldRegion + 4) = *(s32 *) ((u8 *) oldRegion + 4) - 1;
        if ((*(s32 *) ((u8 *) oldRegion + 4) == 0) && (oldRegion != NULL)) {
            ((VA *) oldRegion)->f1();
        }
    }
    region = Mem_New(0xC, 0, 4);
    if (region != NULL) {
        sp0                          = radius;
        *(void **) region            = (void *) IActorStylusRegion_vtable;
        *(s32 *) ((u8 *) region + 4) = 1;
        *(void **) region            = (void *) CRegionCircle_vtable;
        t                            = radius;
        square                       = (s64) sp0 * (s64) t;
        square += 0x800;
        sp4                          = t;
        *(u32 *) ((u8 *) region + 8) = (u32) (square >> 12);
    }
    self->touchRegion = region;
}
