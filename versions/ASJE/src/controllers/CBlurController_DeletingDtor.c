/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern void CController_BaseDtor(void *);
extern void ControllerParams_Dtor(void *);
extern void Mem_Delete(void *);
extern u8 CBlurController_vtable;

/* Deleting destructor of the controller that places an effect between the target actor and the camera (type 0x45):
 * destroys its parameters, then frees memory. */
u8 **CBlurController_DeletingDtor(u8 **self) {
    *self = &CBlurController_vtable;
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
