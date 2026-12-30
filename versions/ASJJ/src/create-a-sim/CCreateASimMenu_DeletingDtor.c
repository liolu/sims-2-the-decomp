/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef unsigned char u8;

M2C_UNK Mem_Delete();
M2C_UNK SpriteGroup_Dtor();
extern M2C_UNK CCreateASimMenu_vtable;

/* Deleting destructor of the base class of the Create-a-Sim pages: destroys sprite group +8 and frees the memory. */
M2C_UNK **CCreateASimMenu_DeletingDtor(M2C_UNK **self) {
    *self = &CCreateASimMenu_vtable;
    SpriteGroup_Dtor((u8 *) self + 8);
    Mem_Delete(self);
    return self;
}
