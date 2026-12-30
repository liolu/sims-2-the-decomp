/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
M2C_UNK Mem_Delete(M2C_UNK **);
extern M2C_UNK CActorGiftPocket_vtable;

/* Deleting destructor of a gift menu item slot: cleans its IActorStylus base, then frees the memory. */
M2C_UNK **CActorGiftPocket_DeletingDtor(M2C_UNK **self) {
    *self = &CActorGiftPocket_vtable;
    IActorStylus_BaseDtor();
    Mem_Delete(self);
    return self;
}
