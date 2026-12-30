/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CTitleSceenMenu_vtable;
extern u8 CMenu_vtable;
void Mem_Delete(void *);

/* Deleting destructor of the title screen: restores the base vtable, then frees the memory. */
u8 *CTitleSceenMenu_DeletingDtor(u8 *self) {
    *(void **) self = (void *) &CTitleSceenMenu_vtable;
    *(void **) self = (void *) &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
