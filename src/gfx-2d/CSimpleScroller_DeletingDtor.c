/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK **);
M2C_UNK IVBlankProcess_BaseDtor();
extern M2C_UNK CSimpleScroller_vtable;

/* Destructor of the background scroller that removes it from VBlank then frees the object. */
M2C_UNK **CSimpleScroller_DeletingDtor(M2C_UNK **self) {
    *self = &CSimpleScroller_vtable;
    IVBlankProcess_BaseDtor();
    Mem_Delete(self);
    return self;
}
