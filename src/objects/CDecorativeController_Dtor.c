/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK CController_BaseDtor(void *);
M2C_UNK ControllerParams_Dtor(void *);
M2C_UNK Sound_Stop(s32);
extern M2C_UNK CDecorativeController_vtable;

/* Full destructor: stops the decoration looping sound (+0x28) if any, without freeing the memory. */
void *CDecorativeController_Dtor(void *self) {
    *(void **) self = &CDecorativeController_vtable;
    {
        s32 handle = *(s32 *) ((u8 *) self + 0x28);
        if (handle != -1) {
            Sound_Stop(handle);
        }
    }
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    return self;
}
