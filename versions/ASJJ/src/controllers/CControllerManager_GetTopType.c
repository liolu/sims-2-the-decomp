#include "classes.h"
#include "m2c.h"

/* Returns the type (+0x10) of the current controller, the one in the node at +8 of the manager. */
u16 CControllerManager_GetTopType(CControllerManager *self) {
    u16 var_r0;
    void **temp_r1;

    temp_r1 = (void **) self->currentNode;
    var_r0  = 0;
    if (temp_r1 != NULL) {
        var_r0 = M2C_FIELD(*temp_r1, u16 *, 0x10);
    }
    return var_r0;
}
