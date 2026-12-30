/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CWatergunMGMenu_vtable;
extern u8 CMenu_vtable;
void Mem_Delete(void *);

/* Deleting destructor of the water gun menu: restores the base virtual table, then frees the memory. */
u8 *CWatergunMGMenu_DeletingDtor(u8 *self) {
    *(void **) self = (void *) &CWatergunMGMenu_vtable;
    *(void **) self = (void *) &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
