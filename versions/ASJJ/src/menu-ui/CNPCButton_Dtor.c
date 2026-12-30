/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK CNPCButton_vtable;

/* Complete destructor of the CNPCButton portrait button of the spam menu. */
M2C_UNK **CNPCButton_Dtor(M2C_UNK **button) {
    *button = &CNPCButton_vtable;
    IActorStylus_BaseDtor();
    return button;
}
