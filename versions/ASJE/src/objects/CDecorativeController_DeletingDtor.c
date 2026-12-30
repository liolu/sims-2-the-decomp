/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CDecorativeController_vtable;
void Sound_Stop(s32);
void ControllerParams_Dtor(void *);
void CController_BaseDtor(void *);
void Mem_Delete(void *);

/* Deleting destructor: stops the decoration looping sound (+0x28) then frees the controller. */
void *CDecorativeController_DeletingDtor(u8 *self) {
    *(u8 **) self = &CDecorativeController_vtable;
    if (*(s32 *) (self + 0x28) != -1) {
        Sound_Stop(*(s32 *) (self + 0x28));
    }
    ControllerParams_Dtor(self + 0x18);
    CController_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
