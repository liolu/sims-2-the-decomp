/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
M2C_UNK Mem_Delete(M2C_UNK **);
extern M2C_UNK CActorStylusPushbutton_vtable;

/* Destructor of the CActorStylusPushbutton touch button, with deletion of its memory. */
M2C_UNK **CActorStylusPushbutton_DeletingDtor(M2C_UNK **button) {
    *button = &CActorStylusPushbutton_vtable;
    IActorStylus_BaseDtor();
    Mem_Delete(button);
    return button;
}
