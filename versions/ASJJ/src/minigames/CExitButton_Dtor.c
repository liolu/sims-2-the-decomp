/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK CExitButton_vtable;
extern M2C_UNK CActorStylusPushbutton_vtable;

/* Complete destructor of the Moogoo Monkey quit button: calls the IActorStylus base destructor without freeing the
 * memory. */
M2C_UNK **CExitButton_Dtor(M2C_UNK **self) {
    *self = &CExitButton_vtable;
    *self = &CActorStylusPushbutton_vtable;
    IActorStylus_BaseDtor(self);
    return self;
}
