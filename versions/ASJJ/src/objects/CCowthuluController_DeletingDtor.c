/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 CCowthuluController_vtable;
void Sound_Stop(s32);
void ControllerParams_Dtor(void *);
void CController_BaseDtor(void *);
void Mem_Delete(void *);

/* Deleting destructor: stops the Cowthulu looping sound (+0x28) then frees the controller. */
void *CCowthuluController_DeletingDtor(CCowthuluController *self) {
    self->vtable = &CCowthuluController_vtable;
    if (self->loopSound != -1) {
        Sound_Stop(self->loopSound);
    }
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
