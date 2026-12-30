/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();

/* Complete destructor of the CActionButton action button of the spam menu. */
M2C_UNK **CActionButton_Dtor(M2C_UNK **button) {
    *button = &CActionButton_vtable;
    IActorStylus_BaseDtor();
    return button;
}
