/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
M2C_UNK Mem_Delete(M2C_UNK **);
extern M2C_UNK CArtButton_vtable;

/* Destructor of a concept art thumbnail: dismantles the base touch actor, then frees the object memory. */
M2C_UNK **CArtButton_DeletingDtor(M2C_UNK **button) {
    *button = &CArtButton_vtable;
    IActorStylus_BaseDtor();
    Mem_Delete(button);
    return button;
}
