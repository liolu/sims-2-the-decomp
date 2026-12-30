/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CController_BaseDtor(void *);
M2C_UNK ControllerParams_Dtor(void *);
M2C_UNK Mem_Delete(void *);
extern M2C_UNK CPocketableObjectController_vtable;

/* Destroys the interaction created for the object (+0x2C), then frees the controller's memory. */
void *CPocketableObjectController_DeletingDtor(CPocketableObjectController *self) {
    void **item;

    self->vtable = &CPocketableObjectController_vtable;
    item         = M2C_FIELD(((CController *) self), void ***, 0x2C);
    if (item != NULL) {
        M2C_FIELD(*item, M2C_UNK(**)(), 4)(item);
    }
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
