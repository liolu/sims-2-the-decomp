/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK CActorStylusPushbutton_vtable;

/* Complete destructor of the CActorStylusPushbutton touch button, which cleans its IActorStylus base. */
M2C_UNK **CActorStylusPushbutton_Dtor(M2C_UNK **button) {
    *button = &CActorStylusPushbutton_vtable;
    IActorStylus_BaseDtor();
    return button;
}
