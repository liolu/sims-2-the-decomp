/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK CModelAnimActor_Ctor();
M2C_UNK CListManager_SetBlockSize();
extern M2C_UNK CActorObject_vtable;

/* Simple CActorObject constructor: builds the CModelAnimActor base and installs the vtable. */
M2C_UNK **CActorObject_Ctor(M2C_UNK **self) {
    CModelAnimActor_Ctor();
    *self = &CActorObject_vtable;
    CListManager_SetBlockSize((u8 *) self + 0xE0, 5);
    return self;
}
