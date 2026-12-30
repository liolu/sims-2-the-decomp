/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK CArrowButton_vtable;

/* Destructor of a palette change arrow of the painting screen; calls the IActorStylus base destructor. */
M2C_UNK **CArrowButton_Dtor(M2C_UNK **button) {
    *button = &CArrowButton_vtable;
    IActorStylus_BaseDtor();
    return button;
}
