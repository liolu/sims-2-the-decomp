/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
M2C_UNK Mem_Delete();
extern M2C_UNK CActorStylusPushbutton_vtable;
extern M2C_UNK CExitButton_vtable;

/* Deleting destructor of the Moogoo Monkey quit button: IActorStylus base destructor, then frees the memory. */
M2C_UNK **CExitButton_DeletingDtor(M2C_UNK **self) {
    void *a;
    void *b;

    a     = &CExitButton_vtable;
    b     = &CActorStylusPushbutton_vtable;
    *self = a;
    *self = b;
    IActorStylus_BaseDtor(self);
    Mem_Delete(self);
    return self;
}
