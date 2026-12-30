/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CStatPanelMenu_vtable;
extern u8 CMenu_vtable;
void Mem_Delete(void *);

/* Deleting destructor of the statistics panel: restores the base vtable, then frees the memory. */
u8 *CStatPanelMenu_DeletingDtor(u8 *self) {
    *(void **) self = (void *) &CStatPanelMenu_vtable;
    *(void **) self = (void *) &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
