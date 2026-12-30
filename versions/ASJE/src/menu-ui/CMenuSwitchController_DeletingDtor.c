/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern void CController_BaseDtor(void *);
extern void ControllerParams_Dtor(void *);
extern void Mem_Delete(void *);
extern u8 CMenuSwitchController_vtable;

/* Destructor with deletion of the controller that opens one or two menus (type 0x37): destroys its parameters,
 * then frees the memory. */
u8 **CMenuSwitchController_DeletingDtor(u8 **controller) {
    *controller = &CMenuSwitchController_vtable;
    ControllerParams_Dtor((u8 *) controller + 0x18);
    CController_BaseDtor(controller);
    Mem_Delete(controller);
    return controller;
}
