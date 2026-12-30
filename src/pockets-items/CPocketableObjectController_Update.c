/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

/* If flag +0x34 is set, finishes the controller and destroys its actor; else does nothing. */
void CPocketableObjectController_Update(CPocketableObjectController *self) {
    void **owner;

    if (self->shouldRemove == 0) {
        return;
    }
    self->finished = 1;
    owner          = M2C_FIELD(((void *) self), void ***, 4);
    if (owner == NULL) {
        return;
    }
    M2C_FIELD(*owner, M2C_UNK(**)(), 4)(owner);
}
