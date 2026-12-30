/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CVacuumMGMenu_vtable;
extern u8 CMenu_vtable;
void Mem_Delete(void *);

/* Deleting destructor of the vacuum minigame: restores the base virtual table, then frees the memory. */
u8 *CVacuumMGMenu_DeletingDtor(u8 *self) {
    *(void **) self = (void *) &CVacuumMGMenu_vtable;
    *(void **) self = (void *) &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
