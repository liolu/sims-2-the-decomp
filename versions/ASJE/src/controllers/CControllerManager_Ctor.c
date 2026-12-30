/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK ControllerLink_Set();
M2C_UNK ControllerLink_Clear();
M2C_UNK CListManagerParallel_Ctor();
extern M2C_UNK CControllerManager_vtable;

/* CControllerManager constructor: empty tree, no owner actor (+0x4C) and message link +0x48 pointing to itself. */
void *CControllerManager_Ctor(CControllerManager *self) {
    CListManagerParallel_Ctor();
    self->vtable = &CControllerManager_vtable;
    ControllerLink_Clear((u8 *) self + 0x48);
    self->ownerActor = 0;
    ControllerLink_Set((u8 *) self + 0x48, self);
    return self;
}
