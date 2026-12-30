/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK IActorStylus_BaseDtor();
extern M2C_UNK GPMenu_CNPCButton_vtable;

/* Destroys the portrait button of a character without freeing its memory. */
M2C_UNK **GPMenu_CNPCButton_Dtor(M2C_UNK **self) {
    *self = &GPMenu_CNPCButton_vtable;
    IActorStylus_BaseDtor();
    return self;
}
