/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern void CController_BaseDtor(void *);
extern void ControllerParams_Dtor(void *);
extern void Mem_Delete(void *);
extern u8 CSFXController_vtable;

/* Deleting destructor of the sound or music controller (type 0x2D): destroys its parameters, then frees the
 * memory. */
u8 **CSFXController_DeletingDtor(u8 **self) {
    *self = &CSFXController_vtable;
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
