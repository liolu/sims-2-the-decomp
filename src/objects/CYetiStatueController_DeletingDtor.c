/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern void CController_BaseDtor(void *);
extern void ControllerParams_Dtor(void *);
extern void Mem_Delete(void *);
extern u8 CYetiStatueController_vtable;

/* Destroys the yeti statue controller (its parameters and the CController base), then frees its memory. */
u8 **CYetiStatueController_DeletingDtor(u8 **self) {
    *self = &CYetiStatueController_vtable;
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
