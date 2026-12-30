/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CBuildMenu_vtable;
extern u8 CMenu_vtable;
void Mem_Delete(void *);

/* CBuildMenu room construction menu destructor with deletion: restores the CMenu virtual table then frees the
 * memory. */
u8 *CBuildMenu_DeletingDtor(u8 *self) {
    *(void **) self = (void *) &CBuildMenu_vtable;
    *(void **) self = (void *) &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
