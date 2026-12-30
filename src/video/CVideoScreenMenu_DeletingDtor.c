/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete();
extern M2C_UNK CMenu_vtable;
extern M2C_UNK CVideoScreenMenu_vtable;

/* Destructor of the video screen: restores the vtables, then frees the object's memory. */
M2C_UNK **CVideoScreenMenu_DeletingDtor(M2C_UNK **self) {
    *self = &CVideoScreenMenu_vtable;
    *self = &CMenu_vtable;
    Mem_Delete(self);
    return self;
}
