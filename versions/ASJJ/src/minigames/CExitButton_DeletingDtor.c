/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK CActorStylusPushbutton_vtable;
extern M2C_UNK CExitButton_vtable;

/* Deleting destructor of the Moogoo Monkey quit button: IActorStylus base destructor, then frees the memory. */
M2C_UNK **CExitButton_DeletingDtor(M2C_UNK **self) {
    *self = &CExitButton_vtable;
    *self = &CActorStylusPushbutton_vtable;
    IActorStylus_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
