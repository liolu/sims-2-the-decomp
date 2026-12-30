/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern void CController_BaseDtor(void *);
extern void ControllerParams_Dtor(void *);
extern void Mem_Delete(void *);
extern u8 CAttachObjectController_vtable;

/* Deleting destructor of the attach-object controller (type 0x22): destroys its parameters, then frees memory. */
u8 **CAttachObjectController_DeletingDtor(u8 **self) {
    *self = &CAttachObjectController_vtable;
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
