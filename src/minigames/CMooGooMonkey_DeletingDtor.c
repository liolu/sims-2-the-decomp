/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CMooGooMonkey_vtable;
extern u8 CMenu_vtable;
void Mem_Delete(void *);

/* Deleting destructor of Moogoo Monkey: restores the base vtable, then frees the object. */
u8 *CMooGooMonkey_DeletingDtor(u8 *self) {
    *(void **) self = (void *) &CMooGooMonkey_vtable;
    *(void **) self = (void *) &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
