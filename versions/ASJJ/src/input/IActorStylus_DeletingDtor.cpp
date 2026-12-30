/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
struct VC0 {
    virtual void f0();
    virtual M2C_UNK f1();
};

extern "C" M2C_UNK CActorSprite_BaseDtor(void *);
extern "C" M2C_UNK Mem_Delete(void *);
extern "C" M2C_UNK IActorStylus_vtable;

/* Destructor of IActorStylus with deletion: frees the touch area, the sprite and the memory. */
extern "C" void *IActorStylus_DeletingDtor(void *self) {
    void *region;

    ((IActorStylus *) self)->vtable = &IActorStylus_vtable;
    region                          = ((IActorStylus *) self)->touchRegion;
    if (region != NULL) {
        M2C_FIELD(region, s32 *, 4) = (s32) (M2C_FIELD(region, s32 *, 4) - 1);
        if ((M2C_FIELD(region, s32 *, 4) == 0) && (region != NULL)) {
            ((VC0 *) (region))->f1();
        }
    }
    CActorSprite_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
