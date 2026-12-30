/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK CArtButton_vtable;

/* Destructor of a concept art thumbnail: dismantles the base touch actor, without freeing the object memory. */
M2C_UNK **CArtButton_Dtor(M2C_UNK **button) {
    *button = &CArtButton_vtable;
    IActorStylus_BaseDtor();
    return button;
}
