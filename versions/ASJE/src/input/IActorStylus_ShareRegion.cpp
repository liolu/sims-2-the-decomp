/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VC0 {
    virtual void f0();
    virtual M2C_UNK f1();
};

/* Makes the element share the touch area (+0x74) of another one, raising its reference count (+4). */
extern "C" void IActorStylus_ShareRegion(IActorStylus *self, void *other) {
    void *oldRegion;
    void *region;

    oldRegion = self->touchRegion;
    if (oldRegion != NULL) {
        M2C_FIELD(oldRegion, s32 *, 4) = (s32) (M2C_FIELD(oldRegion, s32 *, 4) - 1);
        if ((M2C_FIELD(oldRegion, s32 *, 4) == 0) && (oldRegion != NULL)) {
            ((VC0 *) (oldRegion))->f1();
        }
    }
    self->touchRegion           = (void *) M2C_FIELD(other, void **, 0x74);
    region                      = self->touchRegion;
    M2C_FIELD(region, s32 *, 4) = (s32) (M2C_FIELD(region, s32 *, 4) + 1);
}
