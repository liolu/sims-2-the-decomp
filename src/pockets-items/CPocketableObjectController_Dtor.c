/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CController_BaseDtor(void *);
M2C_UNK ControllerParams_Dtor(void *);
extern M2C_UNK CPocketableObjectController_vtable;

/* Full destructor: destroys the interaction created for the object (+0x2C), then the CController base, without
 * freeing memory. */
void *CPocketableObjectController_Dtor(CPocketableObjectController *self) {
    void **item;

    self->vtable = &CPocketableObjectController_vtable;
    item         = M2C_FIELD(((CController *) self), void ***, 0x2C);
    if (item != NULL) {
        M2C_FIELD(*item, M2C_UNK(**)(), 4)(item);
    }
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    return self;
}
