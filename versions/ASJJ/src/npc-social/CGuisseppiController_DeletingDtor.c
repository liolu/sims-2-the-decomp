/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern void CController_BaseDtor(void *);
extern void ControllerParams_Dtor(void *);
extern void Mem_Delete(void *);
extern u8 CGuisseppiController_vtable;

/* Deleting destructor of the hotel NPC behaviour controller (type 0xC): destroys its parameters, then frees the
 * memory. */
u8 **CGuisseppiController_DeletingDtor(u8 **self) {
    *self = &CGuisseppiController_vtable;
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
