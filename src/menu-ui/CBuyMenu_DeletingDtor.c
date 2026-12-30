/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CBuyMenu_vtable;
extern u8 CMenu_vtable;
void Mem_Delete(void *);

/* CBuyMenu shop menu destructor with deletion: restores the CMenu virtual table then frees the memory. */
u8 *CBuyMenu_DeletingDtor(u8 *self) {
    *(void **) self = (void *) &CBuyMenu_vtable;
    *(void **) self = (void *) &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
