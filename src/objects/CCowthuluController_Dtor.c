/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK CController_BaseDtor(void *);
M2C_UNK ControllerParams_Dtor(void *);
M2C_UNK Sound_Stop(s32);
extern M2C_UNK CCowthuluController_vtable;

/* Full destructor: stops the looping sound (+0x28) if any and destroys the CController base without freeing the
 * memory. */
void *CCowthuluController_Dtor(CCowthuluController *self) {
    self->vtable = &CCowthuluController_vtable;
    {
        s32 handle = self->loopSound;
        if (handle != -1) {
            Sound_Stop(handle);
        }
    }
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    return self;
}
