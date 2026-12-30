/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CController_BaseDtor(void *);
M2C_UNK ControllerParams_Dtor(void *);
M2C_UNK Mem_Delete(void *);
M2C_UNK Sound_Stop();
extern M2C_UNK CTVController_vtable;

/* Stops the television sound (+0x2C), destroys the controller and frees its memory. */
void *CTVController_DeletingDtor(CTVController *self) {
    self->vtable = &CTVController_vtable;
    if (self->soundHandle != 0) {
        Sound_Stop();
        self->soundHandle = 0;
    }
    ControllerParams_Dtor((u8 *) self + 0x18);
    CController_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
