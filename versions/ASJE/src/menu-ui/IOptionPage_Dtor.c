/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern M2C_UNK IOptionPage_vtable;

/* Destructor of the options page base: destroys the title text actor (+8) without freeing the object. */
void *IOptionPage_Dtor(IOptionPage *self) {
    void **temp_r0;

    self->vtable = &IOptionPage_vtable;
    temp_r0      = (void **) self->titleActor;
    if (temp_r0 != NULL) {
        M2C_FIELD(*temp_r0, M2C_UNK(**)(), 4)(temp_r0);
    }
    return self;
}
