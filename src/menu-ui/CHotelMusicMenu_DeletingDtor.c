/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CHotelMusicMenu_vtable;
extern u8 CMenu_vtable;
void Mem_Delete(void *);

/* CHotelMusicMenu destructor with deletion: restores the CMenu virtual table then frees the memory. */
u8 *CHotelMusicMenu_DeletingDtor(u8 *self) {
    *(void **) self = (void *) &CHotelMusicMenu_vtable;
    *(void **) self = (void *) &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
