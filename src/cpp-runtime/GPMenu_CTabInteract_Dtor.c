/* compiler: 1.2/sp2p3 */
#include "globals.h"
#include "m2c.h"
M2C_UNK CListManager_Dtor(void *);

/* Destroys the Interact tab and its two target lists (+0x298 and +0x2CC), without freeing the object. */
M2C_UNK **GPMenu_CTabInteract_Dtor(M2C_UNK **self) {
    *self = &GPMenu_CTabInteract_vtable;
    CListManager_Dtor((u8 *) self + 0x2CC);
    CListManager_Dtor((u8 *) self + 0x298);
    *self = &GPMenu_IGPTab_vtable;
    return self;
}
