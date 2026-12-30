/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 CCreateASim_Tan_vtable[];
extern u8 CCreateASimMenu_vtable[];
void SpriteGroup_Dtor(void *arg0);
void Mem_Delete(void *arg0);

/* Deleting destructor of the tan page: destroys its sprite group and frees the memory. */
u8 *CCreateASim_Tan_DeletingDtor(u8 *self) {
    *(u8 **) self = CCreateASim_Tan_vtable;
    *(u8 **) self = CCreateASimMenu_vtable;
    SpriteGroup_Dtor(self + 8);
    Mem_Delete(self);
    return self;
}
